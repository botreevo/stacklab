/* One network for points and survival, with a price on dying.

   both train SEED SECONDS PRICE [SURVIVOR]     both play MODEL PRICE SEED PIECES DEATHS
   both race FIRST LAST MODEL PRICE LENGTH      race.c's races and output, on the same pieces. RACES=32-63 as there.
                                                Points use the normal scores even with TETRIS_ONLY=1.

   Two outputs, neither with a clock: the points still to come, Q, and the log of the risk, R, as in live.c.
   Both look ahead through the same DISCOUNT. A move earning r and leaving board a is worth
     r + Q(a) - PRICE * R(a),   or r - PRICE if it kills
   and both outputs are fitted to what follows from the moves this rule picks, for all seven next pieces:
     Q(board) = DISCOUNT * mean of r + Q(a),   R(board) = DISCOUNT * mean of R(a),   R(dead) = 1.
   So R is this player's own risk, and not that of a player who turns careful afterwards, as with brake.c.
   In the long run the rule earns the most points per piece less PRICE times deaths per piece.
   SURVIVOR is a network from live.c to begin from: its risk is kept, and Q begins at nothing. With FROM_BOTH=1 in
   the environment it is one from both.c, and both outputs are kept. At a high price a survivor may take
   thousands of updates to find Tetrises, or never do.
   BANK=n and the rest of live.c's bank work with `run` too.
   LOSS=mean fits `run`'s risk to the mean of its targets: see meanRisk in live.c.
   TILT=s in the environment trains `run` for the game of fixed difficulty in mode.c: pieces come at tilt.h's odds,
   ranked by a fixed judge, not by this player's own risk as live.c's TILT does. JUDGE_LIB is judge.so (judge.c, in the
   judge's own shape) and JUDGE its network. Targets average over the same odds.
   With BUDGETS (net.h) `run` trains the player and the modifier of modifier.h together, on the same boards. Each update the
   player learns from the modifier's slow copy's odds and the modifier from the player's slow copy's moves. In the environment:
     BUDGET_RULE=rarer|sum|even  what a budget allows: budget.h. There is no default
     BUDGET_ZERO=.5        the share of training games with no budget. 1 is ordinary training, bit for bit
     MODIFIER=file         a modifier to begin from, or else a new one
     MODIFIER_LEARNS=0     leaves the modifier as it is
     MODIFIER_FIRST=n      the player waits for n updates while the modifier learns
     BUDGET_ONLY=1         the player learns only its weights for the budget, so its play without one can't change
   It leaves modifier-SEED.bin beside model-SEED.bin. */
#include <dlfcn.h>
#define TEST
#include "live.c"
#undef TEST
typedef struct {float points,risk;} Pair; // points in thousands, risk as a log
static double price;
#if DIAL
// One network for every price: see DIAL in net.h. A board is judged at its own setting's price.
#define PRICE_OF(b) ((b)->horizon==1?price:(b)->horizon>DIAL+1?0:dialPrice[(b)->horizon])
static void setPrice(double x){price=x;dialInputs(x,basis[1]);}
#else
#define PRICE_OF(b) price
static void setPrice(double x){price=x;}
#endif
#if SPATIAL || COLUMNS
static float bothAt(const Base *base,const Board *b,const Net *net,const Table *table,float *logRisk){
 Cache c;float q;
#if DELTA==2
 if(net==&s.target)q=cached(b,net,&c);else
#endif
 {q=forward(b,net,table,&c);}
 float l=logit(net,&c);*logRisk=l<0?l:0;return q;
}
#else
static float mostAt(const Net *net,const float *h,float *logRisk){
 float q=0,l=net->win[H];
#pragma omp simd reduction(+:q,l)
 for(int j=0;j<H;j++){float x=act(h[j]);q+=x*net->out[j];l+=x*net->win[j];}
 *logRisk=l<0?l:0;return q;
}
static float bothAt(const Base *base,const Board *b,const Net *net,const Table *table,float *logRisk){
 float h[H];shifted(base,b,net,table,h);return mostAt(net,h,logRisk);
}
#endif
#if SPATIAL
enum {Last=D}; // the bias of the second output
#else
enum {Last=H};
#endif
/* REBORN=1: a death leads to an empty board, and is worth what that is, not nothing. For prices near zero or below,
   where what's lost or escaped by dying matters beside the price. Above V = 1,000 Tetrises it changes nothing much.
   A price below zero makes dying cheaper than the rows it throws away. Over a long run Tetrises less V x deaths
   ranks players as minus (lines burned + (4V + rows left at a death) x deaths). */
