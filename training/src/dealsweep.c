/* Does the one trained dealer's dealing jump as the level changes? dealsweep NET CURVE KEEP...    KEEP: practice deals kept by pushten.c (KEEP), CURVE: lines "level price purse strength" in rising order, purse below 0 for bad luck, strength the approved design's
   Takes deals across the hunts. At each level the purse is what the start would leave with even spending, the level's x pieces to come / 100. Prints for each step between two levels the largest change in any one piece's odds, by the dealer and by the approved design.
   Build: gcc -O3 -march=native -ffast-math -Isrc src/dealsweep.c -lm */
#include "dealernet.h"
#include "dealp.h"
#include <stdlib.h>
#include <assert.h>
int main(int argc,char**argv){assert(argc>3);static DealP net;assert(pRead(&net,argv[1]));static double L[2000][4];int n=0;FILE*f=fopen(argv[2],"r");assert(f);while(fscanf(f,"%lf%lf%lf%lf",L[n],L[n]+1,L[n]+2,L[n]+3)==4)n++;
 static double most[2000][2],sum[2000][2];static int over[2000][2];int boards=0;
 for(int a=3;a<argc;a++){FILE*g=fopen(argv[a],"rb");assert(g);static Deal d;for(long i=0;fread(&d,sizeof d,1,g)==1;i++){if(i%997||d.left<5)continue;boards++;float was[2][7];
  for(int l=0;l<n;l++){int sign=L[l][2]<0?-1:1;PCurve c[7];float x[7],p[7],luck,top=-99;for(int q=0;q<7;q++){top=fmaxf(top,d.lnq[q]);if(d.lnq[q]<-90)pDead(sign,c+q);else pCurve(&net,d.lnq[q],d.left-1,d.f[q][0],L[l][1],sign,c+q,0);}
   pDeal(c,fabs(L[l][2])*d.left/100,L[l][1],sign,x,p,6,&luck);double z=0,w[7];for(int q=0;q<7;q++)z+=w[q]=exp(L[l][3]*fmaxf(d.lnq[q]-top,-6.9078f));
   for(int r=0;r<2;r++){double m=0;for(int q=0;q<7;q++){float o=r?w[q]/z:p[q];m=fmax(m,fabs(o-was[r][q]));was[r][q]=o;}if(l){most[l][r]=fmax(most[l][r],m);sum[l][r]+=m;over[l][r]+=m>.05;}}}}fclose(g);}
 printf("from,to,boards,dealer_most,dealer_mean,dealer_over_5_points,approved_most,approved_mean,approved_over_5_points\n");for(int l=1;l<n;l++){printf("%g,%g,%d",L[l-1][0],L[l][0],boards);for(int r=0;r<2;r++)printf(",%.4f,%.5f,%d",most[l][r],sum[l][r]/boards,over[l][r]);puts("");}}
