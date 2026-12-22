// The odds of every design add up to 1, keep the worst pieces likeliest, and are dealt as stated.
#include <assert.h>
#include "board.h"
#include "designs.h"
int main(void){
 Pieces r={5};double x[7],p[7];
 for(int d=0;d<Designs;d++)for(int t=0;t<2000;t++){
  double s=uniform(&r);int last=t%8-1;for(int i=0;i<7;i++)x[i]=exp(-15*uniform(&r))*(uniform(&r)<.8);
  odds(d,s,10,x,t,last,p);double sum=0;for(int i=0;i<7;i++){assert(p[i]>=-1e-12);sum+=p[i];}assert(fabs(sum-1)<1e-9);
  if(d==Rank||d==Size)for(int i=0;i<7;i++)for(int j=0;j<7;j++)if(x[i]>x[j])assert(p[i]>=p[j]);
  if(d==Floor)assert(p[0]>=1/7.-1e-12);
  if(d==Drought)assert(p[0]<=1/7.);
  if(t<3){int n=200000,c[7]={0};for(int i=0;i<n;i++)c[dealBy(p,&r)]++;for(int i=0;i<7;i++)assert(fabs(c[i]/(double)n-p[i])<.006);}
  odds(d,0,10,x,t,last,p);for(int i=0;i<7;i++)assert(fabs(p[i]-1/7.)<1e-12);
 }
 double same[7]={.2,.2,.2,.2,.2,.2,.2};odds(Size,1,10,same,0,0,p);assert(fabs(p[3]-1/7.)<1e-12);
 puts("designs ok");
}