#ifndef REBORN
#define REBORN 0
#endif
static float reborn[CAP+1+DIAL+CLOCKED]; // for each setting of the dial, or at 1 without one, in thousands of points. The
// next life's own death is left out. That is small when lives are much longer than the look-ahead, and its price times a
// forecast that is still wrong can be enormous, which made training blow up.
static void refresh(void){
#if REBORN
 for(int h=1;h<CAP+1+DIAL;h++){
  Board b={0};b.horizon=h;Base base;Cache c;ready(&b,&s.target,&slow,&base,&c);float risk;
  reborn[h]=bothAt(&base,&b,&s.target,&slow,&risk);
 }
#endif
}
static Pair pick(const Board *b,int piece,const Net *net,const Table *table,const Base *base,Board *out){
 Board c[MAXC];int n=choices(b,piece,c),best=-1;double top=-INFINITY,cost=PRICE_OF(b);Pair kept={0,0};
 for(int i=0;i<n;i++){
  double r=c[i].score-b->score;Pair p={reborn[b->horizon],0};
  if(!c[i].finished)p.points=bothAt(base,c+i,net,table,&p.risk);
  double v=r+1000.*p.points-cost*exp(p.risk);
  if(v>top){top=v;best=i;kept=p;kept.points+=r*.001f;}
 }
 if(best<0){*out=*b;out->finished=1;kept.points=reborn[b->horizon];return kept;}
 *out=c[best];return kept;
}
#if CLOCKED
// The best landing with n pieces left after it, on the clock: points only, and nothing after a death or the last piece.
static Pair clockPick(Board b,int piece,int n,Board *out){
 if(n){b.horizon=DIAL+1+n;Base base;Cache scratch;ready(&b,&s.target,&slow,&base,&scratch);return pick(&b,piece,&s.target,&slow,&base,out);}
 Board c[MAXC];int m=choices(&b,piece,c),best=0;if(!m){*out=b;out->finished=1;return (Pair){0,0};}
 for(int i=1;i<m;i++)if(c[i].score>c[best].score)best=i;
 *out=c[best];return (Pair){(c[best].score-b.score)*.001f,0};
}
#endif
#ifndef PRUNED
#define PRUNED 0
#endif
#if PRUNED
// PRUNED=1, with SWIFT: a pruner (pruner.h) looks at each board the search looks ahead from, and only its favourite replies are
// valued: to each piece the fewest that hold PRUNE_MASS of its odds. PRUNER_NET is the file. Without PRUNE_MASS all are, as before.
// PRUNE_BELOW=x prunes only where the best landing's log risk is up to x: above it, on the way to death, every reply is valued.
#define landing prunerLanding
#include "pruner.h"
#undef landing
static float pruneMass,pruneBelow=INFINITY;static long replyBoards,replies; // boards looked ahead from, and replies valued
static void pruneOpen(void){const char *x=getenv("PRUNE_MASS");if(x&&(pruneMass=atof(x))>0){int ok=prunerLoad(getenv("PRUNER_NET"));assert(ok);(void)ok;}if((x=getenv("PRUNE_BELOW")))pruneBelow=atof(x);}
static int favourites(const Board *b,int piece,float *z,const Skyline *sky,Board *a){
 int g[MAXC],r[MAXC],c[MAXC],o[MAXC];float y[MAXC];int n=placementsFrom(sky,piece,g,r,c);
 for(int j=0;j<n;j++){if(placedTuck[j])prunerTucks(z);y[j]=z[placedTuck[j]*Half+slotAt[placedSlot[j]]+c[j]];}
 n=prunerKeep(y,n,MAXC,pruneMass,o);for(int j=0;j<n;j++)afterSwift(b,g[o[j]],r[o[j]],c[o[j]],a+j);
 return n;
}
#endif
// A landing's worth judged DEPTH pieces ahead, points less price x risk: the average over the next piece of the best reply.
static double aheadBoth(const Board *b,int depth){
 Base base;Cache scratch;Board reply;double sum=0;ready(b,&s.target,&slow,&base,&scratch);
#if NES==1
 double odds[7];nesOdds(b->last,odds);
#endif
#if PRUNED
 float z[SwiftScores];Skyline sky;replyBoards++;if(pruneMass>0){prunerDrops(b->cols,b->rows,130,z);skylineOf(b,&sky);}
#endif
 for(int q=0;q<7;q++){
  double top;
#if PRUNED
  if(depth==1&&pruneMass>0){
   Board c[MAXC];int n=favourites(b,q,z,&sky,c);top=n?-INFINITY:1000.*reborn[b->horizon]-price;replies+=n;
   for(int i=0;i<n;i++){
    Pair p={reborn[b->horizon],0};if(!c[i].finished)p.points=bothAt(&base,c+i,&s.target,&slow,&p.risk);
    double w=c[i].score-b->score+1000.*p.points-price*exp(p.risk);if(w>top)top=w;
   }
  }else
#endif
  if(depth==1){Pair x=pick(b,q,&s.target,&slow,&base,&reply);top=1000.*x.points-price*exp(x.risk);}
  else{
   Board c[MAXC];double v[MAXC];int n;top=-INFINITY;
#if PRUNED
   if(pruneMass>0){n=favourites(b,q,z,&sky,c);replies+=n;}else
#endif
   n=choices(b,q,c);
   for(int i=0;i<n;i++){Pair p={0,0};if(!c[i].finished)p.points=bothAt(&base,c+i,&s.target,&slow,&p.risk);v[i]=c[i].finished?-INFINITY:c[i].score-b->score+1000.*p.points-price*exp(p.risk);}
   for(int m=0;m<searchNext;m++){
    int k=0;for(int i=1;i<n;i++)if(v[i]>v[k])k=i;
    if(!n||v[k]==-INFINITY)break;
    double w=c[k].score-b->score+aheadBoth(c+k,depth-1);if(w>top)top=w;v[k]=-INFINITY;
   }
   if(top==-INFINITY)top=1000.*reborn[b->horizon]-price;
  }
#if NES==1
  sum+=odds[q]*top;
#else
  sum+=top;
#endif
 }
 return DISCOUNT*sum/7;
}
static void deeper(void){
 char *x;if((x=getenv("SEARCH_DEPTH")))searchDepth=atoi(x);if((x=getenv("SEARCH_NEXT")))searchNext=atoi(x);if((x=getenv("SEARCH_DEEP_ABOVE")))deepAbove=atof(x);assert(searchDepth>0&&searchNext>0);
#if PRUNED
 pruneOpen();
#endif
}
// SEARCH_DEPTH=d looks d pieces ahead, with SEARCH_NEXT (3) replies kept at each piece after the first, and with
// SEARCH_DEEP_ABOVE=x only above that log risk, one ahead below it: all as in live.c. In play and doomboth.c, not races.
// As in live.c, SEARCH=k judges the k best landings again one piece ahead, by the average over the next piece
// of the best reply. SEARCH_ABOVE=x does so only when the best landing's log risk is above x.
static void pickAhead(const Board *b,int piece,const Base *base,int keep,Board *out){
 Board c[MAXC],best=*b;int n=choices(b,piece,c),found=0;double v[MAXC],top=-INFINITY;float risk=0;Pair p={0,0};
 for(int i=0;i<n;i++){
  double r=c[i].score-b->score;p=(Pair){0,0};
  if(!c[i].finished)p.points=bothAt(base,c+i,&s.target,&slow,&p.risk);
  v[i]=c[i].finished?-INFINITY:r+1000.*p.points-price*exp(p.risk);
  if(v[i]>top){top=v[i];best=c[i];risk=p.risk;found=1;}
 }
 *out=best;
 if(!found){out->finished=1;return;}
 if(keep<2||risk<=searchAbove)return;
 searched++;top=-INFINITY;int depth=risk>deepAbove?searchDepth:1;searchedDeep+=depth>1;
#if PRUNED
 float usual=pruneMass;if(risk>pruneBelow)pruneMass=0;
#endif
 while(keep--){
  int k=0;for(int i=1;i<n;i++)if(v[i]>v[k])k=i;
  if(v[k]==-INFINITY)break;
  c[k].horizon=1;double sum=c[k].score-b->score+aheadBoth(c+k,depth);
  if(sum>top){top=sum;*out=c[k];}
  v[k]=-INFINITY;
 }
#if PRUNED
 pruneMass=usual;
#endif
}
/* SOUGHT=k in the environment of selfprice trains for the player that searches: the k best landings are judged again as in
   pickAhead, above SOUGHT_ABOVE and by the same SEARCH_DEPTH, SEARCH_NEXT and SEARCH_DEEP_ABOVE. Its choice is the move training
   makes, and what the search saw behind it, points and risk apart, is what the board learns. Below that risk nothing changes. */
