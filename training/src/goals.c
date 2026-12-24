/* Plays 100 pieces for n or more Tetrises, for every n. One network has ten outputs: the chance of at least k more Tetrises, k = 1 to
   10, for a player who plays for exactly that. With goal n and c made, the move is the one that is best for output n-c.
     goals init MODEL SEED STATE LOG            a first state from a points network of the same shape and CLOCK
     goals --resume STATE UPDATES               trains on to that many updates (for tools/carry.py; TRAIN_RATE in the environment)
     goals play FIRST GAMES LOOK GOAL MODEL     games of one goal. LOOK=n values the best n landings again by the mean over the next
       piece of the best reply (more settings: goalsearch.h). Time a move, while the goal is open, goes to stderr. A line a game: game,goal,made,won,exact, then the network's chance with 100, 90, ... 10 pieces to
       come, before the piece is seen (empty once the game is decided). exact: see below.
       PRUNED=1, with KNOWNI: while ten is still possible, three piece types that can't lead to it aren't dealt third from last, and
       none of those second from last. For goal 10 exact then counts the kinder
       ending: 12.25 times the plain chance with three or more pieces to come, 7 times with two (tests/kinder.c).
       BOARDS=file adds a record for each board before its piece: 20 x uint16 rows (row 0 the top, bit 0 the leftmost column), uint8
       pieces to come, made, final count, topped out, float32 goal, uint32 game. Games then go on: for one more
       Tetris once the goal is reached, and for the most that have an even chance, or one, once it's lost.
       TRACK=file adds 102 float32 a game: the chance of reaching the goal with 100, 99, ... 1 pieces to come, before the piece is seen
       (-1 once the game has been decided), then the pieces played until it was, and 1 for a hit. For tools/newgame.py.
       DEALS=file plays given pieces, a game a line, its first 97 letters from IOJLSZT, from line FIRST+1. The last three follow the rule.
       SHOW=1 plays on as BOARDS does and adds to each line: the pieces dealt, the final count, topped out, and with 10 pieces to
       come the Tetrises made and the chance of each final count or more, 1 to 10, each for a player who goes for it from there.
       HIDDEN=file plays on as BOARDS does and adds one board in five: uint32 game, uint8 left, made, goal, lost (the goal
       can't be reached any more), final count, how many outputs are the network's to say, 2 spare, then the D sums the outputs are taken from. For tools/ending_head.py.
       With STOP=1 games end once they're decided, and the final count is the one then.
     goals ask MODEL                            for boards on stdin (left, then 20 rows of 3 hex digits), the ten chances
   QUIT=n:PRICE in the environment, for init, training and play: a game may be given up for a new one, and only goal n matters. An output is
   then the chance less PRICE for every piece still played, or 0 if giving up is better. TRACK holds that value instead of the chance.
   Where the chance is known without the network, all the pieces left are charged. The goal of every 100-piece training game is n.
   TENPLAYER=file in the environment for play with goal 10, with KNOWNI and built with CACHES=2: src/ten.h's network plays until ten is
   lost, and the sums that HIDDEN keeps are its own until then. After that it's this network's game.
   TENTEACHER=file in the environment while training, with KNOWNI and built with CACHES=2: a network from src/ten.h's game sets the target of
   the output that needs every remaining cell, on boards where that is still possible: the mean over the pieces of its own best landing.
   KNOWNI=1 is the game whose last piece is an I and the player knows it. TEN_TABLE names tools/finishall.cpp's ten-piece table.
   Every decision teaches all ten outputs. Each target is the mean over the seven pieces of the chance after the landing that is best for
   that output. TRACE of the next decision's correction is added for the outputs whose best landing was the one played.
   Known without the network: goals that can't be reached by count, the last piece, and one Tetris to go that needs every cell. */
