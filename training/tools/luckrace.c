/* NOT THE RULE TAKEN: the endless game's table does as well in a race and has no jumps (RESULTS.md, "One luck table for the endless game and the race").
   Makes luckrace.h's table: how many pieces a race still takes under a level's luck, by the pieces needed without luck and the push saved.
   luckrace KIND DEALS OUT LEVEL=FILES...     KIND 0 nes, 1 least, 2 pick; FILES by commas, src/luckrace.c's KEEP files, races dealt at about that level. DEALS of them a level. Level 0's row is made at .3 and -.3 from fair races
   V(w, s) = w + H(w, s), H what luck adds to the race: the fixed point of   H after a deal = sum of p w - the even average of w + Later x sum of p H(w of the piece, what's left), H 0 once it's over or a single piece is needed,   at the next deal of the same race, fitted over w by straight lines between knots, for each of 41 amounts saved, by policy iteration, V never under 1 before the end. A row is divided by u's rise to 110 over 110,
   which changes no deal.   gcc -std=gnu11 -O3 -march=native -ffast-math -fopenmp -Isrc tools/luckrace.c -lm */
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "luckrace.h"
enum{Rec=27,W=8,J=10,M=41,U=(W-1)*M};
static const double wk[W]={1,5,10,20,40,70,110,150},sk[J]={0,1,2,4,8,16,32,64,128,256};static double Later=.998,s[M];
static void hat(const double*x,int n,double a,int*i,double*f){int k=0;while(k<n-2&&a>x[k+1])k++;*i=k;*f=(a-x[k])/(x[k+1]-x[k]);} // goes on straight past the last
typedef struct{double w;float next[7];}Sample;
static double invert(double*A,int n,double*b,int many){for(int i=0;i<n;i++){int t=i;for(int j=i;j<n;j++)if(fabs(A[j*n+i])>fabs(A[t*n+i]))t=j;for(int k=0;k<n;k++){double z=A[i*n+k];A[i*n+k]=A[t*n+k];A[t*n+k]=z;}for(int k=0;k<many;k++){double z=b[i*many+k];b[i*many+k]=b[t*many+k];b[t*many+k]=z;}
  #pragma omp parallel for
  for(int j=0;j<n;j++)if(j!=i){double f=A[j*n+i]/A[i*n+i];if(f){for(int k=i;k<n;k++)A[j*n+k]-=f*A[i*n+k];for(int k=0;k<many;k++)b[j*many+k]-=f*b[i*many+k];}}}
 for(int i=0;i<n;i++)for(int k=0;k<many;k++)b[i*many+k]/=A[i*n+i];return 0;}
static double row(const Sample*d,int n,double level,double*u,double g[W][J],double*whole){
 double c=.0425*.0425*level*level;static double H[W*W],V[W][M],A[U*U],b[U];static double*B;B=realloc(B,8L*(W-1)*n);memset(H,0,sizeof H);memset(B,0,8L*(W-1)*n);
 for(int k=0;k<n;k++){int i;double f;hat(wk,W,fmax(1,d[k].w),&i,&f);double h[W]={0};h[i]=1-f;h[i+1]=f;for(int a=1;a<W;a++){B[(a-1)*(long)n+k]=h[a];for(int e=1;e<W;e++)H[(a-1)*(W-1)+e-1]+=h[a]*h[e];}}
 invert(H,W-1,B,n);
 for(int a=0;a<W;a++)for(int j=0;j<M;j++)V[a][j]=-.03*level*wk[a]*s[j]/(s[j]+20); // somewhere to begin
 RacePurse t={2,W,J,{-1e9,1e9}};memcpy(t.w,wk,sizeof wk);memcpy(t.s,sk,sizeof sk);double far=1;
 for(int turn=0;turn<24&&far>1e-3;turn++){
  for(int a=0;a<W;a++){for(int k=0;k<J;k++){int j=0;while(s[j]<sk[k])j++;t.g[0][a][k]=t.g[1][a][k]=(V[a][0]-V[a][j])/level;}t.u[0][a]=t.u[1][a]=wk[a]+V[a][0];}
  memset(A,0,sizeof A);memset(b,0,sizeof b);
  #pragma omp parallel
  {
  #pragma omp for schedule(dynamic)
  for(int j=0;j<M;j++){
   for(int k=0;k<n;k++){double v[7],x[7],p[7];for(int i=0;i<7;i++)v[i]=d[k].next[i];RaceCurves q;raceCurves(&t,v,level,&q);double S=(s[j]+1)*c,left=(S-raceSolve(&q,S,level,x))/c;purseOdds(x,p);
    double to[W]={0},add=0;for(int i=0;i<7;i++){int a;double f;add+=(1/7.-p[i])*v[i];if(-v[i]<.5)continue;hat(wk,W,fmax(1,-v[i]),&a,&f);to[a]+=p[i]*(1-f);to[a+1]+=p[i]*f;}int e;double f;hat(s,M,left,&e,&f);
    for(int r=1;r<W;r++){double z=B[(r-1)*(long)n+k];if(!z)continue;int at=(r-1)*M+j;b[at]+=z*add;for(int a=1;a<W;a++){A[at*(long)U+(a-1)*M+e]-=Later*z*to[a]*(1-f);A[at*(long)U+(a-1)*M+e+1]-=Later*z*to[a]*f;}}}}}
  for(int i=0;i<U;i++)A[i*(long)U+i]+=1;
  invert(A,U,b,1);far=0;for(int a=1;a<W;a++)for(int j=0;j<M;j++){double z=fmax(1-wk[a],b[(a-1)*M+j]);far=fmax(far,fabs(z-V[a][j])/(wk[a]+fabs(z)));V[a][j]=fmax(1-wk[a],V[a][j]+(turn<6?1:.4)*(z-V[a][j]));}
  if(getenv("LOUD"))fprintf(stderr,"  %d %.2g %.3f %.3f\n",turn,far,V[W-2][0],V[W-2][M-1]);}
 double by=(110+V[6][0])/110;*whole=wk[W-1]+V[W-1][0];for(int a=0;a<W;a++){u[a]=(wk[a]+V[a][0])/by;for(int k=0;k<J;k++){int j=0;while(s[j]<sk[k])j++;g[a][k]=(V[a][0]-V[a][j])/level/by;}}return far;}
