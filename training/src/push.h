/* Luck counted as push. For a deal with worths w: x = s times (w less the seven's average), and the odds are softmax(x). Push is the root mean square of x, over the seven outcomes and all the deals counted.
   EACH=1: every deal is scaled by its own spread instead, so that each one's push is s (0 where the seven are worth the same). */
#pragma once
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
typedef struct{int n;double ms,got,due,var,low;}Push; // deals, and sums over them: mean square of x, ln(7p) of the piece dealt, that sum's expectation, mean square of w less its average, the part of ms from pieces marked low
static FILE*pushDeals; // DEALS=file: every counted deal's mean square of x, float32
static int pushEach;
static void pushSetup(void){pushEach=getenv("EACH")!=0;if(getenv("DEALS")){pushDeals=fopen(getenv("DEALS"),"wb");if(!pushDeals)abort();}}
static double pushOdds(const double*w,double s,double*x,double*p){ // returns the mean square of w less its average
 double mean=0,var=0,top=-1e300,sum=0;for(int i=0;i<7;i++)mean+=w[i]/7;for(int i=0;i<7;i++)var+=(w[i]-mean)*(w[i]-mean)/7;
 if(pushEach)s=var>1e-18?s/sqrt(var):0;
 for(int i=0;i<7;i++){x[i]=s*(w[i]-mean);if(x[i]>top)top=x[i];}
 for(int i=0;i<7;i++)sum+=p[i]=exp(x[i]-top);for(int i=0;i<7;i++)p[i]/=sum;return var;}
static void pushCount(Push*t,const double*x,const double*p,double var,int dealt,const int*low){
 double ms=0;for(int i=0;i<7;i++){ms+=x[i]*x[i]/7;if(low&&low[i])t->low+=x[i]*x[i]/7;if(p[i]>0)t->due+=p[i]*log(7*p[i]);}
 t->n++;t->ms+=ms;t->var+=var;t->got+=log(7*p[dealt]);if(pushDeals){float f=ms;fwrite(&f,4,1,pushDeals);}}
