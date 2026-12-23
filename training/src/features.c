/* A network's hidden layers as a library, for a forecast (forecast.h) of a player that has none of its own. */
#define main unusedMain
#include "zen.c"
#undef main
#include "forecast.h"
#define SHOWN __attribute__((visibility("default")))
SHOWN void featuresOpen(const char *model){initTables();initBasis();readNet(model,&s.target);build(&s.target,&slow);}
SHOWN int featuresLook(const uint16_t *rows,int left,float *x){
 Board b={0};for(int i=0;i<20;i++){b.rows[i]=rows[i];for(int j=0;j<10;j++)if(rows[i]>>j&1)b.cols[9-j]|=1u<<(19-i);}
 forecastInputs(b,left,x);return FIn;
}
