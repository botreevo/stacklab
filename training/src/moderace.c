/* Races of a fixed length with kind or unkind pieces: tilt.h's odds at a strength from -1 (kind) to 1 (unkind),
   ranked by one judge whoever is playing. Players, their slips (LAPSE, MISTAKE) and the build are as in mode.c.

   moderace JUDGE.so JUDGE.bin PLAYER STRENGTH FIRST LAST LENGTH

   With RATIO=r in the environment the odds are instead in proportion to r^((4-place)/6), place 1 being the judge's best
   piece and 7 its worst, so the best is r times as likely as the worst. Above 1 is kind, below 1 unkind.

   With BUDGET=b the odds are the best ones for the player, or the worst if b is below 0, that BUDGET_RULE allows for b by
   the judge's values: budget.h. They have to be values and not just an order: judgerace.c, judgeboth.c or judgebudget.c. A
   player built with BUDGETS is told b, or PLAYER_BUDGET if that's given.

   DEALING says how two players of the same race come by their pieces, each always at their own odds:
     line      one random number a piece, cut up by the odds in the order IOJLSZT (the default)
     race      an exponential for each of the seven, the same for everyone in the race, and the piece whose exponential over
               its odds is smallest. Players needn't know of each other, and at even odds all get the same pieces
     matched   the same piece as often as can be, given the other player's game in FOLLOW, else from what's left over
   TRACE=file writes that game: race, piece number, piece and the seven odds.

   LUCK=1 adds a last column, the race's luck: over all its pieces, what the judge says the piece dealt was worth, less the
   average over the seven at the odds dealt. It averages 0 whatever the judge. With a judge built for Tetrises only it's in
   thousands of points there too, 1.2 a Tetris.

   With judgeluck.c it's the luck of the pieces instead: how far each piece dealt moved the average final u, against the average over
   the seven at even odds. One more column is the sum over the deals of that move's variance at even odds, so luck has a spread of
   the root of the column's average.

   WORTHS=n prints instead, for every nth piece, race,piece number and what the judge says each of the seven is worth.

   A line for each race: race,tetrises,points,pieces,topped,singles,doubles,triples,last, with points on the normal scores and
   last the piece that made the last Tetris, from 1, or 0 for none.
   SLIPS=n deals other slips to the same races, for telling a player's own accidents from the luck of the pieces.

   Pieces and slips depend only on the race and, for pieces, the board, so players and strengths share their luck.
   A KIND=3 network needs CAP of LENGTH or more, and counts its clock down as in a race. */
