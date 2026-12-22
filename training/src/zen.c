#include "net.h"
enum {Streams=64, N=1000};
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
typedef struct {Board b; float y,alive;} Example;
static Example buf[N];
static Board live[Streams];
static Pieces stream[Streams],shuffle;
static Pieces donors;
static int cursor,phase[Streams];
static long long train_deaths,empty_visits;
static int points,quads,heights;
// EXPECT=1 averages each one-step backup over all seven next pieces instead of using the one drawn,
// about seven times the move choices per update. The trace carries those averaged corrections:
// target_i = E[backup_i] + 7/8 * (target_k - value_k), k the same slot's next decision.
#ifndef EXPECT
#define EXPECT 0
#endif
// WEAK=n (needs EXPECT=1) spoils a live board about once every n decisions, with one to three random
// landings that are never trained on. Play then continues normally from the spoiled board. The trace
// is cut there, so the decision before it learns from its own seven-piece backup and nothing later.
// SOFT=1 makes them plausible mistakes instead: the target network's best landing after adding Gumbel noise
// to each value, with one noise scale per spoiled board, log-uniform from 30 to 3,000 points. SOFT=2 is a
// control with no noise: the network's own best landings, still cut and still never trained on.
#ifndef WEAK
#define WEAK 0
#endif
#ifndef SOFT
#define SOFT 0
#endif
#if WEAK
#if !EXPECT
#error "WEAK needs EXPECT=1"
#endif
static int cut[N];static long long spoiled;static unsigned salt; // tests change salt to vary the landings, not when they happen
// Separate randomness, derived from the stream so that resuming needs no extra state.
static int spoil(Board *b,const Pieces *from,int left){
 Pieces r={from->state^0x3d91c4e7u};
 if(uniform(&r)*WEAK>=1)return 0;
 r.state^=salt;
 Board c=*b;
#if SOFT
 float scale=SOFT==2?0:30*powf(100,uniform(&r));
#endif
 for(int m=1+(int)(uniform(&r)*3);m;m--){
  Board a[MAXC];int n=choices(&c,nextPiece(&r),a),live=0;
  for(int i=0;i<n;i++)if(!a[i].finished)a[live++]=a[i];
  if(!live)return 0;
#if SOFT
  int best=0;float top=-INFINITY;
  for(int i=0;i<live;i++){
   float v=a[i].score-c.score+forecast(a[i],left,NULL)-scale*logf(-logf((uniform(&r)+1e-9f)*.999999f));
   if(v>top){best=i;top=v;}
  }
  c=a[best];
#else
  c=a[(int)(uniform(&r)*live)];
#endif
 }
 *b=c;spoiled++;return 1;
}
#endif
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
 for(int i=N-1;i>=0;i--){
  int left=buf[i].b.horizon-1,k=i+Streams;
  float p,y=expected(buf[i].b,&p);
  toss();V[i]=forecast(buf[i].b,left+1,&P[i])*.001f;
  int joined=!death[i]&&left&&k<N;
#if WEAK
  joined&=!cut[i];
#endif
  if(joined){y+=.875f*(buf[k].y-V[k]);p+=.875f*(buf[k].alive-P[k]);}
  buf[i].y=y;buf[i].alive=p<0?0:p>1?1:p;
  assert(isfinite(y));
 }
}
#endif
static void collect(void){
 points=quads=heights=0;
 int reward[N],death[N],first=cursor;
 for(int i=0;i<N;i++){
  int j=cursor;cursor=(cursor+1)%Streams;
  Board b=live[j];b.horizon=phase[j];
  empty_visits+=maxHeight(&b)==0;
  phase[j]=b.horizon==1?CAP:b.horizon-1;
  buf[i].b=b;
  Board a=move(b,nextPiece(&stream[j]),(ROLL?CAP:b.horizon)-1);
  reward[i]=a.score-b.score;death[i]=a.finished;
  points+=reward[i];quads+=reward[i]==1200;heights+=maxHeight(&b);
  if(a.finished){
   int donor=(int)(uniform(&donors)*(Streams-1));
   donor+=donor>=j;
   assert(donor!=j && donor<Streams && !live[donor].finished);
   a=live[donor];train_deaths++;
  }
#if WEAK
  cut[i]=spoil(&a,&stream[j],phase[j]);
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
    v=.125f*v+.875f*buf[k].y;
    p=.125f*p+.875f*buf[k].alive;
   }
   y+=v;
  }
  buf[i].y=y;buf[i].alive=p;
  assert(isfinite(y)&&p>=0&&p<=1);
 }
}
static void train(void){
 collect();
 for(int epoch=0;epoch<3;epoch++){
  for(int i=0;i<N;i++){
    int k=i+(int)(uniform(&shuffle)*(N-i));Example tmp=buf[i];buf[i]=buf[k];buf[k]=tmp;
  }
  for(int i=0;i<N;i+=100){
   Table dt={0};Net g={0};
   for(int j=i;j<i+100;j++){
    Example *e=buf+j;Cache c;Board b=e->b;toss();float y=evaluate(&b,&s.net,&online,&c);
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
 for(int i=0;i<Streams;i++)phase[i]=CAP-i*CAP/Streams;
 Pieces gen={seed};shuffle.state=seed^0xd7b82ae1u;
 for(int i=0;i<Streams;i++)stream[i].state=seed+11111111u*(i+1);
#if SPATIAL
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
