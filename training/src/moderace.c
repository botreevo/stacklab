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
     place     shared luck, at even odds: one random place a piece, 1 to 7, the same for everyone in the race, and each player gets the
               piece at that place in the judge's order for its own board, best first, ties by a shared shuffle. RANK=judge.so and
               RANK_MODEL are another judge for the order; the first one still says what luck was worth
   TRACE=file writes that game: race, piece number, piece and the seven odds.
   MOVES=file writes every move, for dropjudge.c: pieces left, piece, rows before and after. The last piece is then always an I.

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

   SURE=1 is a race whose last piece is always an I, and SURE=2 also has at least a tenth I and an even number of T, which ten
   Tetrises in 100 pieces need. Even odds are then those of all such races, given the pieces so far, and luck leans on those. The
   player isn't told.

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
static int dealPlace(int race,int n,const double *x){ // x as risks: least first
 Pieces own={mixed(race^mixed(n+0x3c6ef372u))|1u};int place=(int)(uniform(&own)*7);double tie[7];for(int i=0;i<7;i++)tie[i]=uniform(&own);
 for(int i=0;i<7;i++){int before=0;for(int j=0;j<7;j++)before+=x[j]<x[i]||(x[j]==x[i]&&tie[j]<tie[i]);if(before==place)return i;}
 assert(0);return 0;
}
// Keep the other's piece q with chance min(own, other's) / other's, else deal from where this player's odds are the higher.
static int dealMatched(int q,const double *theirs,const double *p,Pieces *rng){
 if(uniform(rng)*theirs[q]<p[q])return q;
 double left[7],sum=0;for(int i=0;i<7;i++)sum+=left[i]=fmax(0,p[i]-theirs[i]);
 if(!(sum>0))return q;
 double u=uniform(rng)*sum;int last=q;for(int i=0;i<7;i++)if(left[i]>0){last=i;if((u-=left[i])<0)break;}
 return last;
}
// SURE: how many races of `left` more pieces keep the promise, over 7^left, when `need` more I are wanted and T so far is odd or not.
static int sure;static double ways[20001][64][2];
static void countWays(int length){
 int most=sure>1?length/10:0;assert(most<64);
 for(int left=0;left<=length;left++)for(int need=0;need<=most;need++)for(int odd=0;odd<2;odd++){
  int less=need?need-1:0;double *w=&ways[left][need][odd];
  if(!left)*w=!need&&(sure<2||!odd);else if(left==1)*w=ways[0][less][odd]/7;else *w=(ways[left-1][less][odd]+ways[left-1][need][!odd]+5*ways[left-1][need][odd])/7;
 }
}
static void evenOdds(int left,int need,int odd,double *p){ // of the next piece, with `left` still to come counting it
 for(int i=0;i<7;i++)p[i]=1./7;if(!sure)return;double sum=0;
 for(int i=0;i<7;i++)sum+=p[i]=left==1&&i?0:ways[left-1][i||!need?need:need-1][i==6?!odd:odd];
 assert(sum>0);for(int i=0;i<7;i++)p[i]/=sum;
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
 if(getenv("SURE")){sure=atoi(getenv("SURE"));assert(!strength&&!favour&&(!budget||!strcmp(getenv("BUDGET_RULE"),"share")));countWays(length);}
 lapse=getenv("LAPSE")?atof(getenv("LAPSE")):0;
 if(getenv("MISTAKE")){const char *m=getenv("MISTAKE");mistake=!strcmp(m,"near")?Near:!strcmp(m,"lesser")?Lesser:Random;assert(mistake||!strcmp(m,"random"));assert(mistake!=Lesser||KIND==0||KIND==3);}
 int every=getenv("WORTHS")?atoi(getenv("WORTHS")):0,lucky=getenv("LUCK")!=0;
 const char *way=getenv("DEALING")?getenv("DEALING"):"line";int byRace=!strcmp(way,"race"),matched=!strcmp(way,"matched"),byPlace=!strcmp(way,"place");assert(byRace||matched||byPlace||!strcmp(way,"line"));
 void (*rank)(const uint16_t*,double*)=risks;void (*rankLeaves)(int)=0;
 if(getenv("RANK")){void *other=dlopen(getenv("RANK"),RTLD_NOW|RTLD_LOCAL);if(!other){fprintf(stderr,"%s\n",dlerror());return 1;}
  ((void(*)(const char*))dlsym(other,"judgeOpen"))(getenv("RANK_MODEL"));rank=(void(*)(const uint16_t*,double*))dlsym(other,"judgeRisks");rankLeaves=(void(*)(int))dlsym(other,"judgeLeft");}
 assert(!byPlace||(!budget&&!favour&&!strength&&!sure));
 FILE *moves=getenv("MOVES")?fopen(getenv("MOVES"),"w"):0;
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
  int need=sure>1?length/10:0,odd=0,n=0,died=0,last4=0,clears[5]={0};
  while(n<length&&!died){
   double x[7]={0},p[7];if(leaves)leaves(length-1-n);if(madeSoFar)madeSoFar(clears[4]);if(strength||favour||budget||(lucky&&!places)||(every&&n%every==0))risks(b.rows,x);
   if(every&&n%every==0){printf("%d,%d",race,n);for(int i=0;i<7;i++)printf(",%.7g",-x[i]);puts("");}
   if(budget){for(int i=0;i<7;i++)x[i]=-x[i];rule(budget,x,p);}else if(favour)byRatio(x,p);else tilted(x,strength,p);
   double even[7];evenOdds(length-n,need,odd,even);if(sure){double sum=0;for(int i=0;i<7;i++)sum+=p[i]*=even[i];for(int i=0;i<7;i++)p[i]/=sum;}
   double order[7];if(byPlace){if(rankLeaves)rankLeaves(length-1-n);if(rank==risks&&lucky&&!places)memcpy(order,x,sizeof x);else rank(b.rows,order);}
   int piece=byPlace?dealPlace(race,n,order):byRace?dealRace(race,n,p):matched&&n<theirCount?dealMatched(theirs[n].piece,theirs[n].p,p,&dealer):dealBy(p,&dealer);
   if(lucky&&places){double u[7],mean=0;places(b.rows,u);for(int i=0;i<7;i++)mean+=u[i]*even[i];luck+=u[piece]-mean;for(int i=0;i<7;i++)spread+=(u[i]-mean)*(u[i]-mean)*even[i];}
   else if(lucky){double mean=0;for(int i=0;i<7;i++)mean+=p[i]*x[i];luck+=(budget?x[piece]-mean:mean-x[piece])*.001;}
   if(trace)fprintf(trace,"%d,%d,%d,%.9g,%.9g,%.9g,%.9g,%.9g,%.9g,%.9g\n",race,n,piece,p[0],p[1],p[2],p[3],p[4],p[5],p[6]);
   if(!piece&&need)need--;odd^=piece==6;toCome=length-1-n;
   if(moves&&n==length-1)piece=0;
   Board a=place(b,piece);if(moves){fprintf(moves,"%d %d ",length-n,piece);for(int i=0;i<20;i++)fprintf(moves,"%03x",b.rows[i]);fputc(32,moves);for(int i=0;i<20;i++)fprintf(moves,"%03x",a.rows[i]);fputc(10,moves);}
   died=a.finished;n++;if(!died)clears[a.linesCleared]++;if(!died&&a.linesCleared==4)last4=n;
   b=a;b.linesCleared=b.score=b.tetrises=0;
  }
  if(!every){printf("%d,%d,%d,%d,%d,%d,%d,%d,%d",race,clears[4],40*clears[1]+100*clears[2]+300*clears[3]+1200*clears[4],n,died,clears[1],clears[2],clears[3],last4);if(lucky)printf(",%.4f",luck);if(lucky&&places)printf(",%.5f",spread);puts("");}
 }
}
