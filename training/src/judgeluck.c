/* As judge.c, for dealing luck by the `share` rule of budget.h: x is minus the average of exp(z u) over how the race can go on
   from each piece, u being the rarity of the final number of Tetrises (forecast.h). z is BUDGET, the forecast FORECAST, the
   table of the player's races LUCK_TABLE and the race LENGTH pieces. The judge has to be the player itself, without search.
   Whoever deals calls judgeLeft and judgeMade first. */
#define main unusedMain
#include "zen.c"
#undef main
#include "forecast.h"
static int left,made;static double weight[Most+1];static Forecast fore;
#define SHOWN __attribute__((visibility("default")))
SHOWN void judgeLeft(int n){left=n;}
SHOWN void judgeMade(int n){made=n;}
SHOWN void judgeOpen(const char *model){
 initTables();initBasis();readNet(model,&s.target);build(&s.target,&slow);
 FILE *f=fopen(getenv("FORECAST"),"rb");assert(f&&fread(&fore,sizeof fore,1,f)==1&&fgetc(f)==EOF);fclose(f);
 luckWeights(getenv("LUCK_TABLE"),atoi(getenv("LENGTH")),atof(getenv("BUDGET")),weight);
}
SHOWN void judgeRisks(const uint16_t *rows,double *x){
 Board b={0};for(int i=0;i<20;i++){b.rows[i]=rows[i];for(int j=0;j<10;j++)if(rows[i]>>j&1)b.cols[9-j]|=1u<<(19-i);}
 for(int q=0;q<7;q++){
  Board a=move(b,q,left);int t=made+(!a.finished&&a.linesCleared==4);double m=0;
  if(a.finished||!left)m=weight[t<Most?t:Most];
  else{ForecastCache c;a.score=a.linesCleared=a.tetrises=0;forecastBoard(&fore,&a,left,&c);for(int k=0;k<=Most;k++)m+=c.p[k]*weight[t+k<Most?t+k:Most];}
  x[q]=-m;
 }
}
