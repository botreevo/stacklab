/* Checks of the best solve's small table (src/smallbudget.h): gcc -O2 -fopenmp -Isrc tools/smallcheck.c -lm -o smallcheck; smallcheck UP DOWN OTHER_UP OTHER_DOWN BIG FILE.deals7...
   On kept boards, one in 100. OTHERs: small tables too (every h kept, say). BIG: solve.table, or - for none, by the short solver of src/pushbudget.h, above 0 only. 1: how far the xs are apart, as a share of what the deal spends (roots of sums), with the level's even share of the budget left. 2: the level in steps of .01 from -10 to 20: the most any piece's odds move in a step. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <assert.h>
#include "pushbudget.h"
static Small T[4];
int main(int argc,char**argv){if(getenv("EPS"))smallEps=atof(getenv("EPS"));for(int i=0;i<4;i++)assert(smallRead(T+i,argv[1+i]));int big=strcmp(argv[5],"-");if(big)budgetSetup(argv[5],"price");
 double(*Q)[7]=0;int*H=0,n=0,cap=0;long seen=0;for(int a=6;a<argc;a++){FILE*f=fopen(argv[a],"rb");assert(f);int r[3];float q[7];while(fread(r,4,3,f)==3&&fread(q,4,7,f)==7)if(r[1]>3&&seen++%100==0){if(n==cap)Q=realloc(Q,(cap=cap*2+1024)*sizeof*Q),H=realloc(H,cap*sizeof*H);for(int i=0;i<7;i++)Q[n][i]=q[i];H[n++]=r[1];}fclose(f);}
 printf("%d boards\nlevel, other table's x apart, big table's x apart, spent here, other, big (a share of the budget left)\n",n);
 double Ls[]={-10,-5,-2,-1,1,2,5,7,10,15,20};for(int l=0;l<11;l++){double L=Ls[l],d1=0,d2=0,s=0,s1=0,s2=0,all=0;int up=L>0;for(int i=0;i<n;i++){double B=(H[i]-2)*pow(.0425*L,2),x[7],y[7],z[7]={0};s+=smallDeal(T+!up,Q[i],H[i],B,up?1:-1,x);s1+=smallDeal(T+2+!up,Q[i],H[i],B,up?1:-1,y);if(big&&up)s2+=budgetDeal(Q[i],H[i],B,z);all+=B;for(int k=0;k<7;k++)d1+=pow(x[k]-y[k],2)/7,d2+=pow(x[k]-z[k],2)/7;}
  printf("%g, %.3f, %.3f, %.4f, %.4f, %.4f\n",L,sqrt(d1/s),big&&up?sqrt(d2/s):0,s/all,s1/all,s2/all);}
 double*most=calloc(n,8),*where=calloc(n,8);
 #pragma omp parallel for schedule(dynamic)
 for(int i=0;i<n;i+=5){double last[7];for(int s=-1000;s<=2000;s++){double L=s*.01,x[7]={0},p[7];if(s)smallDeal(T+(s<0),Q[i],H[i],(H[i]-2)*pow(.0425*L,2),s>0?1:-1,x);smallOdds(x,p);if(s>-1000)for(int k=0;k<7;k++)if(fabs(p[k]-last[k])>most[i])most[i]=fabs(p[k]-last[k]),where[i]=L;memcpy(last,p,sizeof p);}}
 double top=0;int over[5]={0},m=0,at=0;for(int i=0;i<n;i+=5){m++;if(most[i]>top)top=most[i],at=i;for(int t=0;t<5;t++)over[t]+=most[i]>(double[]){.005,.01,.02,.05,.1}[t];}
 printf("levels in steps of .01, %d boards: the most a piece's odds move in one step: %.4f (level %g, %d to come). Boards with a step over .005 .01 .02 .05 .1: %d %d %d %d %d\n",m,top,where[at],H[at],over[0],over[1],over[2],over[3],over[4]);for(int i=0,k=0;i<n&&k<8;i+=5)if(most[i]>.05){k++;printf("  %.3f at %g, %d to come, q",most[i],where[i],H[i]);for(int j=0;j<7;j++)printf(" %.3g",Q[i][j]);puts("");}}
