/* Lets race.c's searches play a dial (both.c) in races: DIALRACE=1. Included by race.c in place of eval.c.
   A board is worth 1000 x points - price x risk, and a death what an empty board is less the price, as in both.c's MOVE=1: before
   each move the price is set to the Tetrises still to come, from the rate table named by RATES. At the end of the race a board is
   worth nothing. Values one piece further off are discounted, as the dial was trained. Build with both.c's flags for the
   dial, and PLAY_H=RACE_H. */
#define NOMAIN
#include "both.c"
static float ended,setTo; // a death, in points; pieces left when the price was set
static float value(Board b,int n){
 if(n<=0)return 0;
 if(b.finished)return ended;
 float risk;b.horizon=1;double q=bothAt(0,&b,&s.target,&slow,&risk);return 1000.*q-price*exp(risk);
}
static void setLeft(int left){
 if(left==setTo)return;
 setTo=left;setPrice(1200*toCome(left,1));Board b={0};b.horizon=1;float risk;
 ended=(REBORN?1000.*bothAt(0,&b,&s.target,&slow,&risk):0)-price;
}
static Board play(Board b,int p,int h){
 Board a[MAXC];int n=choices(&b,p,a),best=0;if(!n){b.finished=1;return b;}
 double v=-INFINITY;for(int j=0;j<n;j++){double u=(a[j].score-b.score)+(double)value(a[j],h-1);if(u>v){v=u;best=j;}}
 return a[best];
}
static void setup(int argc,char **argv){
 assert(argc==3);initTables();initBasis();FILE *f=fopen(argv[2],"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);
 build(&s.target,&slow);readRates(getenv("RATES"));
}
#define price searchPrice // adaptive.h has its own
#define looks searchLooks
#define ahead searchAhead // and these are both.c's names too
#define landing prunerLanding
#define PASSED DISCOUNT