#define PLAYERS_ONLY
#include "mode.c"
#include "budget.h"
static uint32_t mixed(uint32_t x){x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;return x^x>>16;}
static double favour; // the log of RATIO
static uint32_t otherSlips; // SLIPS=n
static void byRatio(const double *x,double *p){
 double sum=0;
 for(int i=0;i<7;i++){int below=0,same=0;for(int j=0;j<7;j++){below+=x[j]<x[i];same+=x[j]==x[i];}sum+=p[i]=exp(favour*(4-below-(same+1)/2.)/6);}
 for(int i=0;i<7;i++)p[i]/=sum;
}
static int dealRace(int race,int n,const double *p){
 Pieces own={mixed(race^mixed(n+0x3c6ef372u))|1u};int k=0;double low=INFINITY;
 for(int i=0;i<7;i++){double e=-log(1-uniform(&own))/p[i];if(e<low){low=e;k=i;}}
 return k;
}
// Keep the other's piece q with chance min(own, other's) / other's, else deal from where this player's odds are the higher.
static int dealMatched(int q,const double *theirs,const double *p,Pieces *rng){
 if(uniform(rng)*theirs[q]<p[q])return q;
 double left[7],sum=0;for(int i=0;i<7;i++)sum+=left[i]=fmax(0,p[i]-theirs[i]);
 if(!(sum>0))return q;
 double u=uniform(rng)*sum;int last=q;for(int i=0;i<7;i++)if(left[i]>0){last=i;if((u-=left[i])<0)break;}
 return last;
}
int main(int argc,char **argv){
 if(getenv("SLIPS"))otherSlips=strtoul(getenv("SLIPS"),0,10)*2654435761u;
 assert(argc==8);
 void *lib=dlopen(argv[1],RTLD_NOW|RTLD_LOCAL);if(!lib){fprintf(stderr,"%s\n",dlerror());return 1;}
 void (*open)(const char*)=(void(*)(const char*))dlsym(lib,"judgeOpen");
 void (*risks)(const uint16_t*,double*)=(void(*)(const uint16_t*,double*))dlsym(lib,"judgeRisks");
 void (*leaves)(int)=(void(*)(int))dlsym(lib,"judgeLeft"),(*madeSoFar)(int)=(void(*)(int))dlsym(lib,"judgeMade");
 void (*places)(const uint16_t*,double*)=(void(*)(const uint16_t*,double*))dlsym(lib,"judgePlaces");open(argv[2]);openPlayer(argv[3]);
 double strength=atof(argv[4]);int first=atoi(argv[5]),last=atoi(argv[6]),length=atoi(argv[7]);
 assert(strength>=-1&&strength<=1&&(KIND!=3||length<=CAP));
 if(getenv("RATIO"))favour=log(atof(getenv("RATIO")));assert(!favour||!strength);
 double budget=getenv("BUDGET")?atof(getenv("BUDGET")):0;Rule *rule=budget?ruleOf(getenv("BUDGET_RULE")):0;assert(!budget||(!favour&&!strength));
#if BUDGETS
 budgetTo(getenv("PLAYER_BUDGET")?atof(getenv("PLAYER_BUDGET")):budget);
#endif
 lapse=getenv("LAPSE")?atof(getenv("LAPSE")):0;
 if(getenv("MISTAKE")){const char *m=getenv("MISTAKE");mistake=!strcmp(m,"near")?Near:!strcmp(m,"lesser")?Lesser:Random;assert(mistake||!strcmp(m,"random"));assert(mistake!=Lesser||KIND==0||KIND==3);}
 int every=getenv("WORTHS")?atoi(getenv("WORTHS")):0,lucky=getenv("LUCK")!=0;
 const char *way=getenv("DEALING")?getenv("DEALING"):"line";int byRace=!strcmp(way,"race"),matched=!strcmp(way,"matched");assert(byRace||matched||!strcmp(way,"line"));
 FILE *trace=getenv("TRACE")?fopen(getenv("TRACE"),"w"):0,*other=matched?fopen(getenv("FOLLOW"),"r"):0;assert(!matched||other);
 static struct {int piece;double p[7];} theirs[20000];int theirCount=0,held=0,pr=-1,pn=0,pq=0;double pp[7];assert(length<=20000);
 for(int race=first;race<=last;race++){
  Pieces dealer={mixed(race)|1u};slips.state=mixed(race^0x51a95e11^otherSlips)|1u;
  theirCount=0;
  while(other){ // the other player's game of this race
   if(!held){if(fscanf(other,"%d,%d,%d,%lf,%lf,%lf,%lf,%lf,%lf,%lf",&pr,&pn,&pq,pp,pp+1,pp+2,pp+3,pp+4,pp+5,pp+6)!=10)break;held=1;}
   if(pr>race)break;
   if(pr==race){assert(pn==theirCount);theirs[theirCount].piece=pq;memcpy(theirs[theirCount++].p,pp,sizeof pp);}held=0;
  }
  Board b={0};double luck=0,spread=0;
#if BUDGETS
  b.budget=1;
#endif
  int n=0,died=0,last4=0,clears[5]={0};
  while(n<length&&!died){
   double x[7]={0},p[7];if(leaves)leaves(length-1-n);if(madeSoFar)madeSoFar(clears[4]);if(strength||favour||budget||(lucky&&!places)||(every&&n%every==0))risks(b.rows,x);
   if(every&&n%every==0){printf("%d,%d",race,n);for(int i=0;i<7;i++)printf(",%.7g",-x[i]);puts("");}
   if(budget){for(int i=0;i<7;i++)x[i]=-x[i];rule(budget,x,p);}else if(favour)byRatio(x,p);else tilted(x,strength,p);
   int piece=byRace?dealRace(race,n,p):matched&&n<theirCount?dealMatched(theirs[n].piece,theirs[n].p,p,&dealer):dealBy(p,&dealer);
   if(lucky&&places){double u[7],mean=0;places(b.rows,u);for(int i=0;i<7;i++)mean+=u[i]/7;luck+=u[piece]-mean;for(int i=0;i<7;i++)spread+=(u[i]-mean)*(u[i]-mean)/7;}
   else if(lucky){double mean=0;for(int i=0;i<7;i++)mean+=p[i]*x[i];luck+=(budget?x[piece]-mean:mean-x[piece])*.001;}
   if(trace)fprintf(trace,"%d,%d,%d,%.9g,%.9g,%.9g,%.9g,%.9g,%.9g,%.9g\n",race,n,piece,p[0],p[1],p[2],p[3],p[4],p[5],p[6]);
   toCome=length-1-n;
   Board a=place(b,piece);died=a.finished;n++;if(!died)clears[a.linesCleared]++;if(!died&&a.linesCleared==4)last4=n;
   b=a;b.linesCleared=b.score=b.tetrises=0;
  }
  if(!every){printf("%d,%d,%d,%d,%d,%d,%d,%d,%d",race,clears[4],40*clears[1]+100*clears[2]+300*clears[3]+1200*clears[4],n,died,clears[1],clears[2],clears[3],last4);if(lucky)printf(",%.4f",luck);if(lucky&&places)printf(",%.5f",spread);puts("");}
 }
}
