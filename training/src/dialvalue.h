/* Lets race.c's searches play a dial (both.c) in races: DIALRACE=1. Included by race.c in place of eval.c.
   A board is worth 1000 x points - price x risk, and a death what an empty board is less the price, as in both.c. The price of
   a life is the Tetrises still to come with the pieces left on the board being valued, from the rate table named by RATES, or
   with LIFE_SHARE=x in the environment with x times those pieces. With LIFE_FIXED=x it's x Tetrises all race. So
   it hardly differs from MOVE=1 in both.c, which holds it at the move's own price through the search, and what MEMO remembers
   stays right from move to move. At the end of the race a board is worth nothing. Values one piece further off are
   discounted, as the dial was trained. Build with both.c's flags for the dial, and PLAY_H=RACE_H. */
#define NOMAIN
#include "both.c"
static struct {float turn[INPUTS],ended;double price;} at[RACE_H+1]; // by pieces left: the dial's inputs, a death in points, a life
static int turned;
static void turnTo(int left){if(left!=turned){turned=left;memcpy(basis[1],at[left].turn,sizeof at->turn);price=at[left].price;}}
static float value(Board b,int n){
 if(n<=0)return 0;
 if(b.finished)return at[n].ended;
 turnTo(n);float risk;b.horizon=1;double q=bothAt(0,&b,&s.target,&slow,&risk);return 1000.*q-price*exp(risk);
}
static Board play(Board b,int p,int h){
 Board a[MAXC];int n=choices(&b,p,a),best=0;if(!n){b.finished=1;return b;}
 double v=-INFINITY;for(int j=0;j<n;j++){double u=(a[j].score-b.score)+(double)value(a[j],h-1);if(u>v){v=u;best=j;}}
 return a[best];
}
static void setup(int argc,char **argv){
 assert(argc==3);initTables();initBasis();FILE *f=fopen(argv[2],"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);
 build(&s.target,&slow);readRates(getenv("RATES"));
 double pieceShare=getenv("LIFE_SHARE")?atof(getenv("LIFE_SHARE")):1;
 double fixedLife=getenv("LIFE_FIXED")?atof(getenv("LIFE_FIXED")):0;
 for(int n=1;n<=RACE_H;n++){
  setPrice(1200*(fixedLife?fixedLife:toCome(n,pieceShare)));Board b={0};b.horizon=1;float risk;at[n].price=price;memcpy(at[n].turn,basis[1],sizeof at->turn);
  at[n].ended=(REBORN?1000.*bothAt(0,&b,&s.target,&slow,&risk):0)-price;
 }
 turned=RACE_H;
}
#define price searchPrice // adaptive.h has its own
#define looks searchLooks
#define ahead searchAhead // and these are both.c's names too
#define landing prunerLanding
#define PASSED DISCOUNT