#include <time.h>
#include "net.h"
#ifndef KNOWNI
#define KNOWNI 0
#endif
#ifndef TRACE
#define TRACE .5f
#endif
#ifndef BATCH
#define BATCH 1000
#endif
#ifndef DECIDED // a goal this unlikely is given up in training for another one
#define DECIDED 1e-5f
#endif
// For tests of what the ten outputs cost each other. OWN: how much more the output for the game's own goal counts than another.
// ONLY=1: no other output counts. LOWEST to HIGHEST: the goals of 100-piece games, evenly; every game is then one of those, and ends when decided.
#ifndef OWN
#define OWN 1
#endif
#ifndef ONLY
#define ONLY 0
#endif
// EVENLY=1: plain cross-entropy. An error in a chance counts the same whether the goal is likely or not. With TENTEACHER the output it
// teaches keeps the other weight, as its chances are tiny, times TENWEIGHT (1) in the environment.
#ifndef EVENLY
#define EVENLY 0
#endif
// SOFTEN=x: between the two. Errors are divided by v(1-v) to the power x, v the chance: 0 is EVENLY=1, 1 is the old way.
#ifdef SOFTEN
#define WEIGH(w) powf(w,SOFTEN)
#else
#define WEIGH(w) (EVENLY?1:(w))
#endif
#ifndef LOWEST
#define LOWEST 0
#define HIGHEST 0
#endif
_Static_assert(SPATIAL&&!DEEP&&DELTA==2&&CAP==100&&SPREAD&&!TEN&&THREADS==1,"build with SPATIAL=1, DELTA=2, CAP=100 and SPREAD=1 (for the shared layers' extra gradient)");
enum {K=10,Streams=64,N=BATCH,Mini=100,Epochs=3};
typedef struct {float w[D+1][K];} Head;
static struct {Head net,target,m,v;} head;
#ifdef MASKED
static void masked(Net *g,Head *h);
#endif
// The exact table, as in ten.h: boards that need every cell for one more Tetris, the last piece a known I.
static uint64_t *tenKeys;static float *tenValues;static uint64_t tenMask;static int tenDepth;
static uint64_t tenHash(uint64_t k){k=(k^k>>31)*0x9e3779b97f4a7c15ull;return k^k>>29;}
static void tableSetup(void){
 FILE *f=fopen(getenv("TEN_TABLE")?getenv("TEN_TABLE"):"table10.bin","rb");assert(f);
 struct {uint64_t lo,hi;float plain,even;} e;uint64_t n,all=0,size=1<<20;
 while(fread(&n,8,1,f)==1){all+=n;assert(!fseek(f,(long)(n*sizeof e),SEEK_CUR));}
 while(size<2*all)size*=2;
 tenKeys=calloc(size,8);tenValues=calloc(size,4);assert(tenKeys&&tenValues);tenMask=size-1;rewind(f);
 while(fread(&n,8,1,f)==1){
  tenDepth++;
  for(uint64_t i=0;i<n;i++){
   assert(fread(&e,sizeof e,1,f)==1&&!e.hi&&!(e.lo>>40));uint64_t k=(uint64_t)tenDepth<<40;
   for(int y=0;y<4;y++)for(int x=0;x<10;x++)if(e.lo>>(10*y+x)&1)k|=1ull<<(10*y+9-x);
   uint64_t at=tenHash(k)&tenMask;while(tenKeys[at])at=(at+1)&tenMask;
   tenKeys[at]=k;tenValues[at]=e.plain;
  }
 }
 fclose(f);
}
static float tableChance(const Board *b,int n,int h){
 uint64_t k=(uint64_t)n<<40;for(int y=0;y<h;y++)k|=(uint64_t)b->rows[19-y]<<(10*y);
 for(uint64_t at=tenHash(k)&tenMask;tenKeys[at];at=(at+1)&tenMask)if(tenKeys[at]==k)return tenValues[at];
 return 0;
}
#define LASTODDS (KNOWNI?1.f:1/7.f) // of an I as the last piece
// Fills p for what is known and returns how many outputs, from the first, are the network's to say.
static int known(const Board *b,int n,float *p){
 memset(p,0,K*sizeof *p);if(b->finished||n<=0)return 0;
 int cells=0;for(int i=0;i<20;i++)cells+=__builtin_popcount(b->rows[i]);
 int most=(cells+4*n)/40;if(most>n)most=n;if(most>K)most=K;if(!most)return 0;
 if(n==1){
  Board a[MAXC];int m=choices(b,0,a);for(int j=0;j<m;j++)if(a[j].tetrises>b->tetrises){p[0]=LASTODDS;break;}
  return 0;
 }
 if(cells+4*n==40*most){ // every cell is needed for the last of them
  int h=maxHeight(b);if(h>4*most)return most-1;
  if(most==1&&n<=tenDepth){p[0]=LASTODDS*tableChance(b,n,h);return 0;}
 }
 return most;
}
static int quitGoal;static float price;
static void readQuit(void){const char *q=getenv("QUIT");if(q)assert(sscanf(q,"%d:%f",&quitGoal,&price)==2&&quitGoal>0&&quitGoal<=K&&price>=0&&price<1);}
static float squash(float z){return z>30?1:z<-30?0:1/(1+expf(-z));}
static void answers(const Head *h,const Cache *c,int most,float *p){
 float z[K];memcpy(z,h->w[D],sizeof z);mul(D,K,1,c->sum,(const float*)(h->w+0),z);
 for(int k=0;k<most;k++)p[k]=squash(z[k]);
}
static float *hiddenTo; // where the last hidden sums go, if anywhere
// The chances from a board with n pieces to come, by the playing network. Returns how many of them are the network's.
static int chances(const Board *b,int n,float *p){
 int most=known(b,n,p);if(price)for(int k=most;k<K;k++)p[k]=p[k]>price*n?p[k]-price*n:0;
 if(!most)return 0;
 Board x=*b;x.horizon=n;Cache c;cached(&x,&s.target,&c);if(hiddenTo)memcpy(hiddenTo,c.sum,sizeof c.sum);answers(&head.target,&c,most,p);return most;
}
// After landing a: the chance of k more counted from b, for k = 1 to K.
static void afterLanding(const Board *b,const Board *a,int n,float *q){
 float p[K];chances(a,n-1,p);
 if(a->tetrises>b->tetrises){q[0]=1;memcpy(q+1,p,(K-1)*sizeof *q);}else memcpy(q,p,K*sizeof *q);
}
#if CACHES>1
static Net tenNet;static Table tenTable;static int taught;
static float tenSays(const Board *b,int n){ // every cell is needed
 float p[K];int most=known(b,n,p),need=0;for(int i=0;i<20;i++)need+=__builtin_popcount(b->rows[i]);need=(need+4*n)/40;
 if(b->finished||!need)return 0;
 if(most<need)return p[need-1];
 Board x=*b;x.horizon=n;Cache c;cacheAt=1;float z=cached(&x,&tenNet,&c);cacheAt=0;if(hiddenTo)memcpy(hiddenTo,c.sum,sizeof c.sum);return expf((z<-8?-8:z>10?10:z)-10);
}
static void tenTeacher(const char *name){
 if(!name)return;
 assert(KNOWNI);FILE *f=fopen(name,"rb");assert(f&&fread(&tenNet,sizeof tenNet,1,f)==1&&fgetc(f)==EOF);fclose(f);cacheAt=1;build(&tenNet,&tenTable);tabulate(&tenNet,&tenTable);cacheAt=0;taught=1; // build only fills the tables of the playing network
 Board b={0};float first=tenSays(&b,CAP);fprintf(stderr,"the ten player gives an empty board %.4g%%\n",100*first);assert(first>1e-4&&first<1e-3);
}
#endif
typedef struct {Board b;int taught;int most,own;float y[K],v[K];} Example;
static Example buf[N];static Board live[Streams];static Pieces stream[Streams],shuffle,donors;
static int cursor,left[Streams],goal[Streams];static long long wins,games;
static void begin(int j){
 static const float less[K]={.3f,.2f,.14f,.1f,.08f,.06f,.05f,.04f,.02f,.01f}; // how far under the most possible the goal is
 live[j]=(Board){0};left[j]=uniform(&donors)<.5?CAP:10*(2+(int)(8*uniform(&donors)));
 double u=uniform(&donors);int d=0;while(d<K-1&&(u-=less[d])>0)d++;
 goal[j]=left[j]/10-d;if(quitGoal&&left[j]==CAP)goal[j]=quitGoal;if(goal[j]<1)goal[j]=1;games++;
 if(LOWEST){left[j]=CAP;goal[j]=LOWEST+(int)((HIGHEST-LOWEST+1)*uniform(&donors));}
}
static void newGoal(int j,const float *p){ // among those still open, else the likeliest
 int open[K],n=0;for(int k=0;k<K;k++)if(p[k]>.001f&&p[k]<.999f)open[n++]=k+1;
 goal[j]=n?open[(int)(uniform(&donors)*n)]:1;
}
#ifdef OPINION // strengths.c: the landing is picked with another network's opinion added, but its worth is still the chance
static void landed(const Board *b,const Board *a,int n,float *p,float *say);
#endif
static void collect(void){
 static int next[N],made[N],same[N][K];
 for(int i=0;i<N;i++){
  int j=cursor;cursor=(cursor+1)%Streams;Board b=live[j];int n=left[j],piece=nextPiece(&stream[j]);Example *e=buf+i;Board go=b;go.finished=1;int g=goal[j]-1;
  b.horizon=n;e->b=b;e->own=g;e->most=chances(&b,n,e->v);memset(e->y,0,sizeof e->y);memset(same[i],0,sizeof same[i]);
  int all=0;float ten=0;
#if CACHES>1
  if(taught&&e->most){int cells=4*n;for(int y=0;y<20;y++)cells+=__builtin_popcount(b.rows[y]);if(cells==40*e->most)all=1;}
#endif
  for(int q=0;q<7;q++){
   Board a[MAXC];float u[MAXC][K],top[K]={0};int m=choices(&b,q,a),of[K]={0};
#ifdef OPINION
   float say[K];for(int c=0;c<m;c++){float z[K];landed(&b,a+c,n,u[c],z);for(int k=0;k<K;k++)if(!c||z[k]>say[k]){say[k]=z[k];top[k]=u[c][k];of[k]=c;}}
#else
   for(int c=0;c<m;c++){afterLanding(&b,a+c,n,u[c]);for(int k=0;k<K;k++)if(u[c][k]>top[k]){top[k]=u[c][k];of[k]=c;}}
#endif
#if CACHES>1
   if(all){float best=0;for(int c=0;c<m;c++){int d=a[c].linesCleared-b.linesCleared,t=a[c].tetrises>b.tetrises;if(d&&!t)continue;float v=t&&e->most==1?1:tenSays(a+c,n-1);if(v>best)best=v;}ten+=best/7;}
#endif
   for(int k=0;k<K;k++)e->y[k]+=top[k]/7;
   if(q==piece&&m){int k0=g;while(k0>0&&top[k0]==0)k0--;int pick=of[k0];go=a[pick];for(int k=0;k<K;k++)same[i][k]=
#ifdef OPINION
    of[k]==pick;}
#else
    u[pick][k]>=top[k];}
#endif
  }
  if(price)for(int k=0;k<K;k++)e->y[k]=e->y[k]>price?e->y[k]-price:0;
  e->taught=all?e->most-1:-1;
  if(all){e->y[e->most-1]=ten;for(int k=e->most-1;k<K;k++)same[i][k]=0;}
  int t=go.tetrises>b.tetrises;made[i]=t;next[i]=0;goal[j]-=t;left[j]--;
  go.score=go.linesCleared=go.tetrises=0;live[j]=go;
  if(go.finished||left[j]<2){begin(j);continue;}
  float p[K];if(!chances(&go,left[j],p)){begin(j);continue;}
  if(LOWEST&&(goal[j]<1||p[goal[j]-1]<DECIDED)){wins+=goal[j]<1;begin(j);continue;}
  next[i]=1;
  if(goal[j]<1){wins++;newGoal(j,p);}else if(p[goal[j]-1]<DECIDED)newGoal(j,p);
 }
 for(int i=N-1;i>=0;i--){int k2=i+Streams;if(next[i]&&k2<N)for(int k=made[i];k<K;k++)if(same[i][k]){buf[i].y[k]+=TRACE*(buf[k2].y[k-made[i]]-buf[k2].v[k-made[i]]);if(price&&buf[i].y[k]<0)buf[i].y[k]=0;}}
}
static float loss,tenWeight=1;
static void train(void){
 collect();loss=0;
 for(int epoch=0;epoch<Epochs;epoch++){
  for(int i=0;i<N;i++){int k=i+(int)(uniform(&shuffle)*(N-i));Example t=buf[i];buf[i]=buf[k];buf[k]=t;}
  for(int i=0;i<N;i+=Mini){
   static Table dt;static Net g;static Head gh;memset(&dt,0,sizeof dt);memset(&g,0,sizeof g);memset(&gh,0,sizeof gh);
   for(int j=i;j<i+Mini;j++){
    Example *e=buf+j;if(!e->most)continue;
    Cache c;forward(&e->b,&s.net,&online,&c);float p[K],d[K]={0};answers(&head.net,&c,e->most,p);
    // Cross-entropy's gradient over the output's variance: errors count in proportion to how likely the goal is.
    for(int k=0;k<e->most;k++){float v=e->v[k],w=(v>1e-6f?v:1e-6f)*(1-v>.01f?1-v:.01f);d[k]=(p[k]-e->y[k])/(k==e->taught?w:WEIGH(w));d[k]=d[k]>5?5:d[k]<-5?-5:d[k];if(k==e->taught)d[k]*=tenWeight;if(k==e->own)d[k]*=OWN;else if(ONLY)d[k]=0;if(!epoch)loss+=fabsf(d[k])/N;}
    for(int k=0;k<K;k++)gh.w[D][k]+=d[k];
    for(int h=0;h<D;h++){float a=0;for(int k=0;k<K;k++){a+=d[k]*head.net.w[h][k];gh.w[h][k]+=d[k]*c.sum[h];}pull[h]=a;}
    backBoth(&c,0,0,&g,&dt,&e->b);
   }
   kernelGradient(&g,&dt);
#ifdef MASKED // tiny.c: some weights stay 0
   masked(&g,&gh);
#endif
   update(&g);
   for(int h=0;h<=D;h++)for(int k=0;k<K;k++)step(&head.net.w[h][k],&head.m.w[h][k],&head.v.w[h][k],gh.w[h][k]);
  }
 }
 ema();for(int h=0;h<=D;h++)for(int k=0;k<K;k++)head.target.w[h][k]+=(FOLLOW)*(head.net.w[h][k]-head.target.w[h][k]);
}
// The state begins with the learner and then the playing network, each as in the model file, and ends with the updates done.
#define EACH(f,x) (f(&(x),sizeof(x),1,h)==1)
#define STATE(f) (EACH(f,s.net)&&EACH(f,head.net)&&EACH(f,s.target)&&EACH(f,head.target)&&EACH(f,s.m)&&EACH(f,s.v)&&EACH(f,head.m)&&EACH(f,head.v)&&EACH(f,live)&&EACH(f,stream)&&EACH(f,shuffle)&&EACH(f,donors)&&EACH(f,left)&&EACH(f,goal)&&EACH(f,cursor)&&EACH(f,done))
static int done;
static void save(const char *name){FILE *h=fopen(name,"wb");assert(h&&STATE(fwrite));assert(!fclose(h));}
static void model(const char *name){
 FILE *h=fopen(name,"rb");assert(h&&EACH(fread,s.target)&&EACH(fread,head.target)&&fgetc(h)==EOF);fclose(h);
}
#include "goalsearch.h"
static float logOdds(float p){return p<=0?-INFINITY:p>=1?INFINITY:logf(p/(1-p));}
static float reply(const Board *b,int n,int k,int deeper){ // k more wanted
 float p[K];if(!k)return 1;if(b->finished)return 0;if(known(b,n,p)<k)return p[k-1]>price*n?p[k-1]-price*n:0;
 float sum=0;Favour f;favours(b,n,&f);
 for(int q=0;q<7;q++){
  Board a[MAXC];float w[MAXC];int m=candidates(b,q,&f,a);float top=0;for(int j=0;j<m;j++){float u[K];afterLanding(b,a+j,n,u);w[j]=u[k-1];if(w[j]>top)top=w[j];}
  if(deeper&&top>0&&top<1){
   float least=logOdds(top)-margin,best=-1;
   for(int c=0;c<replies&&c<m;c++){int i=0;for(int j=1;j<m;j++)if(w[j]>w[i])i=j;if(w[i]<0||(c&&logOdds(w[i])<least))break;w[i]=-1;float v=reply(a+i,n-1,k-(a[i].tetrises>b->tetrises),0);if(v>best)best=v;}
   top=best;
  }
  sum+=top;
 }
 sum/=7;return sum>price?sum-price:0;
}
// The chance of ten from a board that needs every cell for the last m, with few pieces to come.
static float toTen(const Board *b,int n,int m){
 if(b->finished)return 0;
 if(!m)return n==0;
 float p[K],sum=0;int most=known(b,n,p);if(most<m)return p[m-1];
 for(int q=0;q<7;q++){Board a[MAXC];int c=choices(b,q,a);float top=0;for(int j=0;j<c;j++){int lines=a[j].linesCleared-b->linesCleared;if(lines&&lines!=4)continue;float v=toTen(a+j,n-1,m-(lines==4));if(v>top)top=v;}sum+=top;}
 return sum/7;
}
static int dealPruned(const Board *b,int n,Pieces *r){ // n is 2 or 3
 int q=nextPiece(r),cells=0,m=K-b->tetrises,ok[7],in[7],works=0,count=0;for(int i=0;i<20;i++)cells+=__builtin_popcount(b->rows[i]);
 if(cells+4*n!=40*m)return q;
 for(int t=0;t<7;t++){Board a[MAXC];int c=choices(b,t,a);ok[t]=0;for(int j=0;j<c&&!ok[t];j++){int lines=a[j].linesCleared-b->linesCleared;if(!lines||lines==4)ok[t]=toTen(a+j,n-1,m-(lines==4))>0;}works+=ok[t];}
 if(!works)return q;
 int out=n==3?3:7-works;assert(out<=7-works);
 for(int t=0;t<7;t++)in[t]=1;
 while(out){int t=nextPiece(r);if(in[t]&&!ok[t]){in[t]=0;out--;}}
 for(int t=0;t<7;t++)count+=in[t];
 int k=(int)(uniform(r)*count);for(q=0;;q++)if(in[q]&&k--==0)return q;
}
static int playGames(int argc,char **argv){
 assert(argc==7);int first=atoi(argv[2]),count=atoi(argv[3]),look=atoi(argv[4]),want=atoi(argv[5]);assert(want>0&&want<=K);
 initTables();initBasis();tableSetup();model(argv[6]);build(&s.target,&slow);
 int tens=0;double spent=0;long long moves=0;searchSetup();
#if CACHES>1
 if(want==K&&getenv("TENPLAYER")){assert(!look);tenTeacher(getenv("TENPLAYER"));tens=1;}
#else
 assert(!getenv("TENPLAYER"));
#endif
 int pruned=getenv("PRUNED")&&atoi(getenv("PRUNED"));assert(!pruned||KNOWNI);
 FILE *boards=getenv("BOARDS")?fopen(getenv("BOARDS"),"wb"):0;typedef struct {uint16_t rows[20];uint8_t left,made,final,topped;float goal;uint32_t game;} Record;_Static_assert(sizeof(Record)==52,"");
 FILE *track=getenv("TRACK")?fopen(getenv("TRACK"),"wb"):0;
 FILE *deals=getenv("DEALS")?fopen(getenv("DEALS"),"r"):0;char line[200];assert(!getenv("DEALS")||deals);if(deals)for(int i=0;i<first;i++)assert(fgets(line,sizeof line,deals));
 FILE *hidden=getenv("HIDDEN")?fopen(getenv("HIDDEN"),"wb"):0;typedef struct {uint32_t game;uint8_t left,made,goal,over,final,open,spare[2];float h[D];} Hidden;
 int show=getenv("SHOW")&&atoi(getenv("SHOW")),on=boards||show||(hidden&&!getenv("STOP"));assert(!track||!on);
 printf("game,goal,made,won,exact");for(int h=CAP;h>0;h-=10)printf(",at%d",h);if(show){printf(",dealt,final,topped,made10");for(int k=1;k<=K;k++)printf(",p%d",k);}putchar('\n');
 for(int g=first;g<first+count;g++){
  if(deals)assert(fgets(line,sizeof line,deals)&&strspn(line,"IOJLSZT")>=CAP-3);
  char dealt[CAP+1]={0};float ten[K];int madeTen=-1;Pieces r={mix64(g+0x7e4ull)};Board b={0};float seen[11];for(int i=0;i<11;i++)seen[i]=-1;double exact=-1;int over=0,won=0,made=0;static Record kept[CAP];int records=0;static Hidden sums[CAP];int hiddens=0;float trail[CAP+2];for(int i=0;i<CAP;i++)trail[i]=-1;trail[CAP]=0;
  for(int h=CAP;h>0;h--){
   int k=want-b.tetrises;float p[K];Hidden *z=hidden&&h%5==g%5?sums+hiddens:0;if(z){*z=(Hidden){.game=g,.left=h,.made=b.tetrises,.goal=want,.over=over&&!won};hiddenTo=z->h;}
   int most=chances(&b,h,p);hiddenTo=0;int tenth=0;
#if CACHES>1
   if(tens&&!over){float own[D];hiddenTo=own;own[0]=NAN;if(most>=k)p[k-1]=tenSays(&b,h);hiddenTo=0;tenth=p[k-1]>0;if(z){if(!tenth)z->over=1;else if(own[0]==own[0])memcpy(z->h,own,sizeof own);}}
#endif
   if(z&&most){z->open=most;hiddens++;}
   if(boards){Record *z=kept+records++;for(int y=0;y<20;y++){z->rows[y]=0;for(int x=0;x<10;x++)z->rows[y]|=(b.rows[y]>>(9-x)&1)<<x;}z->left=h;z->made=b.tetrises;z->goal=want;z->game=g;}
   if(h==10){memcpy(ten,p,sizeof ten);madeTen=b.tetrises;}
   if(track)trail[CAP-h]=p[k-1];
   if(over){k=1;while(!won&&k<K&&p[k]>=.5f)k++;goto choose;}
   if(h%10==0)seen[h/10]=p[k-1];
   if(exact<0&&most<k)exact=p[k-1]*(pruned&&want==K?h>2?12.25:h>1?7:1:1); // from here the chance is known
   if(p[k-1]==0){if(!on)break;over=1;made=b.tetrises;k=1;while(k<K&&p[k]>=.5f)k++;}
   choose:;
   int q=pruned&&(h==2||h==3)?dealPruned(&b,h,&r):nextPiece(&r);if(KNOWNI&&h==1)q=0;
   if(deals&&h>3)q=(int)strcspn("IOJLSZT",(char[]){line[CAP-h],0});
   dealt[CAP-h]="IOJLSZT"[q];
   struct timespec t0,t1;clock_gettime(CLOCK_MONOTONIC,&t0);
   Board a[MAXC];float u[MAXC];int m=choices(&b,q,a),best=0;if(!m){b.finished=1;break;}
   land:
   for(int j=0;j<m;j++){
#if CACHES>1
    if(tenth){int d=a[j].linesCleared-b.linesCleared,t=a[j].tetrises>b.tetrises;u[j]=d&&!t?0:t&&k==1?1:tenSays(a+j,h-1);if(u[j]>u[best])best=j;continue;}
#endif
    float v[K];afterLanding(&b,a+j,h,v);u[j]=v[k-1];if(u[j]>u[best])best=j;
   }
   if(on&&!over&&u[best]==0){over=1;made=b.tetrises;tenth=0;k=1;while(k<K&&p[k]>=.5f)k++;goto land;} // this piece loses the goal
   if(look&&u[best]>0&&u[best]<1){
    float top=-1,least=logOdds(u[best])-margin;int pick=best,second=-1;
    if(margin<INFINITY){for(int j=0;j<m;j++)if(j!=best&&(second<0||u[j]>u[second]))second=j;}
    if(margin==INFINITY||(second>=0&&logOdds(u[second])>=least)) // else there's nothing to compare
    for(int c=0;c<look&&c<m;c++){int i=0;for(int j=1;j<m;j++)if(u[j]>u[i])i=j;if(u[i]<0||(c&&logOdds(u[i])<least))break;u[i]=-1;
     float v=reply(a+i,h-1,k-(a[i].tetrises>b.tetrises),replies>0);if(v>top){top=v;pick=i;}}
    best=pick;
   }
   if(!over){clock_gettime(CLOCK_MONOTONIC,&t1);spent+=t1.tv_sec-t0.tv_sec+1e-9*(t1.tv_nsec-t0.tv_nsec);moves++;}
   b=a[best];trail[CAP]=CAP-h+1;if(!over&&b.tetrises>=want){won=over=1;made=want;if(!on)break;}
   if(b.finished)break;
  }
  printf("%d,%d,%d,%d,%.7g",g,want,over?made:b.tetrises,won,exact<0?(double)won:exact);
  for(int i=10;i>0;i--){if(seen[i]<0)putchar(',');else printf(",%.5g",seen[i]);}
  if(show){printf(",%s,%d,%d,%d",dealt,b.tetrises,b.finished,madeTen);for(int k=1;k<=K;k++)printf(",%.5g",madeTen<0?0:k<=madeTen?1:ten[k-1-madeTen]);}
  putchar('\n');trail[CAP+1]=won;if(track)assert(fwrite(trail,sizeof trail,1,track)==1);
  for(int i=0;i<hiddens;i++){sums[i].final=b.tetrises;assert(fwrite(sums+i,sizeof(Hidden),1,hidden)==1);}
  if(boards)for(int i=0;i<records;i++){kept[i].final=b.tetrises;kept[i].topped=b.finished;assert(fwrite(kept+i,sizeof(Record),1,boards)==1);}
 }
 fprintf(stderr,"%lld moves, %.2f us each\n",moves,1e6*spent/moves);
 assert(!boards||!fclose(boards));assert(!hidden||!fclose(hidden));assert(!track||!fclose(track));
 return 0;
}
int main(int argc,char **argv){
 readQuit();if(argc>1&&!strcmp(argv[1],"play"))return playGames(argc,argv);
 if(argc>1&&!strcmp(argv[1],"ask")){
  assert(argc==3);initTables();initBasis();tableSetup();model(argv[2]);build(&s.target,&slow);int n;char hex[80];
  while(scanf("%d %79s",&n,hex)==2){
   Board b={0};assert(strlen(hex)==60&&n>0&&n<=CAP);for(int y=0;y<20;y++){unsigned v;assert(sscanf(hex+3*y,"%3x",&v)==1);for(int x=0;x<10;x++)if(v>>(9-x)&1)flip(&b,y,x);}
   float p[K];chances(&b,n,p);for(int k=0;k<K;k++)printf("%.6g%c",p[k],k<K-1?',':'\n');
  }
  return 0;
 }
 if(argc==6&&!strcmp(argv[1],"init")){
  initTables();initBasis();FILE *f=fopen(argv[2],"rb");assert(f&&fread(&s.net,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);
  // Its points, in Tetrises, less k-1/2, over a spread of about 0.6
  for(int h=0;h<=D;h++)for(int k=0;k<K;k++)head.net.w[h][k]=(s.net.out[h]/1.2f-(h==D?k+.5f:0))/.6f;
  s.target=s.net;head.target=head.net;uint32_t seed=strtoul(argv[3],0,10);shuffle.state=seed^0xd7b82ae1u;donors.state=seed^0xa3cf7125u;
  for(int j=0;j<Streams;j++){stream[j].state=seed+11111111u*(j+1);begin(j);}
  save(argv[4]);f=fopen(argv[5],"w");assert(f);fputs("update,seconds,games,wins,loss\n",f);fclose(f);
  return 0;
 }
 assert(argc==4&&!strcmp(argv[1],"--resume"));int end=atoi(argv[3]);initTables();initBasis();tableSetup();
#if CACHES>1
 tenTeacher(getenv("TENTEACHER"));if(getenv("TENWEIGHT"))tenWeight=strtof(getenv("TENWEIGHT"),0);
#else
 assert(!getenv("TENTEACHER"));
#endif
 FILE *h=fopen(argv[2],"rb");assert(h&&STATE(fread)&&fgetc(h)==EOF);fclose(h);assert(done<end);build(&s.net,&online);build(&s.target,&slow);
 FILE *log=fopen("training.csv","a");assert(log);struct timespec a,b;clock_gettime(CLOCK_MONOTONIC,&a);
 learningRate=getenv("TRAIN_RATE")?strtof(getenv("TRAIN_RATE"),0):baseRate;assert(learningRate>0);
 while(done<end){
  adamStep=done*(long)Epochs*(N/Mini);train();done++;
  if(done%10==0){clock_gettime(CLOCK_MONOTONIC,&b);fprintf(log,"%d,%.1f,%lld,%lld,%.4f\n",done,b.tv_sec-a.tv_sec+1e-9*(b.tv_nsec-a.tv_nsec),games,wins,loss);games=wins=0;}
 }
 fclose(log);char name[40];sprintf(name,"model-%d.bin",done);h=fopen(name,"wb");assert(h&&EACH(fwrite,s.target)&&EACH(fwrite,head.target));assert(!fclose(h));save("state.bin");
}
