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
enum {Streams=STREAMS, N=BATCH};
_Static_assert(N%MINI==0&&N>Streams,"BATCH must be a multiple of MINI and exceed STREAMS");
#ifndef EXPECT
#define EXPECT 0
#endif
// With THREADS=n, a minibatch's gradient is the sum of n parts, so results depend on n but not on how many threads
// run (OMP_NUM_THREADS up to n) or on their timing. Moves and targets are the same as with one thread.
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
// The network's value of a board, leaving the orientation it used in *b and *c.
static float evaluate(Board *b,const Net *net,const Table *table,Cache *c){
#if SYM==4
 toss();
#endif
 if(turned)*b=flipped(*b);
#if DELTA==2
 if(net==&s.target)return cached(b,net,c);
#endif
 float v=forward(b,net,table,c);
#if SYM==2
 Board m=flipped(*b);Cache d;float w=forward(&m,net,table,&d);
 if(w>v){v=w;*b=m;*c=d;}
#endif
 return v;
}
static float forecast(Board b,int n,float *survive){
 if(b.finished || !n){
  if(survive)*survive=!b.finished;
  return 0;
 }
 b.horizon=n;
 Cache c;
 float pred=evaluate(&b,&s.target,&slow,&c);
 if(survive)*survive=probability(&s.target,&c);
 assert(isfinite(pred));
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
static Board move(Board b,int piece,int future){
 Board cand[MAXC];int n=choices(&b,piece,cand),best=0;
 if(!n){b.finished=1;return b;}
 float top=-INFINITY;toss();
#if DELTA==1
 Base base;Cache scratch;
 if(future){b.horizon=future;prepare(&b,&s.target,&slow,&base,&scratch);}
#endif
 for(int i=0;i<n;i++){
#if DELTA==1
  float v=cand[i].score-b.score+(future?1000*nearby(&base,cand+i,&s.target,&slow):0);
#else
  float v=cand[i].score-b.score+forecast(cand[i],future,NULL);
#endif
  if(v>top){best=i;top=v;}
 }
 return cand[best];
}
typedef struct {Board b; float y,alive,weight;} Example; // weight: only both.c uses it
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
static float expected(Board b,float *alive){
 int left=b.horizon-1;float sum=0,live=0;
 for(int q=0;q<7;q++){
  Board a=move(b,q,(ROLL?CAP:b.horizon)-1);
  float p=!a.finished,v=0;
  if(!a.finished&&left){toss();v=forecast(a,left,&p);}
  sum+=a.score-b.score+v;live+=p;
 }
 *alive=live/7;return sum*.001f/7;
}
static void averagedTargets(const int *death){
 static float V[N],P[N];
#if THREADS>1
 static float Y[N],Q[N];
 EACH(i,N,"omp for schedule(dynamic,8)"){Y[i]=expected(buf[i].b,Q+i);V[i]=forecast(buf[i].b,buf[i].b.horizon,P+i)*.001f;}DONE
#endif
 for(int i=N-1;i>=0;i--){
  int left=buf[i].b.horizon-1,k=i+Streams;
#if THREADS>1
  float p=Q[i],y=Y[i];
#else
  float p,y=expected(buf[i].b,&p);
  toss();V[i]=forecast(buf[i].b,left+1,&P[i])*.001f;
#endif
  if(!death[i]&&left&&k<N){y+=TRACE*(buf[k].y-V[k]);p+=TRACE*(buf[k].alive-P[k]);}
  buf[i].y=y;buf[i].alive=p<0?0:p>1?1:p;
  assert(isfinite(y));
 }
}
#endif
static void collect(void){
 points=quads=heights=0;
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
  phase[j]=b.horizon==1?CAP:b.horizon-1;
  buf[i].b=b;
#if THREADS>1
  Board a=moved[j];
#else
  Board a=move(b,nextPiece(&stream[j]),(ROLL?CAP:b.horizon)-1);
#endif
  reward[i]=a.score-b.score;death[i]=a.finished;
  points+=reward[i];quads+=reward[i]==1200;heights+=maxHeight(&b);
  if(a.finished){
#if RESTART
   a=(Board){0};
#else
   int donor=(int)(uniform(&donors)*(Streams-1));
   donor+=donor>=j;
   assert(donor!=j && donor<Streams && !live[donor].finished);
   a=live[donor];
#endif
   train_deaths++;
  }
#if RESTART==2
  if(death[i]||b.horizon==1){a=(Board){0};phase[j]=CAP;}
#endif
  // History is irrelevant to the board evaluator and must not become reward.
  a.score=a.linesCleared=a.tetrises=0;
  live[j]=a;
 }
#if EXPECT
 averagedTargets(death);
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
static void train(void){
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
     Example *e=buf+i+j;Cache c;Board b=flip[j]?flipped(e->b):e->b;float y=evaluate(&b,&s.net,&online,&c);
     back(&c,y-e->y,e->alive,gs+part,dts+part,&b);
    }
   }
   for(int k=1;k<THREADS;k++){
    float *to=(float*)gs,*from=(float*)(gs+k);
_Pragma("omp for schedule(static)") for(int j=0;j<(int)(sizeof(Net)/4);j++)to[j]+=from[j];
    float *into=(float*)dts,*of=(float*)(dts+k);
_Pragma("omp for schedule(static)") for(int j=0;j<(int)(sizeof(Table)/4);j++)into[j]+=of[j];
   }DONE
   kernelGradient(gs,dts);update(gs);continue;
#endif
   Table dt={0};Net g={0};
   for(int j=i;j<i+MINI;j++){
    Example *e=buf+j;Cache c;Board b=e->b;toss();if(MIRROR&&uniform(&coins)<.5)b=flipped(b);float y=evaluate(&b,&s.net,&online,&c);
    back(&c,y-e->y,e->alive,&g,&dt,&b);
   }
   kernelGradient(&g,&dt);update(&g);
  }
 }
 ema();
}
static void init(unsigned seed){
 initTables();initBasis();
 donors.state=seed^0xa3cf7125u;coins.state=seed^0x5be1a96du;
 for(int i=0;i<Streams;i++)phase[i]=RESTART==2?CAP:CAP-i*CAP/Streams;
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