static int sought;static double soughtAbove=-10;
// What aheadBoth averages, but the points and the chance of death (not its log) apart, for the replies it picks.
static Pair behind(const Board *b,int depth){
 Base base;Cache scratch;Board reply;double points=0,risk=0;ready(b,&s.target,&slow,&base,&scratch);
 for(int q=0;q<7;q++){
  Pair best={reborn[b->horizon],1};
  if(depth==1){best=pick(b,q,&s.target,&slow,&base,&reply);best.risk=reply.finished?1:exp(best.risk);}
  else{
   Board c[MAXC];double v[MAXC],top=-INFINITY;int n=choices(b,q,c);
   for(int i=0;i<n;i++){Pair p={0,0};if(!c[i].finished)p.points=bothAt(&base,c+i,&s.target,&slow,&p.risk);v[i]=c[i].finished?-INFINITY:c[i].score-b->score+1000.*p.points-price*exp(p.risk);}
   for(int m=0;m<searchNext;m++){
    int k=0;for(int i=1;i<n;i++)if(v[i]>v[k])k=i;
    if(!n||v[k]==-INFINITY)break;
    Pair x=behind(c+k,depth-1);x.points+=(c[k].score-b->score)*.001f;double w=1000.*x.points-price*x.risk;if(w>top){top=w;best=x;}v[k]=-INFINITY;
   }
  }
  points+=best.points;risk+=best.risk;
 }
 return (Pair){DISCOUNT*points/7,DISCOUNT*risk/7};
}
// As pick, for training: the landing the search takes and what it saw behind it.
static Pair seek(const Board *b,int piece,const Base *base,Board *out){
 if(!sought)return pick(b,piece,&s.target,&slow,base,out);
 Board c[MAXC];int n=choices(b,piece,c),best=-1;double v[MAXC],top=-INFINITY;Pair kept={0,0};
 for(int i=0;i<n;i++){
  Pair p={0,0};v[i]=-INFINITY;if(c[i].finished)continue;
  p.points=bothAt(base,c+i,&s.target,&slow,&p.risk);p.points+=(c[i].score-b->score)*.001f;v[i]=1000.*p.points-price*exp(p.risk);
  if(v[i]>top){top=v[i];best=i;kept=p;}
 }
 if(best<0)return pick(b,piece,&s.target,&slow,base,out); // every landing kills
 *out=c[best];if(kept.risk<=soughtAbove)return kept;
 int depth=kept.risk>deepAbove?searchDepth:1;top=-INFINITY;
 for(int m=0;m<sought;m++){
  int k=0;for(int i=1;i<n;i++)if(v[i]>v[k])k=i;
  if(v[k]==-INFINITY)break;
  c[k].horizon=1;Pair x=behind(c+k,depth);x.points+=(c[k].score-b->score)*.001f;double w=1000.*x.points-price*x.risk;
  if(w>top){top=w;*out=c[k];kept=(Pair){x.points,log(x.risk)};}
  v[k]=-INFINITY;
 }
 return kept;
}
static double pointsError,riskError,reward;
#if LUCKY // pieces come by the budget rule of luck, and the targets average over its odds
#if THREADS>1 || BUDGETS || CLOCKED || DIAL || NES || REBORN
#error "LUCKY is for one thread and one price"
#endif
#include "luckytrain.h"
#endif
#if CLOCKED
static Net *held;static Table heldTable; // HOLD=1: a clock board's target is what this network, the one begun from, makes of it
#endif
static void (*dealerRisks)(const uint16_t*,double*); // set when a judge deals
static void openDealer(unsigned seed){
 if(!getenv("TILT"))return;
 strength=atof(getenv("TILT"));assert(strength>=0&&strength<=1&&getenv("JUDGE_LIB")&&getenv("JUDGE"));
 void *lib=dlopen(getenv("JUDGE_LIB"),RTLD_NOW|RTLD_LOCAL);if(!lib){fprintf(stderr,"%s\n",dlerror());exit(1);}
 void (*begin)(const char*)=(void(*)(const char*))dlsym(lib,"judgeOpen");dealerRisks=(void(*)(const uint16_t*,double*))dlsym(lib,"judgeRisks");
 assert(begin&&dealerRisks);begin(getenv("JUDGE"));adversary=1;spite.state=seed^0x3c6ef372u; // adversary: keep spite in the state
}
#if BUDGETS
static Rule *rule;static int modLearns=1,budgetOnly;static long modFirst,updatesDone;static double modErrors[2],earned[3];static long dealtTo[3];
static struct {Board b;double y[14];int skip;} lesson[N];static Pieces modShuffle;
static void openBudget(unsigned seed){
 rule=ruleOf(getenv("BUDGET_RULE"));budgetZero=getenv("BUDGET_ZERO")?atof(getenv("BUDGET_ZERO")):.5;assert(!dealerRisks&&!bankStreams&&!REBORN);
 if(getenv("MODIFIER_LEARNS"))modLearns=atoi(getenv("MODIFIER_LEARNS"));
 if(getenv("BUDGET_ONLY"))budgetOnly=atoi(getenv("BUDGET_ONLY"));
 if(getenv("MODIFIER_FIRST"))modFirst=atol(getenv("MODIFIER_FIRST"));
 modInit(seed,START);if(getenv("MODIFIER"))modRead(getenv("MODIFIER"));
 budgetLuck.state=seed^0x1b873593u;modShuffle.state=seed^0x52dce729u;adversary=1;spite.state=seed^0x3c6ef372u;
 for(int j=0;j<Streams;j++)live[j].budget=budgetDraw();
}
// The odds the modifier deals by on board b.
static void modOdds(const Board *b,double *odds){
 double worth[7];ModCache c;if(!b->budget){budgetOdds(rule,0,0,odds);return;}
 modWorth(&mod.target,b,leaning[b->budget],PRICE_OF(b),worth,&c);budgetOdds(rule,budgetOf[b->budget],worth,odds);
}
static int dealAt(const double *odds){double u=7*uniform(&spite);for(int i=0;i<6;i++)if((u-=odds[i])<0)return i;return 6;} // odds as in collectBoth
// What comes of each piece on board b, given where the player's slow copy puts it.
static void teach(int i,const Board *b,const Board *next){
 lesson[i].b=*b;
 for(int p=0;p<7;p++){
  double q=(next[p].score-b->score)*.001,l=0;
  if(!next[p].finished){
   Board a=next[p];double odds[7],points=0,risk=0,worth[7];ModCache c;modWorth(&mod.target,&a,leaning[a.budget],PRICE_OF(b),worth,&c);
   budgetOdds(rule,budgetOf[a.budget],worth,odds);
   for(int k=0;k<7;k++){points+=odds[k]*c.y[k];risk+=odds[k]*exp(fminf(c.y[7+k],0));}
   q+=DISCOUNT*points;l=log(DISCOUNT*risk);
  }
  lesson[i].y[p]=q;lesson[i].y[7+p]=l;
 }
}
static void learnModifier(void){
 static int order[N];int n=0;for(int i=0;i<N;i++)if(!lesson[i].skip)order[n++]=i;
 for(int epoch=0;epoch<3;epoch++){
  for(int i=0;i<n;i++){int k=i+(int)(uniform(&modShuffle)*(n-i)),t=order[i];order[i]=order[k];order[k]=t;}
  for(int i=0;i<n;i+=100){
   static Modifier g;memset(&g,0,sizeof g);
   for(int j=i;j<i+100&&j<n;j++){
    Board *b=&lesson[order[j]].b;double *y=lesson[order[j]].y;ModCache c;float d[14];modForward(&mod.net,b,leaning[b->budget],&c);
    for(int k=0;k<14;k++){double e=c.y[k]-y[k];if(!epoch)modErrors[k>6]+=e*e/7;d[k]=(k<7?e:riskSlope(e))/7;}
    modBack(&mod.net,&c,d,&g);
   }
   modUpdate(&g);
  }
 }
 modFollow();
}
#endif
#if THREADS>1 && (BUDGETS||CLOCKED||NES==1)
#error "THREADS in both.c is without BUDGETS, CLOCKED and NES. Build it with EXPECT=1, which zen.c asks for"
#endif
// PLAYED_AT=p in the environment (selfprice.c, points a life): training games are played at that price on dying, while the
// values learned are still those of the player at `price`. It parts what a player learns from the boards it meets.
static double playedAt;
// LEFT=x in the environment: in the share x of the training games not from the bank, the moves are those of a player that keeps its well on the left: the network
// asked about the board and the piece turned round, its landing turned back. What a board is worth is still learnt from its own seven best landings as it stands,
// and from what follows here, so nothing is copied from a board to its mirror image: the two aren't worth the same, as some landings exist one way round only.
static double lefts;
static Board turnedBack(const Board *b){Board o={0};for(int i=0;i<20;i++)for(int j=0;j<10;j++)if(b->rows[i]>>(9-j)&1)flip(&o,i,9-j);o.horizon=b->horizon;return o;}
static int leftLed(int j){return lefts>0&&j>=bankStreams&&(int)((j-bankStreams+1)*lefts)>(int)((j-bankStreams)*lefts);}
static int turnedFor(const Board *b,int piece,const Board *o,Board *out){ // the landing of b that's o turned round, if it can be reached
 Board t=turnedBack(o),c[MAXC];int n=choices(b,piece,c);for(int i=0;i<n;i++)if(!c[i].finished&&!memcmp(c[i].rows,t.rows,sizeof t.rows)){*out=c[i];return 1;}
 return 0;}
