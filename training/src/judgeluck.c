/* As judge.c, for dealing luck by the `share` rule of budget.h: x is minus the average of exp(z u) over how the race can go on
   from each piece, u being the rarity of the final number of Tetrises (forecast.h). z is BUDGET, the forecast FORECAST, the
   table of the player's races LUCK_TABLE and the race LENGTH pieces. The judge has to be the player itself, without search.
   LAPSE and MISTAKE=near, as in mode.c, are a player that slips. JUDGE_LAPSE is the
   judge's own LAPSE when it isn't the player. Whoever deals calls judgeLeft and judgeMade first. */
#define main unusedMain
#include "zen.c"
#undef main
#include "forecast.h"
static int left,made;static double lapse;static double weight[Most+1],places[Most+1];static Forecast fore;
#define SHOWN __attribute__((visibility("default")))
SHOWN void judgeLeft(int n){left=n;}
SHOWN void judgeMade(int n){made=n;}
SHOWN void judgeOpen(const char *model){
 initTables();initBasis();readNet(model,&s.target);build(&s.target,&slow);
 FILE *f=fopen(getenv("FORECAST"),"rb");assert(f&&fread(&fore,sizeof fore,1,f)==1&&fgetc(f)==EOF);fclose(f);
 if(getenv("JUDGE_LAPSE"))lapse=atof(getenv("JUDGE_LAPSE"));else if(getenv("LAPSE")){lapse=atof(getenv("LAPSE"));assert(getenv("MISTAKE")&&!strcmp(getenv("MISTAKE"),"near"));}
 luckWeights(getenv("LUCK_TABLE"),atoi(getenv("LENGTH")),getenv("BUDGET")?atof(getenv("BUDGET")):0,weight);
 luckPlaces(getenv("LUCK_TABLE"),atoi(getenv("LENGTH")),places);
}
static void each(const uint16_t *rows,const double *w,double sign,double *x){
 Board b={0};for(int i=0;i<20;i++){b.rows[i]=rows[i];for(int j=0;j<10;j++)if(rows[i]>>j&1)b.cols[9-j]|=1u<<(19-i);}
 for(int q=0;q<7;q++)x[q]=sign*luckWorth(&fore,b,q,left,made,w,lapse);
}
SHOWN void judgeRisks(const uint16_t *rows,double *x){each(rows,weight,-1,x);}
SHOWN void judgePlaces(const uint16_t *rows,double *x){each(rows,places,1,x);} // the average u after each piece
