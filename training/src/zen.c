#ifdef LINES
#error "LINES=1 is now LINESLEFT=1. LINES=n is race.c's: the game ends at n lines"
#endif
#include "net.h"
// Decisions per update, boards per optimiser step, and the share of each target carried back from the next
// decision. The trace also ends at the update's edge, after about BATCH/STREAMS decisions of a board.
#ifndef BATCH
#define BATCH 1000
#endif
#ifndef MINI
#define MINI 100
#endif
#ifndef TRACE
#define TRACE .875f
#endif
// MIRROR=1 fits each board, or its mirror image on a coin toss, to the same target. Play and targets
// see boards as they are, so it works with DELTA.
#ifndef MIRROR
#define MIRROR 0
#endif
// Boards played at once.
#ifndef STREAMS
#define STREAMS 64
#endif
// Passes over each update's decisions.
#ifndef EPOCHS
#define EPOCHS 3
#endif
// What follows a top-out. RESTART=0 copies another live board, and the clock runs on. RESTART=1 starts from empty,
// and the clock runs on. RESTART=2 plays separate games: every board starts empty with CAP pieces to place, and
// starts again when it tops out or places them all.
#ifndef RESTART
#define RESTART 0
#endif
// EMPTY=n sends one top-out in n, by chance, back to an empty board, and the rest copy another as RESTART=0 does. The clock runs on. 0 is never.
#ifndef EMPTY
#define EMPTY 0
#endif
_Static_assert(!EMPTY||!RESTART,"EMPTY is a share of RESTART=0's copies");
// STAGGER=1 starts the boards' clocks spread evenly over the race. STAGGER=0 starts them all at CAP.
#ifndef STAGGER
#define STAGGER 1
#endif
// HARD=n gives n of the boards over to hard positions: they start from boards that the ordinary ones reached lately,
// with the pieces left they had there, and are dealt ordinary pieces. When such a game ends it starts from another.
// HARDGAP=0: hard means the last HARDLEFT pieces, and those games start with exactly HARDLEFT to go.
// HARDGAP=g: hard means that for at least HARDCLOSE of the seven pieces the two best landings are within g points,
// and those games last HARDRUN pieces.
// Each decision's loss is weighted by (its region's share of ordinary play / its share of training)^CORRECT, scaled to
// average 1. CORRECT=0 is plain oversampling and 1 undoes it. Scores in training.csv count ordinary boards only.
#ifndef HARD
#define HARD 0
#endif
#ifndef HARDLEFT
#define HARDLEFT 60
#endif
#ifndef HARDGAP
#define HARDGAP 0
#endif
#ifndef HARDCLOSE
#define HARDCLOSE 4
#endif
#ifndef HARDRUN
#define HARDRUN 20
#endif
#ifndef CORRECT
#define CORRECT 0
#endif
// LOOK=n searches one piece deeper when it works out targets: of each piece's landings, the best n by the network's own
// value, and within LOOKGAP points of the best, are valued again by the mean over the next seven pieces of the best
// reply. A pruning network (PRUNER_NET in the environment) picks the replies to value, at most LOOKKEEP a piece and
// fewer once their share reaches LOOKMASS. LOOKPLAY=1 also plays the move that search picks. All seven pieces are
// searched for the target anyway, so that costs nothing more. Pieces still aren't seen in advance.
#ifndef LOOK
#define LOOK 0
#endif
#ifndef LOOKGAP
#define LOOKGAP 200
#endif
#ifndef LOOKKEEP
#define LOOKKEEP 99
#endif
#ifndef LOOKMASS
#define LOOKMASS .8f
#endif
#ifndef LOOKDEEPER // more pieces to look past the reply: the best reply, by the network's own value, is valued again by its own replies
#define LOOKDEEPER 0
#endif
#ifndef LOOKPLAY
#define LOOKPLAY 1
#endif
enum {Streams=STREAMS, N=BATCH, Ordinary=Streams-HARD};
_Static_assert(N%MINI==0&&N>Streams,"BATCH must be a multiple of MINI and exceed STREAMS");
#ifndef EXPECT
#define EXPECT 0
#endif
// SPREAD=1 trains more outputs from the last hidden sums: the chances that the points still to come are 0, 400, 800, ...
// Nothing reads them in play, and they are not in the model file. The loss is cross-entropy against the same target as
// the value's, seven next pieces and a trace, but of whole distributions. The form is Turbo1's, from win.c.
// SPREADWEIGHT scales its gradient into the shared layers only. The outputs' own weights get all of it, at HEADRATE
// times the rate. At SPREADWEIGHT=0 the rest of the network trains exactly as without them.
#ifndef SPREAD
#define SPREAD 0
#endif
#ifndef SPREADWEIGHT
#define SPREADWEIGHT .01f
#endif
#ifndef HEADRATE
#define HEADRATE 10.f
#endif
// With THREADS=n, a minibatch's gradient is the sum of n parts, so results depend on n but not on how many threads
// run (OMP_NUM_THREADS up to n) or on their timing. Moves and targets are the same as with one thread.
#if HARD
_Static_assert(EXPECT&&THREADS==1&&!RESTART&&!ROLL&&Ordinary>1&&HARDLEFT<CAP,"HARD needs EXPECT=1, THREADS=1, RESTART=0 and ROLL=0");
enum {Kept=256}; // the latest hard boards of ordinary play
static struct {Board b[Kept];int count,run[Streams];float ordinary,training;} hard; // run: pieces left in a hard game, 0 for an ordinary one
static float gap; // between the two best landings of the last move
#endif
#if THREADS>1
_Static_assert(SPATIAL&&!DEEP&&!SYM&&DELTA==2&&EXPECT,"THREADS needs SPATIAL=1, DEEP=0, SYM=0, DELTA=2 and EXPECT=1");
#define EACH(i,n,size) _Pragma("omp parallel num_threads(team())") {me=omp_get_thread_num();_Pragma(size) for(int i=0;i<(n);i++)
#define DONE }
#endif
#include <time.h>
static double now(void){struct timespec t;assert(!clock_gettime(CLOCK_MONOTONIC,&t));return t.tv_sec+1e-9*t.tv_nsec;}
#if SYM!=0 && SYM!=2 && SYM!=4 && SYM!=5
#error "trainer: SYM=0 as seen, 2 larger of both orientations, 4 random orientation per evaluation, 5 random orientation per decision, target and sample"
#endif
static Pieces coins;static int turned;
static void toss(void){
#if SYM==4 || SYM==5
 turned=uniform(&coins)<.5;
#endif
}
// SIDE=1 asks the network about a board the way round that its edges say, as the app does: the lower of the two edge columns goes on the left, where the network keeps its well.
// Level edges are asked both ways and the larger counts, and then either way is trained on a coin toss. For networks with their well on the left.
#ifndef SIDE
#define SIDE 0
#endif
#if SIDE
_Static_assert(SPATIAL&&DELTA==2&&!SYM&&!MIRROR&&!DEEP,"SIDE needs DELTA=2, without SYM or MIRROR");
static int edges(const Board*b){return bitLength(b->cols[0])-bitLength(b->cols[9]);} // the left edge's height less the right's
static Board asked(Board b){int d=edges(&b);return d>0||(!d&&uniform(&coins)<.5)?flipped(b):b;} // for training
#endif
// The network's value of a board, leaving the orientation it used in *b and *c.
static float evaluate(Board *b,const Net *net,const Table *table,Cache *c){
#if SYM==4
 toss();
#endif
 if(turned)*b=flipped(*b);
#if DELTA==2
#if SIDE
 if(net==&s.target){int d=edges(b);if(d>0)*b=flipped(*b);float v=cached(b,net,c);if(!d){Board m=flipped(*b);Cache e;float w=cached(&m,net,&e);if(w>v){v=w;*b=m;*c=e;}}return v;}
#endif
 if(net==&s.target)return cached(b,net,c);
#endif
 float v=forward(b,net,table,c);
#if SYM==2
 Board m=flipped(*b);Cache d;float w=forward(&m,net,table,&d);
 if(w>v){v=w;*b=m;*c=d;}
#endif
 return v;
}
// LASTI=1 trains for the game whose last piece is always an I, and the player knows it: that piece is dealt as an I, and a board with
// one piece left is worth its best I landing in every target and choice. See eval.c for playing it. For separate games, RESTART=2.
#ifndef LASTI
#define LASTI 0
#endif
#if LASTI
_Static_assert(LASTI==1&&RESTART==2&&EXPECT&&THREADS==1&&!LOOK&&!SPREAD&&!HARD&&DELTA!=1&&!ROLL,"LASTI needs RESTART=2, EXPECT=1 and THREADS=1, without LOOK, SPREAD, HARD, ROLL or DELTA=1");
static float lastWorth(const Board *b,float *survive){
 Board a[MAXC];int n=choices(b,0,a);float top=0,alive=0;
 for(int j=0;j<n;j++){float v=a[j].score-b->score;if(v>top||(v==top&&!a[j].finished)){top=v;alive=!a[j].finished;}}
 if(survive)*survive=alive;return top;
}
#endif
#if TEN
#ifndef RACE_CAP
#define RACE_CAP CAP
#endif
#include "ten.h"
_Static_assert(CAP==100&&RESTART==2&&EXPECT&&THREADS==1&&!LASTI&&!LOOK&&!SPREAD&&!HARD&&DELTA!=1&&!ROLL,"TEN needs CAP=100, RESTART=2, EXPECT=1 and THREADS=1, without LASTI, LOOK, SPREAD, HARD, ROLL or DELTA=1");
#endif
#if LINESLEFT
#define SPOT(b) b.horizon=spot(&b,b.horizon);
#else
#define SPOT(b)
#endif
// LIFE=n takes n points off a game that ends with pieces left in its plan, from update LIFEFROM on: one fixed price on dying, with no
// survival output and no dial. The same LIFE in race.c plays by it. The points a race reports leave it out.
#ifndef LIFE
#define LIFE 0
#endif
#ifndef LIFEFROM
#define LIFEFROM 0
#endif
#if LIFE
_Static_assert(EXPECT&&!LOOK&&!SPREAD&&!HARD&&!TEN&&!LASTI&&!LINESLEFT&&!ROLL,"LIFE needs EXPECT=1, without LOOK, SPREAD, HARD, TEN, LASTI, LINESLEFT or ROLL");
static float deathCosts; // set each update by pool.c
#else
#define deathCosts 0
#endif
// MID=300: only the clocks above it are trained, for the long middle of races longer than the plan, where the network is always told CAP pieces.
// A board's clock runs from CAP to MID+1 and then starts again on the same board, so nearly all boards are ones a long race passes through. At MID and below another network,
// FROZEN in the environment, says what boards are worth, and it never changes.
#ifndef MID
#define MID 0
#endif
#if MID
_Static_assert(MID<CAP&&EXPECT&&DELTA==2&&CACHES>1&&!RESTART&&!ROLL&&!TEN&&!LASTI&&!LINESLEFT&&!SPREAD&&!HARD&&THREADS==1,"MID needs EXPECT=1, DELTA=2 and CACHES=2, and a plain race");
static Net frozen;static Table frozenTable;
static void freeze(void){FILE*f=fopen(getenv("FROZEN"),"rb");assert(f&&fread(&frozen,sizeof frozen,1,f)==1&&fgetc(f)==EOF);fclose(f);cacheAt=1;build(&frozen,&frozenTable);tabulate(&frozen,&frozenTable);cacheAt=0;}
#endif
static float forecast(Board b,int n,float *survive){
 if(b.finished || !n){
  if(survive)*survive=!b.finished;
  return b.finished&&n?-deathCosts:0;
 }
#if MID
 if(n<=MID){b.horizon=n;Cache c;cacheAt=1;float pred=cached(&b,&frozen,&c);cacheAt=0;if(survive)*survive=probability(&frozen,&c);return 1000*pred;}
#endif
#if LASTI
 if(n==1)return lastWorth(&b,survive);
#endif
#if TEN
 float known;if(tenKnown(&b,n,&known)){if(survive)*survive=1;return TENPAY*known;}
#endif
#if LINESLEFT
 b.horizon=spot(&b,n);
#else
 b.horizon=n;
#endif
 Cache c;
 float pred=evaluate(&b,&s.target,&slow,&c);
 if(survive)*survive=probability(&s.target,&c);
 assert(isfinite(pred));
#if TEN
 return TENPAY*tenChance(pred);
#endif
 return 1000*pred;
}
// DELTA=2 (SPATIAL=1 only) looks up shares of the target network's sums, cached between boards.
// DELTA=1 values candidates by their differences from the current board. Same function, faster,
// but rounding differs, so runs do not match DELTA=0 bit for bit.
#ifndef DELTA
#define DELTA 0
#endif
#if DELTA==2 && !SPATIAL
#error "DELTA=2 needs SPATIAL=1"
#endif
#if DELTA==1 && SPATIAL && DEEP
#error "DEEP needs DELTA=0 or 2"
#endif
#if DELTA && (SYM || SLIDING)
#error "DELTA supports SYM=0 and SLIDING=0 only"
#endif
#if LINESLEFT
_Static_assert(CAP==130&&RESTART==0&&EXPECT&&!LOOK&&!SPREAD&&!HARD&&!TEN&&!LASTI&&DELTA!=1&&!ROLL,"LINESLEFT needs CAP=130 and EXPECT=1, without RESTART, LOOK, SPREAD, HARD, TEN, LASTI, ROLL or DELTA=1");
// In live[], phase[] and buf[] a board's horizon is its lines left. It becomes a spot only for the network.
// Lines left after a landing. The clear that reaches 0 may overshoot, and the game is then over with its points kept.
static int linesAfter(const Board *b,const Board *a){int n=b->horizon-(a->linesCleared-b->linesCleared);return n<0?0:n;}
#endif
static Board move(Board b,int piece,int future){
 Board cand[MAXC];int n=choices(&b,piece,cand),best=0;
#if HARD
 gap=INFINITY;
#endif
 if(!n){b.finished=1;return b;}
 float top=-INFINITY;toss();
#if HARD
 float second=-INFINITY;
#endif
#if DELTA==1
 Base base;Cache scratch;
 if(future){b.horizon=future;prepare(&b,&s.target,&slow,&base,&scratch);}
#endif
 for(int i=0;i<n;i++){
#if DELTA==1
  float v=cand[i].score-b.score+(future?1000*nearby(&base,cand+i,&s.target,&slow):0);
#elif LINESLEFT
  float v=cand[i].score-b.score+forecast(cand[i],linesAfter(&b,cand+i),NULL);
#else
  float v=cand[i].score-b.score+forecast(cand[i],future,NULL);
#endif
#if HARD
  if(v>top)second=top;else if(v>second)second=v;
#endif
  if(v>top){best=i;top=v;}
 }
#if HARD
 gap=top-second;
#endif
 return cand[best];
}
#if LOOK
_Static_assert(SPATIAL&&!DEEP&&DELTA==2&&EXPECT&&THREADS==1&&!SYM&&!HARD&&!ROLL&&!SPREAD,"LOOK needs SPATIAL=1, DELTA=2, EXPECT=1 and THREADS=1, without DEEP, SYM, HARD, ROLL or SPREAD");
#include "pruner.h"
static long lookedAt,replyValues; // landings searched, and replies valued for them
// The pruner's own input is lines left in a 130-line game: see race.c, whose counting this repeats for 340 pieces.
static int cellsToCome(const Board *b,int n){int cells=4*n-60;for(int i=0;i<20;i++)cells+=__builtin_popcount(b->rows[i]);return cells;}
static int beyond;
static int linesShown(const Board *b,int n){int l=(cellsToCome(b,n)-beyond)/10;return l>130?130:l<1?1:l;}
// Mean over the next piece of the best reply's points, with n pieces to place, and the survival chance that goes with it.
static float replies(Board b,int n,int deeper,float *survive){
 if(b.finished||!n){*survive=!b.finished;return 0;}
 float z[LANDINGS],sum=0,live=0;prunerPass(b.cols,b.rows,linesShown(&b,n),z);
 for(int q=0;q<7;q++){
  int g[MAXC],r[MAXC],c[MAXC],h[10],o[MAXC];float y[MAXC];int m=placements(&b,q,g,r,c,h);if(!m)continue;
  for(int j=0;j<m;j++)y[j]=z[landing(h,q,g[j],r[j],c[j])];
  m=prunerKeep(y,m,LOOKKEEP,LOOKMASS,o);replyValues+=m;
  float top=-INFINITY,chance=0;Board best=b;
  for(int j=0;j<m;j++){float p;Board a=after(&b,g[o[j]],r[o[j]],c[o[j]]);float v=a.score-b.score+forecast(a,n-1,&p);if(v>top){top=v;chance=p;best=a;}}
  if(deeper&&top>-INFINITY)top=best.score-b.score+replies(best,n-1,deeper-1,&chance);
  sum+=top;live+=chance;
 }
 *survive=live/7;return sum/7;
}
// The searched value of b, averaged over the piece in hand, and the board after each piece's best landing.
static float searched(Board b,float *alive,Board *next){
 int n=b.horizon-1;float sum=0,live=0;int extra=cellsToCome(&b,n+1)-1300;beyond=extra>0?extra:0;
 for(int q=0;q<7;q++){
  Board a[MAXC];float u[MAXC],p,best=-INFINITY,chance=0,first=0;int m=choices(&b,q,a),pick=-1;
  for(int j=0;j<m;j++)u[j]=a[j].score-b.score+forecast(a[j],n,NULL);
  for(int k=0;k<LOOK&&k<m;k++){
   int i=-1;for(int j=0;j<m;j++)if(u[j]>-INFINITY&&(i<0||u[j]>u[i]))i=j;
   if(!k)first=u[i];else if(u[i]<first-LOOKGAP)break;
   u[i]=-INFINITY;lookedAt++;
   float v=a[i].score-b.score+replies(a[i],n,LOOKDEEPER,&p);
   if(v>best){best=v;pick=i;chance=p;}
  }
  if(pick<0){next[q]=b;next[q].finished=1;continue;}
  next[q]=a[pick];sum+=best;live+=chance;
 }
 *alive=live/7;return sum*.001f/7;
}
static float lookY[N],lookP[N];
#endif
#if SPREAD
_Static_assert(SPATIAL&&EXPECT&&THREADS==1&&!SYM&&!HARD&&!MIRROR&&!ROLL,"SPREAD needs SPATIAL=1, EXPECT=1 and THREADS=1, without SYM, HARD, MIRROR or ROLL");
enum {Atoms=112,Atom=400}; // up to 44,400 points: 340 pieces and a full board come to at most 37 Tetrises
typedef struct {float w[D+1][Atoms];} Head;
static struct {Head net,target,m,v;} spread;
static void outlook(const Head *h,const Cache *c,float *p){
 memcpy(p,h->w[D],Atoms*sizeof *p);mul(D,Atoms,1,c->sum,(const float*)(h->w+0),p);
 float top=p[0],sum=0;for(int i=1;i<Atoms;i++)top=p[i]>top?p[i]:top;
 for(int i=0;i<Atoms;i++)sum+=p[i]=expf(p[i]-top);
 for(int i=0;i<Atoms;i++)p[i]/=sum;
}
// Adds weight x p, moved up by points, to y. Between two steps it is split so that the mean is kept.
static void place(const float *p,int n,float points,float weight,float *y){
 int k=(int)(points/Atom);float f=points/Atom-k;
 for(int i=0;i<n;i++){int j=i+k<Atoms?i+k:Atoms-1;y[j]+=weight*p[i]*(1-f);y[j+1<Atoms?j+1:j]+=weight*p[i]*f;}
}
// Adds the gradient of the cross-entropy against y to g, and leaves its pull on the shared layers.
static void backSpread(const Cache *c,const float *y,Head *g){
 float d[Atoms];outlook(&spread.net,c,d);
 for(int i=0;i<Atoms;i++){d[i]-=y[i];g->w[D][i]+=d[i];}
 for(int j=0;j<D;j++){
  float a=0,x=c->sum[j];
#pragma omp simd reduction(+:a)
  for(int i=0;i<Atoms;i++){a+=d[i]*spread.net.w[j][i];g->w[j][i]+=d[i]*x;}
  pull[j]=(SPREADWEIGHT)*a;
 }
}
#endif
typedef struct {Board b; float y,alive,weight; // weight: only both.c and HARD use it
#if SPREAD
 float spread[Atoms];
#endif
#if HARD
 int slot,close;
#endif
#if OUTCOMES
 int at; // outcomes.h
#endif
} Example;
static Example buf[N];
static Board live[Streams];
static Pieces stream[Streams],shuffle;
static Pieces donors;
static int cursor,phase[Streams];
static long long train_deaths,empty_visits;
static int points,quads,heights;
// EXPECT=1 averages each one-step backup over all seven next pieces instead of using the one drawn,
// about seven times the move choices per update. The trace carries those averaged corrections:
// target_i = E[backup_i] + TRACE * (target_k - value_k), k the same slot's next decision.
#if EXPECT
#if HARD
static int closeCalls; // of the seven pieces, in the last board expected() saw
#endif
static float expected(Board b,float *alive,float *dist){ // dist: SPREAD's target
#if HARD
 closeCalls=0;
#endif
 int left=b.horizon-1;float sum=0,live=0;
 int pieces=LASTI&&b.horizon==1?1:7; // piece 0 is the I
 for(int q=0;q<pieces;q++){
  Board a=move(b,q,(ROLL?CAP:b.horizon)-1);
#if HARD
  closeCalls+=gap<HARDGAP;
#endif
  float p=!a.finished,v=a.finished&&left?-deathCosts:0;
#if LINESLEFT
  left=linesAfter(&b,&a);
#endif
#if SPREAD
  static const float one=1;float next[Atoms];
  if(!a.finished&&left){Cache c;Board x=a;x.horizon=left;v=1000*evaluate(&x,&s.target,&slow,&c);p=probability(&s.target,&c);outlook(&spread.target,&c,next);place(next,Atoms,a.score-b.score,1/7.f,dist);}
  else place(&one,1,a.score-b.score,1/7.f,dist);
#else
  if(!a.finished&&left){toss();v=forecast(a,left,&p);}
#endif
  sum+=a.score-b.score+v;live+=p;
 }
 *alive=live/pieces;return sum*.001f/pieces;
}
#ifndef TEACHER // below, at TENAHEAD
#define TEACHER 0
#endif
#if TEN
static float kindMean[N],kindRatio[N]; // KINDDEALS, below
#if TEACHER
#ifndef TEACHERSTEPS
#define TEACHERSTEPS 3
#endif
#include "guests.h"
static float teacherSays(Board b,int n){b.horizon=n;return guestsSay(&b)/guests;}
static float taughtValue[N];
#endif
#if TEACHER&&TEACHERSTEPS
static float correction(int i,double mean,float said,float thought){return mean>0?kindRatio[i]*(tenChance(thought)/mean)*(said-thought):0;}
static void tenTargets(const int*death){
 static float V[N+Streams],T[N+Streams],E[N],y[N+Streams],z[N+Streams];static int on[N];
 for(int i=0;i<N+Streams;i++){Board b;Cache c;if(i<N)b=buf[i].b;else{int j=(cursor+i-N)%Streams;b=live[j];b.horizon=phase[j];}V[i]=fmaxf(evaluate(&b,&s.target,&slow,&c),TENFLOOR);y[i]=T[i]=fmaxf(i<N?taughtValue[i]:teacherSays(b,b.horizon),TENFLOOR);}
 for(int i=0;i<N;i++)E[i]=kindMean[i]>0?logf(kindMean[i])+TENSHIFT:TENFLOOR,on[i]=!death[i]&&kindMean[i]>0;
 for(int h=0;h<TEACHERSTEPS;h++){for(int i=0;i<N;i++)z[i]=fminf(TENSHIFT,fmaxf(TENFLOOR,E[i]+(on[i]?correction(i,kindMean[i],y[i+Streams],V[i+Streams]):0)));for(int i=N;i<N+Streams;i++)z[i]=T[i];memcpy(y,z,sizeof y);}
 for(int i=0;i<N;i++){buf[i].y=y[i];buf[i].alive=1;assert(isfinite(y[i]));}
#ifdef TEACHERCHECK
 static int n;static double a[6],e;for(int i=0;i<N;i++)if(on[i]&&kindMean[i]>1e-5){double d=y[i]-E[i],v=T[i]-V[i];a[0]+=1;a[1]+=d;a[2]+=d*d;a[3]+=v;a[4]+=v*v;e+=E[i]-V[i];}
 if(++n%100==0)fprintf(stderr,"boards %g: target less one piece on %+.4f +- %.4f, spread %.4f; teacher less own %+.4f, spread %.4f; one piece on less own %+.4f\n",a[0],a[1]/a[0],sqrt(a[2])/a[0],sqrt(a[2]/a[0]),a[3]/a[0],sqrt(a[4]/a[0]),e/a[0]);
#endif
}
#else
// The target is the logarithm of the chance averaged over the seven pieces. A change of d in the next board's logarithm moves it by d
// times that board's share of the average, so the trace carries each correction back with that weight.
// TENLESSON=1, with TENSEARCH: the lesson also has what the search found by looking a piece further. To the logarithm of the ordinary mean it adds that of the ratio between the search's values with and
// without the further piece, both through the same pruner, so what the pruner leaves out doesn't pull the lessons down. The further value is the mean over seven pieces of the reply that looked best before
// it was looked at, so no landing is picked for a lucky value of its own. The trace carries back only what the next board's lesson adds to its ordinary mean, as the further look has the rest.
#ifndef TENLESSON
#define TENLESSON 0
#endif
#if TENLESSON
static float seekLesson(const Board*b,int n);static double lessonSum,lessonSquares;static long lessons;
#endif
static void tenTargets(const int *death){
 static float V[N];
 for(int i=N-1;i>=0;i--){
  Board b=buf[i].b;Cache c;float p,mean=kindRatio[i]>0?kindMean[i]:expected(b,&p,0)*1000/TENPAY,y=mean>0?logf(mean)+TENSHIFT:TENFLOOR;int k=i+Streams;
#if TEACHER
  V[i]=taughtValue[i];
#else
  V[i]=evaluate(&b,&s.target,&slow,&c);
#endif
#if TENLESSON
  V[i]=y;if(mean>0){float d=seekLesson(&b,b.horizon);y+=d;if(d){lessons++;lessonSum+=d;lessonSquares+=d*d;}}
#endif
  if(V[i]<TENFLOOR)V[i]=TENFLOOR;
  if(!death[i]&&k<N&&mean>0)y+=TRACE*(kindRatio[i]>0?kindRatio[i]:1)*(tenChance(V[k])/mean)*(buf[k].y-V[k]);
  buf[i].y=y<TENFLOOR?TENFLOOR:y>TENSHIFT?TENSHIFT:y;buf[i].alive=1;assert(isfinite(y));
 }
}
#endif
#endif
static void averagedTargets(const int *death,const int *reward){
 static float V[N],P[N];
#if SPREAD
 static float now[N][Atoms];
#endif
#if THREADS>1
 static float Y[N],Q[N];
 EACH(i,N,"omp for schedule(dynamic,8)"){Y[i]=expected(buf[i].b,Q+i,0);V[i]=forecast(buf[i].b,buf[i].b.horizon,P+i)*.001f;}DONE
#endif
 for(int i=N-1;i>=0;i--){
  int left=buf[i].b.horizon-1,k=i+Streams;
#if THREADS>1
  float p=Q[i],y=Y[i];
#else
#if SPREAD
  float *dist=buf[i].spread;memset(dist,0,sizeof buf[i].spread);
  Board x=buf[i].b;Cache c;evaluate(&x,&s.target,&slow,&c);outlook(&spread.target,&c,now[i]);
  if(!death[i]&&left&&k<N){float d[Atoms];for(int a=0;a<Atoms;a++)d[a]=buf[k].spread[a]-now[k][a];place(d,Atoms,reward[i],TRACE,dist);}
#else
  float *dist=0;
#endif
#if LOOK
  float p=lookP[i],y=lookY[i];(void)dist;
#else
  float p,y=expected(buf[i].b,&p,dist);
#endif
  toss();V[i]=forecast(buf[i].b,left+1,&P[i])*.001f;
#endif
#if HARD
  buf[i].close=closeCalls;
#endif
  if(!death[i]&&(LINESLEFT||left>MID)&&k<N){y+=TRACE*(buf[k].y-V[k]);p+=TRACE*(buf[k].alive-P[k]);}
  buf[i].y=y;buf[i].alive=p<0?0:p>1?1:p;
  assert(isfinite(y));
 }
}
#endif
#if HARD
static int isHard(const Example *e){return HARDGAP?e->close>=HARDCLOSE:e->b.horizon<=HARDLEFT;}
static void keepHard(Board b){hard.b[hard.count++%Kept]=b;}
// Whether board j's game is over and another hard one should start on it. a is the board after this move.
static int nextHard(int j,int over,Board *a){
 if(j<Ordinary)return 0;
 if(hard.run[j]&&--hard.run[j]==0)over=1;
 if(!over||hard.count<Streams)return 0;
 *a=hard.b[(int)(uniform(&donors)*(hard.count<Kept?hard.count:Kept))];
 phase[j]=a->horizon;hard.run[j]=HARDGAP?HARDRUN:a->horizon;
 return 1;
}
static void weigh(void){
 int all=0,own=0,ownHard=0;
 for(int i=0;i<N;i++){int h=isHard(buf+i),o=buf[i].slot<Ordinary;all+=h;own+=o;ownHard+=o&&h;}
 // Shares of the hard region, averaged over about 100 updates.
 float p=(float)ownHard/own,q=(float)all/N;
 if(hard.training==0){hard.ordinary=p;hard.training=q;}
 hard.ordinary+=.01f*(p-hard.ordinary);hard.training+=.01f*(q-hard.training);
 p=hard.ordinary;q=hard.training;
 float in=q>0?powf(p/q,CORRECT):1,out=q<1?powf((1-p)/(1-q),CORRECT):1,mean=q*in+(1-q)*out;
 for(int i=0;i<N;i++)buf[i].weight=(isHard(buf+i)?in:out)/mean;
}
#endif
#if TEN
// Half the games are whole ones. The rest start empty with 20 to 90 pieces to come, so that later boards aren't rare.
#ifndef TENQUIT
#define TENQUIT 2e-6f
#endif
// TENGROW=n: over the first n updates the games are short, from 20 pieces only at the start to anything from 20 to 100. A new player otherwise almost
// never reaches an ending that could still be a ten, and learns that all is lost.
#ifndef TENGROW
#define TENGROW 0
#endif
static int tenStart(void){
#if TENGROW
 long done=adamStep/(EPOCHS*(N/MINI));if(done<TENGROW)return 10*(2+(int)((1+8.*done/TENGROW)*uniform(&donors)));
#endif
 return uniform(&donors)<.5?CAP:10*(2+(int)(8*uniform(&donors)));
}
// TENFROM=1: half the games played at once, the odd ones, start on boards drawn from the file TEN_FROM (tools/tenstarts.py: the pieces to come and 20 rows, uint16), and the rest as above. TENSHARE=8: one in eight, not half.
#ifndef TENFROM
#define TENFROM 0
#endif
#ifndef TENSHARE
#define TENSHARE 2
#endif
#if TENFROM
static struct {uint16_t left,rows[20];}*met;static int metCount;
static Board tenMet(int*left){
 if(!met){FILE*f=fopen(getenv("TEN_FROM"),"rb");assert(f&&!fseek(f,0,SEEK_END));metCount=ftell(f)/sizeof*met;rewind(f);met=malloc(metCount*sizeof*met);assert(metCount&&fread(met,sizeof*met,metCount,f)==(size_t)metCount);fclose(f);}
 int i=(int)(uniform(&donors)*metCount);Board b={0};for(int y=0;y<20;y++)for(int x=0;x<10;x++)if(met[i].rows[y]>>(9-x)&1)flip(&b,y,x);*left=met[i].left;return b;
}
#endif
// CLUMSY=x: x in a hundred games are played carelessly, so that bad boards are learned too. Each such game has its own rate of slips, .01 to .4, as likely in each doubling. A slip is a landing picked blindly,
// half the time from all that keep ten possible, and half from those with at least a tenth of the best one's chance. The trace ends there, so what's learned is still what boards are worth to a player who doesn't slip.
// In these games nine in ten boards under CLUMSYQUIT are given up, or most of them would be spent on lost boards.
#ifndef CLUMSY
#define CLUMSY 0
#endif
// CLUMSYNEAR=x makes them games that wander instead: a slip is a landing with at least x of the best one's chance, any of those but the best, and the rate is .01 to CLUMSYMOST (.4, or .1 here). The boards it leads to
// are ones worth playing on that the network's own games pass by. Such games are given up no sooner than others.
#ifndef CLUMSYNEAR
#define CLUMSYNEAR 0
#endif
#ifndef CLUMSYMOST
#define CLUMSYMOST (CLUMSYNEAR>0?.1f:.4f)
#endif
#ifndef CLUMSYQUIT
#define CLUMSYQUIT (CLUMSYNEAR>0?TENQUIT:2e-6f)
#endif
#ifndef KINDDEALS
#define KINDDEALS 0
#endif
#if CLUMSY
_Static_assert(!KINDDEALS,"CLUMSY needs even deals");
static float slipRate[Streams];
static Board slipped(const Board*b,int piece,Board good){
 Board a[MAXC];float u[MAXC],top=0,least=CLUMSYNEAR>0?CLUMSYNEAR:uniform(&donors)<.5?.1f:0;int n=choices(b,piece,a),left=b->horizon-1,to=-1,seen=0,best=-1;float k;
 for(int i=0;i<n;i++){u[i]=a[i].finished||(tenKnown(a+i,left,&k)&&!k)?-1:forecast(a[i],left,NULL);if(u[i]>top)top=u[i],best=i;}
 for(int i=0;i<n;i++)if(u[i]>=0&&u[i]>=least*top&&!(CLUMSYNEAR>0&&(i==best||top<=0))&&uniform(&donors)*++seen<1)to=i;
 return to<0?good:a[to];
}
#endif
// LATEEACH=n adds n boards to every small batch that the games never ask about: one Tetris to make with 9 pieces to come, two in three of them alive, and now and then the empty board with 10. Their exact
// chances are in the table. The loss is as in src/endfit.c with NINE=1: the chance's error over the best there is with 9 to come, times LATEWEIGHT.
#ifndef LATEEACH
#define LATEEACH 0
#endif
#ifndef LATEWEIGHT
#define LATEWEIGHT 1.5f
#endif
#if LATEEACH
static uint64_t*nines;static long nineCount;static double lateWrong;static long lateSeen;
static void teachLate(Net*g,Table*dt){
 if(!nines){for(int go=0;go<2;go++){nineCount=0;for(uint64_t i=0;i<=tenMask;i++)if(tenKeys[i]>>40==9){if(go)nines[nineCount]=tenKeys[i]&((1ull<<40)-1);nineCount++;}if(!go)nines=malloc(8*nineCount);}assert(nineCount>100);}
 for(int e=0;e<LATEEACH;e++){
  Board b={0};b.horizon=10;if(uniform(&donors)>=.02){
   uint64_t k=nines[(long)(uniform(&donors)*nineCount)];b.horizon=9;
   if(uniform(&donors)<1/3.){int c[4],m=0,j;for(j=0;j<40;j++)if(k>>j&1)c[m++]=j;assert(m==4);do j=(int)(40*uniform(&donors));while(k>>j&1);k^=1ull<<c[(int)(4*uniform(&donors))]|1ull<<j;}
   for(int y=0;y<4;y++)for(int x=0;x<10;x++)if(k>>(10*y+9-x)&1)flip(&b,19-y,x);}
  float y;assert(tenKnown(&b,b.horizon,&y));
#if SIDE
  b=asked(b);
#endif
  Cache c;float z=forward(&b,&s.net,&online,&c),d=LATEWEIGHT*(expf(fminf(z,TENSHIFT+1)-TENSHIFT)-y)/.027f;lateWrong+=fabsf(d)/LATEWEIGHT;lateSeen++;
  back(&c,d>3?3:d<-3?-3:d,1,g,dt,&b);
 }
}
#endif
// KINDDEALS=1 deals each piece with odds in proportion to the chance of ten after its best landing, to a power drawn for each game between 0 and 1.
// At 1 the boards come as often as games that make ten pass through them. Targets still average the seven pieces evenly, and the trace is
// multiplied by even odds over the odds dealt, so what's learned is for even deals. The points reported are for the deals dealt.
// EVENDEALS=1, with KINDDEALS: the power is 0 in every game, so the deals are even ones, the same as without KINDDEALS. For TENAHEAD on even deals.
#ifndef EVENDEALS
#define EVENDEALS 0
#endif
#if TEN && !KINDDEALS && (TENAHEAD || EVENDEALS)
#error "TENAHEAD and EVENDEALS do nothing without KINDDEALS=1"
#endif
#if KINDDEALS
static float kindPower[Streams];
// TENAHEAD=n, with TEN and KINDDEALS: a landing is worth the mean over the next piece of its best reply, n pieces on, and not what the network says of it. That picks the moves
// of the training games and makes their targets. Of a piece's landings the TENAHEADTOP best within TENAHEADNEAR (in the log of the chance) are looked at, further on TENAHEADREPLIES
// replies of those the pruner keeps. A board that the network gives less than TENAHEADFROM is taken as it says.
#ifndef TENAHEAD
#define TENAHEAD 0
#endif
#if TENAHEAD
#ifndef TENAHEADTOP
#define TENAHEADTOP 3
#endif
#ifndef TENAHEADNEAR
#define TENAHEADNEAR 1.f
#endif
#ifndef TENAHEADREPLIES
#define TENAHEADREPLIES 2
#endif
#ifndef TENAHEADFROM
#define TENAHEADFROM 2e-6f
#endif
#ifndef TENAHEADMASS
#define TENAHEADMASS .95f
#define TENAHEADKEEP 8
#endif
#include "pruner.h"
enum{AheadBits=18};static struct{uint64_t key;float v;}aheadHeld[1<<AheadBits];static uint64_t aheadAge; // raised by each update, as the network changes
static long aheadBoards,aheadValued;
static float aheadBest(const Board*a,const float*u,int m,int n,int more,int most,int*pick);
static float aheadValue(const Board*b,int n,int more){ // the mean over the next piece of its best reply, n to come, `more` further pieces ahead for the best of those
 float v,sum=0,z[LANDINGS];if(tenKnown(b,n,&v))return TENPAY*v;
 uint64_t k=tenHash(aheadAge<<16|n<<8|more);for(int i=0;i<20;i+=5){uint64_t r=0;for(int j=0;j<5;j++)r=r<<10|b->rows[i+j];k=tenHash(k*31^r);}k|=1;
 uint64_t at=k>>(64-AheadBits);if(aheadHeld[at].key==k)return aheadHeld[at].v;
 int cells=4*n-60;for(int i=0;i<20;i++)cells+=__builtin_popcount(b->rows[i]);
 prunerPass(b->cols,b->rows,cells<20?1:cells/10,z);aheadBoards++;
 for(int q=0;q<7;q++){
  int g[MAXC],r[MAXC],c[MAXC],h[10],o[MAXC];float y[MAXC],w[MAXC];Board a[MAXC];int m=placements(b,q,g,r,c,h);if(!m)continue;
  for(int j=0;j<m;j++)y[j]=z[landing(h,q,g[j],r[j],c[j])];
  m=prunerKeep(y,m,TENAHEADKEEP,TENAHEADMASS,o);aheadValued+=m;
  for(int j=0;j<m;j++){a[j]=after(b,g[o[j]],r[o[j]],c[o[j]]);w[j]=a[j].finished?0:forecast(a[j],n-1,NULL);}
  sum+=aheadBest(a,w,m,n-1,more,TENAHEADREPLIES,NULL);}
 aheadHeld[at].key=k;return aheadHeld[at].v=sum/7;
}
static float aheadBest(const Board*a,const float*u,int m,int n,int more,int most,int*pick){ // the best of m landings worth u: as they are, or by aheadValue
 float w[MAXC],first=0,best=0;int at=0;for(int j=0;j<m;j++){w[j]=u[j];if(u[j]>first)first=u[j],at=j;}
 if(more&&first>=TENPAY*TENAHEADFROM){int to=at;for(int c=0;c<most&&c<m;c++){int i=0;for(int j=1;j<m;j++)if(w[j]>w[i])i=j;if(w[i]<=0||w[i]<first*expf(-TENAHEADNEAR))break;w[i]=-1;float v=aheadValue(a+i,n,more-1);if(v>best)best=v,to=i;}at=to;first=best;}
 if(pick)*pick=at;return first;
}
static Board aheadMove(const Board*b,int q,float*worth){
 Board a[MAXC];float u[MAXC];int m=choices(b,q,a),pick=0;*worth=0;if(!m){Board x=*b;x.finished=1;return x;}
 for(int j=0;j<m;j++)u[j]=a[j].finished?0:forecast(a[j],b->horizon-1,NULL);
 *worth=aheadBest(a,u,m,b->horizon-1,TENAHEAD,TENAHEADTOP,&pick);return a[pick];
}
#endif
// TEACHER=1, with TEN and KINDDEALS: the average of other networks, fixed, named by GUESTS in the environment (guests.h), takes the place of this one's own word on what boards are worth. Of a piece's
// TEACHERSTEPS=n (3) takes that average's word n pieces on along the training game, with the luck of those pieces taken out by this network's own chances: one short playout a board, for no more than
// valuing each board once. TEACHERSTEPS=0: of a piece's landings this network's TEACHERTOP best are valued by the average, which picks among them. A target is the mean of those over the seven pieces, and the trace's corrections are the average's too.
#if TEACHER&&!TEACHERSTEPS
#ifndef TEACHERTOP
#define TEACHERTOP 3
#endif
static Board taughtMove(const Board*b,int q,float*chance){
 Board a[MAXC];float u[MAXC];int m=choices(b,q,a),n=b->horizon-1,to=-1;*chance=0;
 for(int j=0;j<m;j++)u[j]=a[j].finished?0:forecast(a[j],n,NULL);
 for(int c=0;c<TEACHERTOP&&c<m;c++){int i=0;for(int j=1;j<m;j++)if(u[j]>u[i])i=j;if(u[i]<=0)break;u[i]=-1;float v;if(!tenKnown(a+i,n,&v))v=tenChance(teacherSays(a[i],n));if(to<0||v>*chance)*chance=v,to=i;}
 if(to<0){Board x=*b;x.finished=1;return x;}return a[to];
}
#endif
static Board kindMove(int i,int j,const Board *b){
 Board seven[7];float chance[7];double odds[7],mean=0,sum=0;
#if TEACHER
 taughtValue[i]=teacherSays(*b,b->horizon);
#endif
#if TEACHER&&!TEACHERSTEPS
 for(int q=0;q<7;q++){seven[q]=taughtMove(b,q,chance+q);mean+=chance[q]/7.;}
#elif TENAHEAD
 for(int q=0;q<7;q++){seven[q]=aheadMove(b,q,chance+q);chance[q]=seven[q].finished?0:chance[q]/TENPAY;mean+=chance[q]/7.;}
#else
 for(int q=0;q<7;q++){seven[q]=move(*b,q,b->horizon-1);chance[q]=seven[q].finished?0:forecast(seven[q],b->horizon-1,NULL)/TENPAY;mean+=chance[q]/7.;}
#endif
 for(int q=0;q<7;q++)sum+=odds[q]=mean>0?pow(chance[q]/mean,kindPower[j]):1;
 int k=-1;
#if EVENDEALS
 k=nextPiece(&stream[j]);
#else
 double r=uniform(&stream[j])*sum;
 for(int q=0;q<7;q++)if(odds[q]>0){k=q;if((r-=odds[q])<0)break;}
#endif
 kindMean[i]=mean;kindRatio[i]=sum/7/odds[k];return seven[k];
}
#endif
#endif
#ifndef TENSEARCH
#define TENSEARCH 0
#endif
#if TENSEARCH
_Static_assert(TEN&&!KINDDEALS,"TENSEARCH needs TEN and even deals");
#include "tensearch.h"
#if TENLESSON
static float seekLesson(const Board*b,int n){float u=seekOn(b,n,0,seekShape);if(u<=seekLeast*TENPAY)return 0;float v=seekOn(b,n,1,seekShape);return v>0?fmaxf(-1,fminf(1,logf(v/u))):0;}
#endif
#endif
static void collect(void){
 points=quads=heights=0;
#if TENSEARCH
 seekAge++;
#endif
 int reward[N],death[N],first=cursor;
 for(int i=0;i<N;i++){
#if THREADS>1
  // A round moves every board once, and no board's move depends on another's in the same round.
  static Board moved[Streams];
  if(i%Streams==0){
   int round=N-i<Streams?N-i:Streams,from=cursor;
   EACH(k,round,"omp for schedule(dynamic,2)"){int j=(from+k)%Streams;Board b=live[j];b.horizon=phase[j];moved[j]=move(b,nextPiece(&stream[j]),(ROLL?CAP:b.horizon)-1);}DONE
  }
#endif
  int j=cursor;cursor=(cursor+1)%Streams;
  Board b=live[j];b.horizon=phase[j];
  empty_visits+=maxHeight(&b)==0;
  phase[j]=b.horizon==MID+1?CAP:b.horizon-1;
  buf[i].b=b;
#if THREADS>1
  Board a=moved[j];
#else
#if LOOK
  Board seven[7];lookY[i]=searched(b,lookP+i,seven);
  int piece=nextPiece(&stream[j]);Board a=LOOKPLAY?seven[piece]:move(b,piece,b.horizon-1);
#else
#if TEN && KINDDEALS
  Board a=kindMove(i,j,&b);
#else
  int piece=nextPiece(&stream[j]);if(LASTI&&b.horizon==1)piece=0;
#if TENSEARCH
  Board a=seekMove(&b,piece);
#else
  Board a=move(b,piece,(ROLL?CAP:b.horizon)-1);
#endif
#if TEN && CLUMSY
  int slip=slipRate[j]>0&&!a.finished&&uniform(&donors)<slipRate[j];if(slip)a=slipped(&b,piece,a);
#endif
#endif
#endif
#endif
  reward[i]=a.score-b.score;death[i]=a.finished;
#if LINESLEFT
  phase[j]=linesAfter(&b,&a);int complete=!phase[j];if(complete)phase[j]=CAP;
#endif
#if HARD
  buf[i].slot=j;
  if(j<Ordinary)
#endif
  {points+=reward[i];quads+=reward[i]==1200;heights+=maxHeight(&b);}
  if(a.finished){
#if RESTART
   a=(Board){0};
#else
   // Ordinary boards copy only each other, so the hard ones never change which boards ordinary play meets.
   int others=j<Ordinary?Ordinary-1:Ordinary,donor=(int)(uniform(&donors)*others);
   donor+=donor>=j;
   assert(donor!=j && donor<Ordinary && !live[donor].finished);
   a=live[donor];
#if EMPTY
   if(uniform(&donors)*EMPTY<1)a=(Board){0};
#endif
#endif
#if HARD
   if(j<Ordinary)
#endif
   train_deaths++;
  }
#if HARD
  if(nextHard(j,death[i]||b.horizon==1,&a))death[i]=1; // ends the trace: the next board isn't this one's future
  else if(!HARDGAP&&j<Ordinary&&!death[i]&&phase[j]==HARDLEFT){Board k=a;k.horizon=HARDLEFT;k.score=k.linesCleared=k.tetrises=0;keepHard(k);}
#endif
#if TEN // points: a million times the exact chances that games ended with; tetrises: how many had one
  float known;if(!death[i]&&tenKnown(&a,b.horizon-1,&known)){death[i]=1;points+=(int)(1e6f*known);quads+=known>0;}
  // Nine in ten of the boards that look over 150 times worse than an empty one at the start are given up, not played out.
  // The board before keeps its target; only the trace ends.
#if CLUMSY
  float quit=slipRate[j]>0?CLUMSYQUIT:TENQUIT;
#else
  float quit=TENQUIT;
#endif
  if(!death[i]&&forecast(a,b.horizon-1,NULL)<TENPAY*quit&&uniform(&donors)<.9){death[i]=1;heights+=1000000;} // height_sum counts them in millions
  if(death[i]){
   a=(Board){0};phase[j]=tenStart();
#if TENFROM
   if(j%TENSHARE==1)a=tenMet(phase+j);
#endif
#if KINDDEALS
   kindPower[j]=EVENDEALS?0:uniform(&donors);
#endif
#if CLUMSY
   slipRate[j]=100*uniform(&donors)<CLUMSY?.01f*powf(100*CLUMSYMOST,uniform(&donors)):0;
#endif
  }
#if CLUMSY
  if(slip)death[i]=1; // only the trace ends
#endif
#elif LINESLEFT
  if(complete)death[i]=1; // the game is over: the trace ends, and the next one starts on this board, as with pieces
#elif RESTART==2
  if(death[i]||b.horizon==1){a=(Board){0};phase[j]=CAP;}
#endif
  // History is irrelevant to the board evaluator and must not become reward.
  a.score=a.linesCleared=a.tetrises=0;
  live[j]=a;
 }
#if EXPECT
#if TEN
 tenTargets(death);
#else
 averagedTargets(death,reward);
#endif
#if HARD
 if(HARDGAP)for(int i=0;i<N;i++)if(buf[i].slot<Ordinary&&isHard(buf+i))keepHard(buf[i].b);
 weigh();
#endif
 return;
#endif
 for(int i=N-1;i>=0;i--){
  int left=buf[i].b.horizon-1;
  float y=reward[i]*.001f,p=!death[i];
  if(!death[i]&&left){
   int k=i+Streams;
   Board next=k<N?buf[k].b:live[(first+i)%Streams];
   toss();float v=forecast(next,left,&p)*.001f;
   if(k<N){
    assert(next.horizon==left);
    v=(1-TRACE)*v+TRACE*buf[k].y;
    p=(1-TRACE)*p+TRACE*buf[k].alive;
   }
   y+=v;
  }
  buf[i].y=y;buf[i].alive=p;
  assert(isfinite(y)&&p>=0&&p<=1);
 }
}
#ifndef LABELS
#define LABELS 0
#endif
#if LABELS
#include "labels.h"
#endif
static void train(void){
#if LABELS
 if(!label.n||label.self) // labels alone need no games
#endif
 collect();
 for(int epoch=0;epoch<EPOCHS;epoch++){
  for(int i=0;i<N;i++){
    int k=i+(int)(uniform(&shuffle)*(N-i));Example tmp=buf[i];buf[i]=buf[k];buf[k]=tmp;
  }
  for(int i=0;i<N;i+=MINI){
#if THREADS>1
   static Table dts[THREADS];static Net gs[THREADS];char flip[MINI];
   for(int j=0;j<MINI;j++)flip[j]=MIRROR&&uniform(&coins)<.5;
   EACH(part,THREADS,"omp for schedule(static,1)"){
    memset(dts+part,0,sizeof(Table));memset(gs+part,0,sizeof(Net));
    for(int j=part*MINI/THREADS;j<(part+1)*MINI/THREADS;j++){
     Example *e=buf+i+j;Cache c;Board b=flip[j]?flipped(e->b):e->b;SPOT(b)float y=evaluate(&b,&s.net,&online,&c);
     back(&c,y-e->y,e->alive,gs+part,dts+part,&b);
    }
   }
   for(int k=1;k<THREADS;k++){
    float *to=(float*)gs,*from=(float*)(gs+k);
_Pragma("omp for schedule(static)") for(int j=0;j<(int)(sizeof(Net)/4);j++)to[j]+=from[j];
    float *into=(float*)dts,*of=(float*)(dts+k);
_Pragma("omp for schedule(static)") for(int j=0;j<(int)(sizeof(Table)/4);j++)into[j]+=of[j];
   }DONE
   kernelGradient(gs,dts);update(gs);
#ifdef DROPOUT
   dropAt++;
#endif
   continue;
#endif
   Table dt={0};Net g={0};
#if SPREAD
   Head gs={0};
#endif
#if LABELS
   if(!label.n||label.self)
#endif
   for(int j=i;j<i+MINI;j++){
    Example *e=buf+j;Cache c;Board b=e->b;toss();if(MIRROR&&uniform(&coins)<.5)b=flipped(b);SPOT(b)
#if SIDE
    b=asked(b);
#endif
    float y=evaluate(&b,&s.net,&online,&c);
#if HARD
    backBoth(&c,e->weight*(y-e->y),e->weight*SURVIVAL*(1.f/(1.f+expf(-logit(&s.net,&c)))-e->alive),&g,&dt,&b);
#else
#if SPREAD
    backSpread(&c,e->spread,&gs);
#endif
    float d=y-e->y;
#if TEN // a lost board's logarithm can be far off
    d=d>1?1:d<-1?-1:d;
#endif
    back(&c,d,e->alive,&g,&dt,&b);
#endif
   }
#if LATEEACH
   teachLate(&g,&dt);
#endif
#if LABELS
   teachLabels(&g,&dt);
#endif
   kernelGradient(&g,&dt);update(&g);
#ifdef DROPOUT
   dropAt++;
#endif
#if SPREAD
   float rate=learningRate;learningRate*=HEADRATE;
   for(int j=0;j<=D;j++)for(int a=0;a<Atoms;a++)step(&spread.net.w[j][a],&spread.m.w[j][a],&spread.v.w[j][a],gs.w[j][a]);
   learningRate=rate;
#endif
  }
 }
 ema();
#if SPREAD
 for(int j=0;j<=D;j++)for(int a=0;a<Atoms;a++)spread.target.w[j][a]+=(FOLLOW)*(spread.net.w[j][a]-spread.target.w[j][a]);
#endif
}
static void init(unsigned seed){
 initTables();initBasis();
 donors.state=seed^0xa3cf7125u;coins.state=seed^0x5be1a96du;
#if SPREAD
 Pieces own={seed^0x2f6e2b15u};
 for(int j=0;j<D;j++)for(int a=0;a<Atoms;a++)spread.net.w[j][a]=spread.target.w[j][a]=.02f*(uniform(&own)-.5f);
#endif
 for(int i=0;i<Streams;i++)phase[i]=RESTART==2||!STAGGER?CAP:CAP-i*(CAP-MID)/Streams;
 Pieces gen={seed};shuffle.state=seed^0xd7b82ae1u;
 for(int i=0;i<Streams;i++)stream[i].state=seed+11111111u*(i+1);
#if SPATIAL || COLUMNS
 initNet(&s.net,&gen);
#else
 for(int j=0;j<H;j++){
  for(int k=0;k<10;k++)s.net.kernel[k][j]=.7*(uniform(&gen)-.5);
  for(int k=0;k<F;k++)s.net.dense[k][j]=.3*(uniform(&gen)-.5);
  s.net.out[j]=.1*(uniform(&gen)-.5);
 }
#endif
 s.target=s.net;build(&s.net,&online);build(&s.target,&slow);
}