static const int otherWay[7]={0,1,3,2,5,4,6};
static Board leadLeft(const Board *b,int piece,Board own){
 Board m=turnedBack(b),o,a;Base base;Cache c;ready(&m,&s.target,&slow,&base,&c);pick(&m,otherWay[piece],&s.target,&slow,&base,&o);
 return !o.finished&&turnedFor(b,piece,&o,&a)?a:own;}
#if TANDEM
#include "tandem.h"
#endif
#if RARE
#include "rare.h"
#endif
static void collectBoth(void){
 refresh();
 for(int i=0;i<N;i++){
#if THREADS>1
  // A round moves every board once, and no board's landings depend on another's in the same round.
  static struct {Board next[7];Pair x[7];} round[Streams];
  if(i%Streams==0){
   int size=N-i<Streams?N-i:Streams,from=cursor;
   EACH(k,size,"omp for schedule(dynamic,1)"){
    int j=(from+k)%Streams;Board b=live[j];if(!DIAL)b.horizon=1;b.finished=0;Base base;Cache scratch;ready(&b,&s.target,&slow,&base,&scratch);
    for(int p=0;p<7;p++)round[j].x[p]=seek(&b,p,&base,round[j].next+p);
#if OUTCOMES
    fateFrom(&b,round[j].next,fated[i+k]);
#endif
   }DONE
  }
#endif
  int j=cursor;cursor=(cursor+1)%Streams;Board b=live[j];if(!DIAL)b.horizon=1;b.finished=0;
#if TANDEM
  assert(j==(tandemStep+i)%Streams);b.horizon=1+partnersTurn(tandemStep+i);
#endif
#if THREADS==1
  Base base;Cache scratch;ready(&b,&s.target,&slow,&base,&scratch);
#endif
#if CLOCKED
  if(b.horizon>DIAL+1){
   Board to[7];double sum=0;for(int p=0;p<7;p++){sum+=clockPick(b,p,b.horizon-DIAL-2,to+p).points;reward+=(to[p].score-b.score)/7.;}
#if BUDGETS
   lesson[i].skip=1;
#endif
   if(held){Cache c;sum=7*forward(&b,held,&heldTable,&c);}
   buf[i].b=b;buf[i].weight=1;buf[i].y=sum/7;buf[i].alive=0;heightSum+=maxHeight(&b);
   int piece=nextPiece(&stream[j]);live[j]=follow(b,to[piece],piece,j,0);continue;
  }
#endif
  Board next[7];double q=0,r=0,bad[7],odds[7]; // odds: 7 times each piece's chance
  for(int p=0;p<7;p++)odds[p]=1;
#if NES==1
  nesOdds(b.last,odds);
#endif
  if(dealerRisks){dealerRisks(b.rows,bad);tilted(bad,strength,odds);for(int p=0;p<7;p++)odds[p]*=7;}
#if BUDGETS
  if(b.budget){modOdds(&b,odds);for(int p=0;p<7;p++)odds[p]*=7;}
#endif
#if LUCKY
  if(i%Streams==0)ask(live,0,j,N-i<Streams?N-i:Streams,Streams);
  luckLeft=luckOdds(&b,asked[j],odds);int dealt=luckDeal(odds);for(int p=0;p<7;p++)odds[p]*=7;
#endif
  for(int p=0;p<7;p++){
#if THREADS>1
   Pair x=round[j].x[p];next[p]=round[j].next[p];
#else
#if TANDEM
   Pair x=b.horizon==2?partnerPicks(&b,p,next+p):partnerNext(&b,p,next+p);
#else
   Pair x=seek(&b,p,&base,next+p);
#endif
#endif
   q+=odds[p]*x.points;r+=odds[p]*exp(x.risk);reward+=odds[p]*(next[p].score-b.score)/7.;}
#if OUTCOMES
  buf[i].at=i;
#if THREADS==1
  fateFrom(&b,next,fated[i]);
#endif
#endif
  buf[i].b=b;buf[i].weight=1;buf[i].y=DISCOUNT*q/7;buf[i].alive=log(DISCOUNT*r/7);assert(isfinite(buf[i].y)&&isfinite(buf[i].alive));heightSum+=maxHeight(&b);
#if NES==1
  int piece=nesDeal(b.last,&stream[j]);
#else
  int piece=nextPiece(&stream[j]);
#endif
#if LUCKY
  piece=dealt;for(int p=0;p<7;p++)next[p].saved=luckLeft;long before=spoiled;
#endif
  if(dealerRisks)piece=dealTilted(bad,strength,&spite);
#if BUDGETS
  if(b.budget)piece=dealAt(odds);
  {int k=!b.budget?0:budgetOf[b.budget]>0?1:2;dealtTo[k]++;for(int p=0;p<7;p++)earned[k]+=odds[p]*(next[p].score-b.score)/7.;}
  if(modLearns){lesson[i].skip=0;teach(i,&b,next);}
#endif
  if(playedAt>0){double was=price;Base from;Cache again;price=playedAt;ready(&b,&s.target,&slow,&from,&again);seek(&b,piece,&from,next+piece);price=was;}
  if(leftLed(j))next[piece]=leadLeft(&b,piece,next[piece]);
#if RARE
  next[piece]=rareMove(&b,piece,j,next[piece]);
#endif
  live[j]=follow(b,next[piece],piece,j,buf[i].alive);
#if LUCKY
  if(j>=bankStreams)watch(j,&b,next[piece].score>b.score,next[piece].finished,spoiled>before);
#endif
 }
}
#include "pairlesson.h"
static void learnBoth(void){
#if BUDGETS
 if(modLearns)learnModifier();
 if(++updatesDone<=modFirst)return;
#endif
 for(int epoch=0;epoch<3;epoch++){
  for(int i=0;i<N;i++){int k=i+(int)(uniform(&shuffle)*(N-i));Example t=buf[i];buf[i]=buf[k];buf[k]=t;}
  for(int i=0;i<N;i+=100){
#if THREADS>1
   static Table dts[THREADS];static Net gs[THREADS];double off[THREADS][6]={{0}};
#if OUTCOMES
   static FateHead gf[THREADS];memset(gf,0,sizeof gf);
#endif
   EACH(part,THREADS,"omp for schedule(static,1)"){
    memset(dts+part,0,sizeof(Table));memset(gs+part,0,sizeof(Net));
    for(int j=i+part*100/THREADS;j<i+(part+1)*100/THREADS;j++){
     Example *e=buf+j;Cache c;float a=forward(&e->b,&s.net,&online,&c)-e->y,d=logit(&s.net,&c)-e->alive;
     off[part][0]+=a*a;off[part][1]+=d*d;
#if OUTCOMES
     off[part][3]+=fateTeach(&c,fated[e->at],gf+part);for(int j=0;j<D;j++){double o=a*s.net.out[j]+riskSlope(d)*s.net.win[j];off[part][4]+=pull[j]*pull[j];off[part][5]+=o*o;}
#endif
     backBoth(&c,e->weight*a,e->weight*riskSlope(d),gs+part,dts+part,&e->b);
    }
#if OUTCOMES
    memset(pull,0,sizeof pull);
#endif
    if(callPairs)for(int k=part;k<callEach;k+=THREADS){double e=teachPair(nextPair(i*64+k),gs+part,dts+part);if(!epoch)off[part][2]+=e*e;}
   }
   POOL(gs,dts);DONE
   if(!epoch)for(int k=0;k<THREADS;k++){pointsError+=off[k][0];riskError+=off[k][1];callError+=off[k][2];}
   if(!epoch&&callPairs)callErrors+=callEach;
#if OUTCOMES
   for(int k=1;k<THREADS;k++)for(int i=0;i<(int)(sizeof *gf/sizeof(float));i++)((float*)gf)[i]+=((float*)(gf+k))[i];
   if(!epoch)for(int k=0;k<THREADS;k++){fateLoss+=off[k][3];fatePull+=off[k][4];fateOwn+=off[k][5];fateSeen+=100/THREADS;}
   fateStep(gf);
#endif
   kernelGradient(gs,dts);update(gs);continue;
#endif
   Table dt={0};Net g={0};
#if OUTCOMES
   FateHead go={0};
#endif
   for(int j=i;j<i+100;j++){
    Example *e=buf+j;Cache c;float a=forward(&e->b,&s.net,&online,&c)-e->y,d=e->b.horizon>DIAL+1&&DIAL?0:logit(&s.net,&c)-e->alive;
    if(!epoch){pointsError+=a*a;riskError+=d*d;}
#if OUTCOMES
    double l=fateTeach(&c,fated[e->at],&go);if(!epoch){fateLoss+=l;fateSeen++;for(int j=0;j<D;j++){double o=a*s.net.out[j]+riskSlope(d)*s.net.win[j];fatePull+=pull[j]*pull[j];fateOwn+=o*o;}}
#endif
    backBoth(&c,e->weight*a,e->weight*riskSlope(d),&g,&dt,&e->b);
   }
   if(callPairs)for(int k=0;k<callEach;k++){double e=teachPair(nextPair(i*64+k),&g,&dt);if(!epoch)callError+=e*e,callErrors++;}
   kernelGradient(&g,&dt);
#if BUDGETS
   if(budgetOnly){Net all=g;memset(&g,0,sizeof g);memcpy(g.dense[F-Lean],all.dense[F-Lean],Lean*sizeof g.dense[0]);}
#endif
#if OUTCOMES
   memset(pull,0,sizeof pull);fateStep(&go);
#endif
   update(&g);
  }
 }
 ema();
#if OUTCOMES
 fateFollow();
#endif
}
#ifndef TESTING
static void adopt(const char *from){
 readNet(from,&s.net);
 if(getenv("FROM_BOTH")){s.target=s.net;build(&s.net,&online);build(&s.target,&slow);return;}
#if SPATIAL
 float bias=s.net.out[D]+START;
#else
 float bias=START;
#endif
 for(int j=0;j<Last;j++)s.net.win[j]=s.net.out[j];
 memset(s.net.out,0,sizeof s.net.out);s.net.win[Last]=bias;
 s.target=s.net;build(&s.net,&online);build(&s.target,&slow);
}
// By update count and resumable, as runner in live.c: rate falls over the last FALL updates.
static void runBoth(unsigned seed,long updates,long fall,long keep,const char *from){
 init(seed);chance.state=seed^0x91e10da5u;openDealer(seed);openBank(seed);meanRisk=getenv("LOSS")&&!strcmp(getenv("LOSS"),"mean");char resume[80],name[80];Progress p={0};
#if BUDGETS
 openBudget(seed);
#endif
 sprintf(resume,"resume-%u.bin",seed);sprintf(name,"log-%u.csv",seed);
 FILE *f=fopen(resume,"rb"),*log;
 if(f){fclose(f);p=readState(resume);log=fopen(name,"r+");assert(log&&!ftruncate(fileno(log),p.logged)&&!fseek(log,0,SEEK_END));}
 else{
  adopt(from);log=fopen(name,"w");assert(log);
  fprintf(log,"update,seconds,deaths_per_1000,height,points_per_piece,points_error,risk_error,log_risk_empty");
#if BUDGETS
  fprintf(log,",modifier_points_error,modifier_risk_error,points_zero,points_kind,points_unkind");
#endif
  fputc('\n',log);
 }
#if BUDGETS
 updatesDone=p.update;
#endif
 if(bankStreams&&!bank.filled[0])fillBank();
 double start=now()-p.seconds,saved=now();
 while(p.update<updates){
  long r=++p.update,left=updates-r;learningRate=baseRate*(left>=fall?1:.03+.97*left/fall);
  collectBoth();learnBoth();
  if(r%100)continue;
  Board b={0};b.horizon=1;Cache c;forward(&b,&s.target,&slow,&c);
  fprintf(log,"%ld,%.1f,%.3f,%.2f,%.2f,%.3f,%.3f,%.3f\n",r,now()-start,deaths/100.,heightSum/1e5,reward/1e5,sqrt(pointsError/1e5),sqrt(riskError/1e5),logit(&s.target,&c));
#if BUDGETS
  fseek(log,-1,SEEK_CUR);fprintf(log,",%.3f,%.3f",sqrt(modErrors[0]/1e5),sqrt(modErrors[1]/1e5));for(int k=0;k<3;k++)fprintf(log,",%.2f",dealtTo[k]?earned[k]/dealtTo[k]:0);fputc('\n',log);
  memset(modErrors,0,sizeof modErrors);memset(earned,0,sizeof earned);memset(dealtTo,0,sizeof dealtTo);
#endif
  fflush(log);
  deaths=0;heightSum=reward=pointsError=riskError=0;p.logged=ftell(log);p.seconds=now()-start;
  if(keep&&r%keep==0){sprintf(name,"model-%u-%ld.bin",seed,r);save(name);}
#if BUDGETS
  if(keep&&r%keep==0){sprintf(name,"modifier-%u-%ld.bin",seed,r);modWrite(name);}
#endif
  if(now()-saved>SAVE_EVERY){keepState(resume,p);saved=now();}
 }
#if BUDGETS
 sprintf(name,"modifier-%u.bin",seed);modWrite(name);
#endif
 fclose(log);sprintf(name,"model-%u.bin",seed);save(name);
}
static void trainBoth(unsigned seed,double seconds,const char *from){
 init(seed);chance.state=seed^0x91e10da5u;char name[80];
 if(from){
  adopt(from);
 }
 sprintf(name,"log-%u.csv",seed);FILE *log=fopen(name,"w");assert(log);
 fprintf(log,"update,seconds,deaths_per_1000,height,points_per_piece,points_error,risk_error,log_risk_empty\n");
 double start=now();int tenth=1;
 for(int r=1;;r++){
  double left=1-(now()-start)/seconds;if(left<=0)break;
  if(1-left>=tenth/10.){sprintf(name,"model-%u-%.0f.bin",seed,seconds*tenth/10);save(name);tenth++;}
  learningRate=baseRate*(left>.25?1:.03+.97*left/.25);
  collectBoth();learnBoth();
  if(r%100==0){
   Board b={0};b.horizon=1;Cache c;forward(&b,&s.target,&slow,&c);
   fprintf(log,"%d,%.1f,%.3f,%.2f,%.2f,%.3f,%.3f,%.3f\n",r,now()-start,deaths/100.,heightSum/1e5,reward/1e5,sqrt(pointsError/1e5),sqrt(riskError/1e5),logit(&s.target,&c));fflush(log);
   deaths=0;heightSum=reward=pointsError=riskError=0;
  }
 }
 fclose(log);sprintf(name,"model-%u.bin",seed);save(name);
}
static void playBoth(char **argv){
 initTables();initBasis();readNet(argv[2],&s.target);
 int search=getenv("SEARCH")?atoi(getenv("SEARCH")):0;if(getenv("SEARCH_ABOVE"))searchAbove=atof(getenv("SEARCH_ABOVE"));deeper();
 build(&s.target,&slow);int seed=atoi(argv[4]);long most=atol(argv[5]),limit=atol(argv[6]);
 // TETRISES=file writes every Tetris: life, pieces so far, and the rows before and after it, for tools/tetris_columns.py.
 FILE *tetrises=getenv("TETRISES")?fopen(getenv("TETRISES"),"w"):0;
 // BOARDS=file writes every move: life, piece (0-6 for IOJLSZT), and the rows it was dealt on, for showing games.
 FILE *moves=getenv("BOARDS")?fopen(getenv("BOARDS"),"w"):0;
 refresh();ENDLESS(rng,seed);Board b={0};long pieces=0,died=0,points=0,clears[5]={0};clock_t start=clock();
 while(pieces<most&&died<limit){
  Base base;Cache c;Board a;b.horizon=1;ready(&b,&s.target,&slow,&base,&c);
  int piece=endlessPiece(&rng);pieces++;
  if(moves){fprintf(moves,"%ld,%d,",died,piece);for(int i=0;i<20;i++)fprintf(moves,"%03x",b.rows[i]);fputc('\n',moves);}
  if(search)pickAhead(&b,piece,&base,search,&a);else pick(&b,piece,&s.target,&slow,&base,&a);
  if(a.finished){died++;b=(Board){0};continue;}
  clears[a.linesCleared]++;points+=LINE_SCORES[a.linesCleared];
  if(tetrises&&a.linesCleared==4){
   fprintf(tetrises,"%ld,%ld,%d,",died,pieces,piece);for(int i=0;i<20;i++)fprintf(tetrises,"%03x",b.rows[i]);
   fputc(',',tetrises);for(int i=0;i<20;i++)fprintf(tetrises,"%03x",a.rows[i]);fputc('\n',tetrises);
  }
  b=a;b.linesCleared=b.score=b.tetrises=0;
 }
 if(tetrises)fclose(tetrises);
 if(moves)fclose(moves);
 printf("both,%d,%d,%ld,%ld,%ld,%ld,%ld,%ld,%ld,%.2f\n",CEILING,seed,pieces,died,points,clears[1],clears[2],clears[3],clears[4],(double)(clock()-start)/CLOCKS_PER_SEC);
}
// Two ways to race a dial, whose own game has no end:
// MOVE=k with RATES=table.csv (tools/dialrates.py) makes a life worth k times the Tetrises still to come, before every
// piece: with n pieces left and the Tetris rate r the dial plays at that worth, n r / 10. FIXED=1 does it once, at the start.
// HAND=n:PLAN:MODEL gives the last n pieces to a race network, shown min(pieces left, PLAN) on its clock (CLOCK=340's
// scale). HAND_TETRIS=1 is for one paid for Tetrises only. HAND_TURNED=1 turns the board round first, for a network whose well is on the other side.
// With CLOCKED the last CLOCKFROM pieces (all it was trained on, if not given) go by the network's own clock instead.
#endif
#if !defined(TESTING)||defined(WITH_RATES)
static double rateAt[200][2];static int rateCount;
static void readRates(const char *path){
 FILE *f=fopen(path,"r");assert(f);char line[300];assert(fgets(line,sizeof line,f)&&!strncmp(line,"value_of_life,seed,pieces,deaths,tetrises,rate_pct",50));
 while(fgets(line,sizeof line,f)){double *r=rateAt[rateCount++];assert(rateCount<200&&sscanf(line,"%lf,%*d,%*d,%*d,%*d,%lf",r,r+1)==2);}
 fclose(f);assert(rateCount>1);
}
static double rateOf(double v){ // percent, straight lines in log worth, the nearest end outside the table
 if(v<=rateAt[0][0])return rateAt[0][1];
 for(int i=1;i<rateCount;i++)if(v<=rateAt[i][0]){double f=log(v/rateAt[i-1][0])/log(rateAt[i][0]/rateAt[i-1][0]);return rateAt[i-1][1]*(1-f)+rateAt[i][1]*f;}
 return rateAt[rateCount-1][1];
}
static double toCome(double pieces,double scale){ // the worth v = scale x pieces x rate(v) / 10, kept inside the table
 double lo=log(rateAt[0][0]),hi=log(rateAt[rateCount-1][0]);
 for(int i=0;i<40;i++){double m=(lo+hi)/2;if(exp(m)<scale*pieces*rateOf(exp(m))/1000)lo=m;else hi=m;}
 return exp((lo+hi)/2);
}
#endif
#ifndef TESTING
#if SPATIAL && !COLUMNS
static Net racer;static Table racerTable;static int raceWorth[5]={0,40,100,300,1200};
static void raceNext(const Board *b,int piece,int left,Board *out){ // left counts the piece in hand
 const int *worth=raceWorth;
 Board c[MAXC];int n=choices(b,piece,c),best=-1;float top=-INFINITY;Cache scratch;
 if(left>1)clockAt(left-1,340,basis[1]);
 for(int i=0;i<n;i++){c[i].horizon=1;float v=worth[c[i].linesCleared];if(!c[i].finished&&left>1)v+=1000*forward(c+i,&racer,&racerTable,&scratch);if(v>top){top=v;best=i;}}
 if(best<0){*out=*b;out->finished=1;}else *out=c[best];
}
#endif
static void raceBoth(char **argv){
 initTables();initBasis();FILE *f=fopen(argv[4],"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);
 int search=getenv("SEARCH")?atoi(getenv("SEARCH")):0,length=atoi(argv[6]),from=0,to=255;if(getenv("SEARCH_ABOVE"))searchAbove=atof(getenv("SEARCH_ABOVE"));
 if(getenv("RACES"))assert(sscanf(getenv("RACES"),"%d-%d",&from,&to)==2&&from>=0&&to<256);
 double scale=getenv("MOVE")?atof(getenv("MOVE")):0,given=price;int fixed=getenv("FIXED")&&atoi(getenv("FIXED")),hand=0,plan=0,turn=getenv("HAND_TURNED")&&atoi(getenv("HAND_TURNED"));
 if(scale)readRates(getenv("RATES"));
#if CLOCKED
 int clocked=getenv("CLOCKFROM")?atoi(getenv("CLOCKFROM")):CLOCKED;assert(clocked<=CLOCKED);
#endif
#if SPATIAL && !COLUMNS
 if(getenv("HAND")){
  if(getenv("HAND_TETRIS")&&atoi(getenv("HAND_TETRIS")))raceWorth[1]=raceWorth[2]=raceWorth[3]=0;
  char path[500];assert(sscanf(getenv("HAND"),"%d:%d:%499s",&hand,&plan,path)==3);
  f=fopen(path,"rb");assert(f&&fread(&racer,sizeof racer,1,f)==1&&fgetc(f)==EOF);fclose(f);build(&racer,&racerTable);build(&s.target,&slow);
 }
#endif
 build(&s.target,&slow);long moves=0,wells[2][10]={{0}};clock_t start=clock();static const int worth[5]={0,40,100,300,1200};
 // TIMES=file records every move, as race.c does, for src/luck.c.
 FILE *times=getenv("TIMES")?fopen(getenv("TIMES"),"w"):0;if(times)fprintf(times,"block,race,left,piece,height,us,points,rows\n");
 printf("block,race,points,topped,tetrises,lines,pieces\n");
 for(int j=atoi(argv[2]);j<=atoi(argv[3]);j++)for(int i=from;i<=to;i++){
  Pieces r={47319980+j*256+i};Board b={0};int left=length,points=0,tetrises=0,lines=0,topped=0,handed=0;
  if(scale||hand)setPrice(scale?1200*toCome(length,scale):given);
  if(REBORN)refresh();
  while(left>0&&!topped){
   Board a;b.horizon=1;int piece=nextPiece(&r),was=left;moves++;struct timespec t0,t1;if(times)clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t0);
#if SPATIAL && !COLUMNS
#if CLOCKED
   if(left<=clocked){left--;clockPick(b,piece,left,&a);}else
#endif
   if(left<=hand){
    static const int other[7]={0,1,3,2,5,4,6};
    if(!handed){handed=1;if(turn)b=flipped(b);}
    raceNext(&b,turn?other[piece]:piece,left<plan?left:plan,&a);left--;
   }else
#endif
   {
    if(scale&&!fixed){setPrice(1200*toCome(left,scale));if(REBORN)refresh();}
    Base base;Cache c;ready(&b,&s.target,&slow,&base,&c);left--;
    if(search)pickAhead(&b,piece,&base,search,&a);else pick(&b,piece,&s.target,&slow,&base,&a);
   }
   if(times){
    clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t1);int h=maxHeight(&b);
    fprintf(times,"%d,%d,%d,%d,%d,%.1f,%d,",j,i,was,piece,h,(t1.tv_sec-t0.tv_sec)*1e6+(t1.tv_nsec-t0.tv_nsec)*1e-3,worth[a.linesCleared]);
    for(int y=20-h;y<20;y++)fprintf(times,"%03x",b.rows[y]);
    fputc('\n',times);
   }
   if(a.linesCleared==4)for(int x=0;x<10;x++){int open=0;for(int y=0;y<20;y++)open+=__builtin_popcount(b.rows[y])==9&&!getCell(&b,y,x);if(open>=4){wells[handed][x]++;break;}}
   points+=worth[a.linesCleared];tetrises+=a.linesCleared==4;lines+=a.linesCleared;topped=a.finished;
   b=a;b.linesCleared=b.score=b.tetrises=0;
  }
  printf("%d,%d,%d,%d,%d,%d,%d\n",j,i,points,topped,tetrises,lines,length-left);fflush(stdout);
 }
 for(int h=0;h<2;h++){fprintf(stderr,"Tetrises by column%s:",h?" after the handover":"");for(int x=0;x<10;x++)fprintf(stderr," %ld",wells[h][x]);fputc('\n',stderr);}
 fprintf(stderr,"%.2f us/move, %ld moves\n",1e6*(clock()-start)/CLOCKS_PER_SEC/moves,moves);
}
#ifndef NOMAIN
int main(int argc,char **argv){
 if(argc==7&&!strcmp(argv[1],"race")){setPrice(atof(argv[5]));raceBoth(argv);}
 else if((argc==5||argc==6)&&!strcmp(argv[1],"train")){setPrice(atof(argv[4]));trainBoth(strtoul(argv[2],0,10),atof(argv[3]),argc==6?argv[5]:0);}
 else if(argc==8&&!strcmp(argv[1],"run")){setPrice(atof(argv[6]));runBoth(strtoul(argv[2],0,10),atol(argv[3]),atol(argv[4]),atol(argv[5]),argv[7]);}
 else if(argc==7&&!strcmp(argv[1],"play")){setPrice(atof(argv[3]));playBoth(argv);}
 else{fprintf(stderr,"usage: %s train SEED SECONDS PRICE [SURVIVOR] | run SEED UPDATES FALL KEEP PRICE SURVIVOR | play MODEL PRICE SEED PIECES DEATHS\n",argv[0]);return 2;}
}
#endif
#endif
