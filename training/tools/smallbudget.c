/* The small table of the best solve (src/smallbudget.h), from hunts kept with DUMPS=1:
   gcc -O3 -march=native -ffast-math -fopenmp -Isrc tools/smallbudget.c -lm -o smallbudget; smallbudget SIGN OUT.full OUT.small FILE.deals7...     SIGN 1 helps, -1 hurts
   Going back from the third from last: what each kept board is worth with b left, dealt by this rule itself; then ln odds of that against ln chance, straight between the z knots, by a smooth logistic fit. OUT.full keeps every h; OUT.small the few h knots nearest to it in the least squares sense. Whole hundredths.
   Above level 0 a budget's fit counts most the hunts of the level (after the K in a file's name) that has about that much left by then: on boards where the chance is sliding, a piece chosen for its chance does worse than that chance says, and only hunts with that much luck show how much. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <assert.h>
#include "smallbudget.h"
static const double Hs[]={5,6,7,8,9,10,12,15,19,24,31,40,52,66,82,100},Bs[]={0,.1,.25,.425,.65,.9,1.2,1.5,1.9,2.4,3,3.7,4.5,5.5,6.8,8.5},Zs[]={-18,-16,-14,-12,-10,-9,-8,-7,-6,-5,-4,-3,-2,-1.4,-.7,-.3,0};
enum{NH=sizeof Hs/8,NB=sizeof Bs/8,NZ=sizeof Zs/8};
typedef struct{int next,k;float q[7],level;}Row;static Row*rows[101];static int count[101],cap[101];static Small T;
static void solve(int n,double*A,double*g){for(int a=0;a<n;a++){double d=A[a*n+a];for(int b=a+1;b<n;b++){double r=A[b*n+a]/d;if(r==0)continue;for(int c=a;c<n;c++)A[b*n+c]-=r*A[a*n+c];g[b]-=r*g[a];}}for(int a=n-1;a>=0;a--){for(int b=a+1;b<n;b++)g[a]-=A[a*n+b]*g[b];g[a]/=A[a*n+a];}}
static void fit(int n,const int*cell,const float*frac,const float*y,const float*own,const double*prior,double*w){ // smooth: second differences; and a light pull to the next h's shape
 double lam=fmax(1,n)*2e-4,tie=prior?fmax(1,n)*2e-5:0;double mean=0;for(int i=0;i<n;i++)mean+=y[i]/n;mean=fmin(1-1e-12,fmax(1e-16,mean));if(prior)memcpy(w,prior,NZ*8);else for(int k=0;k<NZ;k++)w[k]=fmax(-40,log(mean/(1-mean))+Zs[k]-Zs[NZ/2]);
 for(int it=0;it<60;it++){double A[NZ*NZ]={0},g[NZ]={0};
  for(int i=0;i<n;i++){int c=cell[i];double t=frac[i],u=1-t,e=fmax(-40,fmin(36,u*w[c]+t*w[c+1])),v=1/(1+exp(-e)),r=v-y[i],s=fmax(v*(1-v),1e-18);
   double sc=own[i]/fmax(sqrt(s),1e-7);r*=sc*.3;s*=sc*.3; // between plain likelihood and relative error, so that rare boards and near certain ones both count
   g[c]+=u*r;g[c+1]+=t*r;A[c*NZ+c]+=u*u*s;A[c*NZ+c+1]+=u*t*s;A[(c+1)*NZ+c]+=u*t*s;A[(c+1)*NZ+c+1]+=t*t*s;}
  double L=lam*1e-2;for(int k=1;k<NZ-1;k++){double a=1/(Zs[k]-Zs[k-1]),b=1/(Zs[k+1]-Zs[k]),q[3]={a,-a-b,b},d=q[0]*w[k-1]+q[1]*w[k]+q[2]*w[k+1];for(int i=0;i<3;i++){g[k-1+i]+=L*q[i]*d;for(int j=0;j<3;j++)A[(k-1+i)*NZ+k-1+j]+=L*q[i]*q[j];}}
  for(int k=0;k<NZ;k++){double t=(prior?tie:1e-7*n)*1e-2+1e-9;g[k]+=prior?t*(w[k]-prior[k]):0;A[k*NZ+k]+=t;}
  solve(NZ,A,g);double big=0;for(int k=0;k<NZ;k++)big=fmax(big,fabs(g[k]));double st=big>3?3/big:1;for(int k=0;k<NZ;k++)w[k]=fmax(-60,fmin(36,w[k]-st*g[k]));if(big<1e-4)break;}
 for(int again=1;again;){again=0;for(int k=0;k<NZ-1;k++)if(w[k]>w[k+1]+1e-9){w[k]=w[k+1]=(w[k]+w[k+1])/2;again=1;}}}
static void put(const char*file){FILE*f=fopen(file,"w");fprintf(f,"%d %d %d\n",T.nh,T.nb,T.nz);for(int i=0;i<T.nh;i++)fprintf(f,"%g ",T.h[i]);fputc('\n',f);for(int i=0;i<T.nb;i++)fprintf(f,"%g ",T.b[i]);fputc('\n',f);for(int i=0;i<T.nz;i++)fprintf(f,"%g ",T.z[i]);fputc('\n',f);for(int i=0;i<T.nh;i++)for(int j=0;j<T.nb;j++)for(int k=0;k<T.nz;k++)fprintf(f,"%d%c",(int)lround(T.v[i][j][k]*100),k<T.nz-1?' ':'\n');fclose(f);}
int main(int argc,char**argv){int sign=atoi(argv[1]);
 for(int a=4;a<argc;a++){FILE*f=fopen(argv[a],"rb");assert(f);char*at=strrchr(argv[a],'K');float level=at?fabs(atof(at+1)):0;int g=-1,h=0,r[3];float q[7];while(fread(r,4,3,f)==3&&fread(q,4,7,f)==7){if(r[0]!=g)g=r[0],h=0;int H=r[1];if(count[H]==cap[H])rows[H]=realloc(rows[H],(cap[H]=cap[H]*2+1024)*sizeof(Row));if(h==H+1)rows[h][count[h]-1].next=count[H];Row*w=rows[H]+count[H]++;w->next=-1;w->k=r[2];w->level=level;memcpy(w->q,q,28);h=H;}fclose(f);}
 T.nh=SH;T.nb=NB;T.nz=NZ;for(int i=0;i<SH;i++)T.h[i]=i+4;memcpy(T.b,Bs,sizeof Bs);memcpy(T.z,Zs,sizeof Zs);
 float*val=0;
 for(int h=4;h<=100;h++){int n=count[h];float*new=malloc((size_t)n*NB*4);
  if(h>4){int use=0,*cell=malloc(n*4),*who=malloc(n*4);float*frac=malloc(n*4);for(int i=0;i<n;i++){double q=rows[h][i].q[rows[h][i].k];if(q>0){double z=fmax(Zs[0],log(fmin(1,q)));int c=0;while(c<NZ-2&&z>Zs[c+1])c++;who[use]=i;cell[use]=c;frac[use++]=(z-Zs[c])/(Zs[c+1]-Zs[c]);}}
   #pragma omp parallel for schedule(dynamic)
   for(int j=0;j<NB;j++){float*y=malloc(use*4),*own=malloc(use*4);double at=fmin(20,Bs[j]/(.0425*sqrt(h-2)));for(int i=0;i<use;i++){double e=log((at+1)/(rows[h][who[i]].level+1))/.4;own[i]=sign<0?1:.02+exp(-e*e/2);}for(int i=0;i<use;i++){int t=rows[h][who[i]].next;y[i]=t<0?0:val[(size_t)t*NB+j];}fit(use,cell,frac,y,own,h>5?T.v[h-5][j]:0,T.v[h-4][j]);free(y);free(own);}
   for(int k=0;k<NZ;k++)for(int j=1;j<NB;j++)if(sign*(T.v[h-4][j][k]-T.v[h-4][j-1][k])<0)T.v[h-4][j][k]=T.v[h-4][j-1][k];
   free(cell);free(who);free(frac);}
  #pragma omp parallel for schedule(dynamic,64)
  for(int i=0;i<n;i++){Row*r=rows[h]+i;double q[7];for(int k=0;k<7;k++)q[k]=r->q[k];SmallCurve c[7];smallCurves(&T,q,h,c);for(int j=0;j<NB;j++){double x[7],p[7],B=Bs[j]*Bs[j],m=smallSolve(&T,c,B,sign,x),v=0;smallOdds(x,p);for(int k=0;k<7;k++)v+=p[k]*smallV(&T,c+k,sqrt(fmax(0,B-m)),sign,0);new[(size_t)i*NB+j]=v;}}
  free(val);val=new;}
 for(int j=0;j<NB;j++){double t=0;for(int i=0;i<count[100];i++)t+=val[(size_t)i*NB+j]/count[100];printf("%g,%.2f,%.4f\n",Bs[j],Bs[j]/(.0425*sqrt(98)),100*t);}
 put(argv[2]);
 Small F=T;T.nh=NH;memcpy(T.h,Hs,sizeof Hs);
 for(int j=0;j<NB;j++)for(int k=0;k<NZ;k++){double A[NH*NH]={0},g[NH]={0};for(int h=5;h<=100;h++){int a=0;while(a<NH-2&&h>Hs[a+1])a++;double t=(h-Hs[a])/(Hs[a+1]-Hs[a]),u=1-t,y=F.v[h-4][j][k];A[a*NH+a]+=u*u;A[a*NH+a+1]+=u*t;A[(a+1)*NH+a]+=u*t;A[(a+1)*NH+a+1]+=t*t;g[a]+=u*y;g[a+1]+=t*y;}solve(NH,A,g);for(int a=0;a<NH;a++)T.v[a][j][k]=g[a];}
 for(int a=0;a<NH;a++)for(int j=0;j<NB;j++)for(int again=1;again;){again=0;for(int k=0;k<NZ-1;k++)if(T.v[a][j][k]>T.v[a][j][k+1]+1e-9){T.v[a][j][k]=T.v[a][j][k+1]=(T.v[a][j][k]+T.v[a][j][k+1])/2;again=1;}}
 put(argv[3]);}
