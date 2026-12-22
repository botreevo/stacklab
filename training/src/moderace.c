/* Races of a fixed length with kind or unkind pieces: tilt.h's odds at a strength from -1 (kind) to 1 (unkind),
   ranked by one judge whoever is playing. Players, their slips (LAPSE, MISTAKE) and the build are as in mode.c.

   moderace JUDGE.so JUDGE.bin PLAYER STRENGTH FIRST LAST LENGTH

   With RATIO=r in the environment the odds are instead in proportion to r^((4-place)/6), place 1 being the judge's best
   piece and 7 its worst, so the best is r times as likely as the worst. Above 1 is kind, below 1 unkind.

   With BUDGET=b the odds are the best ones for the player, or the worst if b is below 0, that BUDGET_RULE allows for b by
   the judge's values: budget.h. They have to be values and not just an order: judgerace.c, judgeboth.c or judgebudget.c. A
   player built with BUDGETS is told b, or PLAYER_BUDGET if that's given.

   WORTHS=n prints instead, for every nth piece, race,piece number and what the judge says each of the seven is worth.

   A line for each race: race,tetrises,points,pieces,topped,singles,doubles,triples,last, with points on the normal scores and
   last the piece that made the last Tetris, from 1, or 0 for none.
   Pieces and slips depend only on the race and, for pieces, the board, so players and strengths share their luck.
   A KIND=3 network needs CAP=LENGTH and counts its clock down as in a race. */
#define PLAYERS_ONLY
#include "mode.c"
#include "budget.h"
static uint32_t mixed(uint32_t x){x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;return x^x>>16;}
static double favour; // the log of RATIO
static void byRatio(const double *x,double *p){
 double sum=0;
 for(int i=0;i<7;i++){int below=0,same=0;for(int j=0;j<7;j++){below+=x[j]<x[i];same+=x[j]==x[i];}sum+=p[i]=exp(favour*(4-below-(same+1)/2.)/6);}
 for(int i=0;i<7;i++)p[i]/=sum;
}
int main(int argc,char **argv){
 assert(argc==8);
 void *lib=dlopen(argv[1],RTLD_NOW|RTLD_LOCAL);if(!lib){fprintf(stderr,"%s\n",dlerror());return 1;}
 void (*open)(const char*)=(void(*)(const char*))dlsym(lib,"judgeOpen");
 void (*risks)(const uint16_t*,double*)=(void(*)(const uint16_t*,double*))dlsym(lib,"judgeRisks");
 void (*leaves)(int)=(void(*)(int))dlsym(lib,"judgeLeft");open(argv[2]);openPlayer(argv[3]);
 double strength=atof(argv[4]);int first=atoi(argv[5]),last=atoi(argv[6]),length=atoi(argv[7]);
 assert(strength>=-1&&strength<=1&&(KIND!=3||length==CAP));
 if(getenv("RATIO"))favour=log(atof(getenv("RATIO")));assert(!favour||!strength);
 double budget=getenv("BUDGET")?atof(getenv("BUDGET")):0;Rule *rule=budget?ruleOf(getenv("BUDGET_RULE")):0;assert(!budget||(!favour&&!strength));
#if BUDGETS
 budgetTo(getenv("PLAYER_BUDGET")?atof(getenv("PLAYER_BUDGET")):budget);
#endif
 lapse=getenv("LAPSE")?atof(getenv("LAPSE")):0;
 if(getenv("MISTAKE")){const char *m=getenv("MISTAKE");mistake=!strcmp(m,"near")?Near:!strcmp(m,"lesser")?Lesser:Random;assert(mistake||!strcmp(m,"random"));assert(mistake!=Lesser||KIND==0||KIND==3);}
 int every=getenv("WORTHS")?atoi(getenv("WORTHS")):0;
 for(int race=first;race<=last;race++){
  Pieces dealer={mixed(race)|1u};slips.state=mixed(race^0x51a95e11)|1u;
  Board b={0};
#if BUDGETS
  b.budget=1;
#endif
  int n=0,died=0,last4=0,clears[5]={0};
  while(n<length&&!died){
   double x[7]={0},p[7];if(leaves)leaves(length-1-n);if(strength||favour||budget||(every&&n%every==0))risks(b.rows,x);
   if(every&&n%every==0){printf("%d,%d",race,n);for(int i=0;i<7;i++)printf(",%.7g",-x[i]);puts("");}
   if(budget){for(int i=0;i<7;i++)x[i]=-x[i];rule(budget,x,p);}else if(favour)byRatio(x,p);else tilted(x,strength,p);
   int piece=dealBy(p,&dealer);toCome=length-1-n;
   Board a=place(b,piece);died=a.finished;n++;if(!died)clears[a.linesCleared]++;if(!died&&a.linesCleared==4)last4=n;
   b=a;b.linesCleared=b.score=b.tetrises=0;
  }
  if(!every)printf("%d,%d,%d,%d,%d,%d,%d,%d,%d\n",race,clears[4],40*clears[1]+100*clears[2]+300*clears[3]+1200*clears[4],n,died,clears[1],clears[2],clears[3],last4);
 }
}
