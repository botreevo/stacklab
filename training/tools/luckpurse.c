/* Makes luckpurse.h's table: what saved push is worth, g(saved, level), for each level from deals of games dealt at it.
   luckpurse KIND DEALS OUT LEVEL=FILES...     KIND 0 nes, 1 look, 2 come; FILES by commas, src/luckendless.c's KEEP files. DEALS of them a level, evenly through the files. Level 0's row is made at .1 and -.1 from fair games
   OUT has the two sizes, the levels, the pieces' worth saved, and then millionths of g, a line a level. The deals are taken as if each came from the pile at random. g is the fixed point of   g(S) + rate = average over deals of the most of  sum of p x (worth - its even average) + g(S + c - spent),   by policy iteration. Past the last knot it goes on at the price at which deals spend c on average.
   LATER=x: a Tetris a piece later counts x as much. What's saved is then worth less the more of it there is, as it takes longer to spend. FAIR=1: the levels' spreads go in the last line, for OWN in src/luckendless.c
   gcc -std=gnu11 -O3 -march=native -ffast-math -fopenmp -Isrc tools/luckpurse.c -lm */
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "luckpurse.h"
enum{Rec=27};
static const double knots[]={0,1,2,4,8,16,32,64,128,256,512,1024};
enum{M=125};
// The price of push at which deals spend c on average when it's saved without end: the slope g goes on with past the last knot. The least of  average of the most of (gain + price (c - spent))
static double spend(const float(*w)[7],int n,double level,double price){ // average spent at a fixed price
 Purse t={2,2,{-1e9,1e9},{0,1}};double c=.0425*.0425*level*level,y[PS]={0,price*c/fabs(level)},d[PS]={y[1],y[1]},all=0;
 #pragma omp parallel for reduction(+:all)
 for(int k=0;k<n;k++){double v[7],x[7];for(int i=0;i<7;i++)v[i]=w[k][i];all+=purseSolve(&t,y,d,v,1e6,level,x);}
 return all/n;}
static double row(const float(*w)[7],int n,double level,double*g,double*rate,double*price){ // policy iteration on a fine grid, straight between its points
 double c=.0425*.0425*level*level,size=fabs(level),sign=level<0?-1:1,lo=1e-4,hi=1e4;for(int i=0;i<40;i++){double z=sqrt(lo*hi);if(spend(w,n,level,z)>c)lo=z;else hi=z;}*price=hi*c/size;static double keepOn=0;if(!keepOn)keepOn=getenv("LATER")?atof(getenv("LATER")):1;double later=keepOn;
 static double s[M],v[M],A[M][M+1];int m=0;for(double z=0;m<M;z+=z<32?.5:z<64?2:z<128?4:z<256?8:64)s[m++]=z;for(int j=0;j<M;j++)v[j]=*price*s[j];double far=1;
 Purse t={2,sizeof knots/8,{-1e9,1e9}};memcpy(t.s,knots,sizeof knots);
 for(int turn=0;turn<30&&far>1e-6;turn++){
  double y[PS],d[PS];for(int k=0;k<t.ns;k++){int j=0;while(j<M-1&&s[j]<knots[k])j++;y[k]=v[j];}purseSlopes(t.s,y,t.ns,d);memset(A,0,sizeof A);
  #pragma omp parallel for schedule(dynamic)
  for(int j=0;j<M;j++){
   for(int k=0;k<n;k++){double u[7],x[7],p[7],S=(s[j]+1)*c,q,e=0;for(int i=0;i<7;i++)u[i]=w[k][i];q=(S-purseSolve(&t,y,d,u,S,level,x))/c;purseOdds(x,p);for(int i=0;i<7;i++)e+=p[i]*u[i];A[j][M]+=sign*e/size/n;
    if(q>=s[M-1]&&later==1){A[j][M-1]-=1./n;A[j][M]+=*price*(q-s[M-1])/n;}else{int i=0;while(i<M-2&&q>s[i+1])i++;double f=fmin(1,(q-s[i])/(s[i+1]-s[i]));A[j][i]-=later*(1-f)/n;A[j][i+1]-=later*f/n;}}
   A[j][j]+=1;if(later==1)A[j][0]=1;} // v[0] is 0, and its place is the rate's
  for(int i=0;i<M;i++){int b=i;for(int j=i;j<M;j++)if(fabs(A[j][i])>fabs(A[b][i]))b=j;for(int k=0;k<=M;k++){double z=A[i][k];A[i][k]=A[b][k];A[b][k]=z;}for(int j=0;j<M;j++)if(j!=i){double f=A[j][i]/A[i][i];if(f)for(int k=i;k<=M;k++)A[j][k]-=f*A[i][k];}}
  far=0;double first=A[0][M]/A[0][0];*rate=first*size;for(int j=1;j<M;j++){double z=A[j][M]/A[j][j]-(later==1?0:first);far=fmax(far,fabs(z-v[j])/fmax(1e-9,fabs(z)));v[j]=z;}v[0]=0;}
 for(int k=0;k<t.ns;k++){int j=0;while(j<M-1&&s[j]<knots[k])j++;g[k]=v[j];assert(s[j]==knots[k]);}
 return far;}