int main(int argc,char**argv){
 if(getenv("LATER"))Later=atof(getenv("LATER"));
 {double z=0;for(int j=0;j<M;j++){s[j]=z;z+=z<16?1:z<32?2:z<64?4:z<128?16:32;}assert(s[M-1]==256);}
 int kind=atoi(argv[1]),most=atoi(argv[2]),L=argc-4;static double u[PL][W],g[PL][W][J];double level[PL];
 for(int a=0;a<L;a++){
  char*e=strchr(argv[4+a],'=');*e=0;level[a]=atof(argv[4+a]);Sample*d=0;long n=0;
  for(char*f=strtok(e+1,",");f;f=strtok(0,",")){FILE*h=fopen(f,"rb");assert(h);float r[2][Rec];int have=fread(r[0],4,Rec,h)==Rec;while(have&&fread(r[1],4,Rec,h)==Rec){
    int32_t*i=(int32_t*)r[0],*j=(int32_t*)r[1];if(i[0]==j[0]){d=realloc(d,(n+1)*sizeof*d);d[n].w=-r[0][5+7*kind+i[4]];memcpy(d[n++].next,r[1]+5+7*kind,28);}memcpy(r[0],r[1],4*Rec);}fclose(h);}
  int N=n<most?n:most;for(int k=0;k<N;k++)d[k]=d[(long)(k*(double)n/N)];double whole,z=level[a]?level[a]:.3,far=row(d,N,z,u[a],g[a],&whole);
  if(!level[a]){double u2[W],g2[W][J];far=fmax(far,row(d,N,-z,u2,g2,&whole));for(int i=0;i<W;i++){u[a][i]=(u[a][i]+u2[i])/2;for(int j=0;j<J;j++)g[a][i][j]=(g[a][i][j]+g2[i][j])/2;}}
  fprintf(stderr,"level %g: %d of %ld deals, %.1f pieces from %g without luck, still moving %.2g\n",level[a],N,n,whole,wk[W-1],far);free(d);
 }
 FILE*f=fopen(argv[3],"w");fprintf(f,"%d %d %d\n",L,W,J);for(int a=0;a<L;a++)fprintf(f,"%g ",level[a]);fputc('\n',f);for(int i=0;i<W;i++)fprintf(f,"%g ",wk[i]);fputc('\n',f);for(int j=0;j<J;j++)fprintf(f,"%g ",sk[j]);fputc('\n',f);
 for(int a=0;a<L;a++){for(int i=0;i<W;i++)fprintf(f,"%.0f ",1e3*u[a][i]);fputc('\n',f);for(int i=0;i<W;i++)for(int j=0;j<J;j++)fprintf(f,j+1<J?"%.0f ":"%.0f\n",1e3*g[a][i][j]);}fclose(f);
}