int main(int argc,char**argv){
 int kind=atoi(argv[1]),most=atoi(argv[2]),L=argc-4,J=sizeof knots/8;static double g[PL][PS];double level[PL],spreadOf[PL];
 for(int a=0;a<L;a++){
  char*e=strchr(argv[4+a],'=');*e=0;level[a]=atof(argv[4+a]);float*all=0;long n=0;
  for(char*f=strtok(e+1,",");f;f=strtok(0,",")){FILE*h=fopen(f,"rb");assert(h);fseek(h,0,2);long m=ftell(h)/(4*Rec);rewind(h);all=realloc(all,(n+m)*4*Rec);assert(fread(all+n*Rec,4*Rec,m,h)==m);n+=m;fclose(h);}
  int N=n<most?n:most;N-=N%8;float(*w)[7]=malloc(28L*N);double var=0;for(int k=0;k<N;k++){const float*r=all+(long)(((k%8)*(double)(N/8)+k/8)*n/N)*Rec+5+7*kind;float mean=0;for(int i=0;i<7;i++)mean+=r[i]/7;for(int i=0;i<7;i++)w[k][i]=r[i]-mean,var+=w[k][i]*w[k][i]/7/N;}
  spreadOf[a]=sqrt(var);double rate,price,z=level[a]?level[a]:.1,c=.0425*.0425*z*z;double far=row(w,N,z,g[a],&rate,&price);
  if(!level[a]){double h[PS],r2;far=fmax(far,row(w,N,-z,h,&r2,&price));for(int j=0;j<J;j++)g[a][j]=(g[a][j]+h[j])/2;}
  fprintf(stderr,"level %g: %d of %ld deals, spread %.4f, gain a deal %.5f, price x sqrt(c)/spread %.3f, still moving %.2g\n",level[a],N,n,sqrt(var),rate,price*fabs(z)/sqrt(c)/sqrt(var),far);free(all);free(w);
 }
 FILE*f=fopen(argv[3],"w");fprintf(f,"%d %d\n",L,J);for(int a=0;a<L;a++)fprintf(f,"%g ",level[a]);fputc('\n',f);for(int j=0;j<J;j++)fprintf(f,"%g ",knots[j]);fputc('\n',f);for(int a=0;a<L;a++){for(int j=0;j<J;j++)fprintf(f,j+1<J?"%.0f ":"%.0f",1e6*g[a][j]);fputc('\n',f);}if(getenv("FAIR"))for(int a=0;a<L;a++)fprintf(f,"%.5f ",spreadOf[a]);fclose(f);
}
