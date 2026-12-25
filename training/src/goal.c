/* Playing to win at 130 lines. More Tetrises wins. If they are equal, the last one in fewer pieces wins, and if that is
   equal too it's a draw. The aim underneath is a need: to make at least so many Tetrises more. Built with TETRIS_ONLY=1, so
   a score is 1200 a Tetris.

   goal train POINTS RECORDS SEED UPDATES       fit a network to the chance of reaching a need, by self-play. FROM=NET carries on from one.
                                                LINED=1 also shows it the lines left
   goal reach POINTS RECORDS NET FIRST N NEED... games from empty, NET against playing for Tetrises on the same pieces
   goal match POINTS RECORDS NET TOTAL STARTS FIRST N     two players, NET against playing for Tetrises, from uneven starts
                                                RIVAL or SEARCH_RIVAL is the rival's network, the second with the search of searcher.c.
                                                RIVAL_NES=1 lets it play for points by the NES rule.
                                                SEARCH_MINE=5,3 looks two ahead for this side,
                                                SEARCH_MINE=adaptive up to three at MINE_PRICE
                                                MINE_ADAPT and MINE_PRUNER give it its own table and pruner
                                                FAVOUR=0,1 is each side's favour, this side first: see deal(). LUCK=1 works with it
                                                BIAS=1 also takes POINTS' average miss on RECORDS into account
                                                RIVAL_COMMAND is a shell command that plays the rival instead: a `goal serve`, of any build
   goal serve POINTS RECORDS NET TOTAL          a player for another process's RIVAL_COMMAND, with SEARCH_MINE and so on as above
   goal split POINTS RECORDS NET TOTAL STARTS FIRST N     where the edge over a copy of the rival arises: see split()
   goal solo POINTS RECORDS - TOTAL STARTS FIRST N        the rival's games alone
   goal compare POINTS RECORDS NET TOTAL POSITIONS N      the landing on one board when ahead and when behind
   goal check POINTS RECORDS TOTAL POSITIONS N            the forecast, to compare with total.py

   POINTS is a row-and-column network that plays for Tetrises, with a clock of 340 pieces. It stays as it is.
   RECORDS are positions from total.c, where games begin. NET is a file from `train`, - for playing for Tetrises, or 0 for
   C = 0. TOTAL is a forecast from total.py export: the chance of each number of Tetrises still to come. - for none: the chances
   are then P's own, by the rule below with C = 0.

   The log odds of reaching the need are 1.7 (P - need) / S + C. P is the points network's forecast of the Tetrises still to
   come and S how far such forecasts miss, by the clock, measured on RECORDS. As scores are whole Tetrises, the need counts
   from half a Tetris below. The clock counts pieces, so clearing a line doesn't move it: with S by lines left, a player who
   is behind would keep its lines for the sake of a wide S. C is the network trained here. It begins as a copy of the points
   network with an output of zero, so that at first every landing ranks as it does for points, and it learns what that
   leaves out: which boards give an even or an uneven score, and what playing for the need changes. It is told how far the
   need lies from P, in S. Its target is the chance after the best landing for each of the seven next pieces, with the need
   less what was scored, and the trace is zen.c's. A game ends when the need is met or can't be.

   In a match both players have a board of their own and the same pieces, and play until 130 lines are cleared or the stack
   is too high. TOTAL gives the chance of each final count for the rival, and with it what each final count is worth to me.
   When the counts end equal and only one side has scored since, that side has lost the tie. When both have, it counts half. */
#define CACHES 5 // 0 the trained network, 1 the points network, 2 the forecast, 3 a second trained network, 4 the rival
#include "net.h"
#include <time.h>
#include "budget.h"
#include <stddef.h>
_Static_assert(TETRIS_ONLY==1&&SPATIAL&&DELTA==2&&CAP==340&&WIDTH==16,"build with make goal");
typedef struct {uint32_t game;uint16_t rows[20];uint8_t lines,damaged,topped,slips;int32_t points;uint32_t piece;} Record;
enum {Gap=11,K=Gap+18,Streams=64,N=1000}; // K: what C is told, the need's distance and then the lines left
typedef struct {float cond[K][D];} Told; // their share of the hidden layer
static struct {Told net,target,m,v;} told;static int lined; // lined: C is shown the lines left. LINED=1 in training starts them at zero
static void readRest(FILE *f,Told *t){ // the end of a network's file. The first ones weren't shown the lines
 memset(t,0,sizeof *t);size_t n=fread(t,sizeof(float)*D,K,f);assert((n==K||n==Gap)&&fgetc(f)==EOF);if(n==K)lined=1;
}
static Net second;static Told secondTold;static Table secondTable;static int pair; // pair: C is the average of two networks
static Net points,rivalNet;static Table rivalTable;static int rivals; // rivals: the rival has a points network of its own, RIVAL in the environment
static Table pointsTable;static float spread[CAP+1];
static float bias[CAP+1];static int wide,narrow; // see openPoints and SEARCH_MINE
static Record *pool;static long pooled;static Pieces dice;
static int most(int lines){return 1200*((lines+3)/4);}
static Board boardOf(const uint16_t *rows){Board b={0};memcpy(b.rows,rows,sizeof b.rows);for(int i=0;i<20;i++)for(int j=0;j<10;j++)b.cols[j]|=(uint32_t)(rows[i]>>(9-j)&1)<<(19-i);return b;}
/* The clock is in pieces: four cells each, ten a line, and about 60 cells left on the board at the end. Counting the board's
   cells matters: without them clearing a line would seem to cost time and stacking would seem free. */
static int piecesLeft(const Board *b,int lines){int cells=10*lines+60;for(int i=0;i<20;i++)cells-=__builtin_popcount(b->rows[i]);int n=cells/4;return n<1?1:n>CAP?CAP:n;}
static float forecast(Board *b,int lines){b->horizon=piecesLeft(b,lines);Cache c;cacheAt=1;float v=cached(b,&points,&c);cacheAt=0;return 1000*v;}
static void tell(float gap,float *k){gap=gap<-4?-4:gap>4?4:gap;for(int i=0;i<Gap-1;i++){float d=(gap+4.5f-i)/1.f;k[i]=expf(-d*d);}k[Gap-1]=0;}
static void tellLines(int l,float *k){for(int j=0;j<14;j++){float d=j-13*log1pf(l)/log1pf(130);k[j]=expf(-.5f*d*d);}for(int j=0;j<4;j++)k[14+j]=l%4==j;} // as LINESLEFT in net.h
static float odds(float gap){float x=-1.7f*gap;return x<-12?-12:x>12?12:x;}
static float sigmoid(float x){return 1/(1+expf(-x));}
// The chance that board b, with these lines to go, still scores `need`. expect is the points network's forecast.
static int within=130; // WITHIN in the environment: C is used once this few lines are left
static float skip=.001f; // SKIP in the environment: C is left out where it can hardly matter, the need's weight times p (1 - p) being below this
static float apart=.7f; // APART in the environment: how close, in S. 0: every need
static float trust=1; // TRUST in the environment: how much of C to use when playing
static int trained=1; // 0: C = 0, -1: play for points
static void hiddenSums(const Board *b,const Net *net,const float *clock,float *x){ // as cached() in spatial.h, but added to x
#if SWIFTVALUE>1
 float *k=clockShare[cacheAt][b->horizon];
 if(!clockKnown[cacheAt][b->horizon]){clockKnown[cacheAt][b->horizon]=1;memset(k,0,sizeof clockShare[0][0]);mul(16,D,1,clock,(const float*)(net->dense+Spatial),k);}
 value_Small *v=small+cacheAt;int16_t h[D] __attribute__((aligned(64)));value_sums(v,b->cols,b->rows,h);
 for(int j=0;j<D;j++)x[j]+=k[j]+v->middle[j]+v->back[j]*h[j];
 return;
#endif
 mul(16,D,1,clock,(const float*)(net->dense+Spatial),x);
 for(int y=0;y<18;y++){const float *t=rowShare(b,net,y);
#pragma omp simd
  for(int j=0;j<D;j++)x[j]+=t[j];}
 for(int y=0;y<Columns;y++){const float *t=colShare(b,net,y);
#pragma omp simd
  for(int j=0;j<D;j++)x[j]+=t[j];}
}
enum {Most=36,Made=4,Unit=1200}; // Made: how many Tetrises a search may make before its last board
/* When playing, the need's share of the hidden layer comes from a table by the gap, 128 steps to one S. */
enum {Fine=128};static float share1[8*Fine+1][D],share2[8*Fine+1][D],line1[131][D],line2[131][D];static int shared;
static void tellAll(void){float k[K];memset(share1,0,sizeof share1);memset(share2,0,sizeof share2);for(int i=0;i<=8*Fine;i++){tell(i/(float)Fine-4,k);mul(Gap,D,1,k,(const float*)told.target.cond,share1[i]);mul(Gap,D,1,k,(const float*)secondTold.cond,share2[i]);}
 memset(line1,0,sizeof line1);memset(line2,0,sizeof line2);for(int l=0;lined&&l<=130;l++){tellLines(l,k);mul(K-Gap,D,1,k,told.target.cond[Gap],line1[l]);mul(K-Gap,D,1,k,secondTold.cond[Gap],line2[l]);}
shared=1;}
/* The average of w[n] times the chance of n or more Tetrises to come. */
static float finished(const Net *net,const float *x,Cache *c){
#if SWIFTVALUE
 if(shared){__m512 a[D/16];for(int j=0;j<D/16;j++)a[j]=_mm512_loadu_ps(x+16*j);finishSwift(net,a,c);return logit(net,c);} // with the copy of the weights in cacheAt
#endif
 finish(net,x,c);return logit(net,c);
}
static float correction(const float *sum,const float *sum2,float gap){
 float x[D],k[K];Cache c;int at=0;if(shared)at=(int)lrintf(((gap<-4?-4:gap>4?4:gap)+4)*Fine);
 if(shared)for(int j=0;j<D;j++)x[j]=sum[j]+share1[at][j];else{memcpy(x,sum,sizeof x);tell(gap,k);mul(Gap,D,1,k,(const float*)told.target.cond,x);}
 float extra=finished(&s.target,x,&c);
 if(pair){for(int j=0;j<D;j++)x[j]=sum2[j]+share2[at][j];cacheAt=3;extra=(extra+finished(&second,x,&c))/2;cacheAt=0;}
 return trust*extra;
}
static float reachAll(Board *b,int lines,const float *w,float expect){
 float sum[D]={0},sum2[D]={0},total=w[0];int most=b->finished||lines<=0?0:(lines+3)/4,need[Most],m=0;float gaps[Most],extra[Most];
 for(int n=1;n<=most&&n<Most;n++){
  if(!w[n])continue;
  float gap=(n*Unit-Unit/2-expect)/spread[b->horizon],plain=sigmoid(odds(gap));
  if(trained<1||lines>within||fabsf(w[n])*plain*(1-plain)<skip){total+=w[n]*plain;continue;}
  gaps[m]=gap;need[m++]=n;
 }
 if(!m)return total;
 hiddenSums(b,&s.target,basis[b->horizon],sum);if(pair){cacheAt=3;hiddenSums(b,&second,basis[b->horizon],sum2);cacheAt=0;}
 if(lined){
  if(!shared){float k[K-Gap];tellLines(lines,k);mul(K-Gap,D,1,k,told.target.cond[Gap],sum);}
  else for(int j=0;j<D;j++){sum[j]+=line1[lines][j];sum2[j]+=line2[lines][j];}
 }
 // When playing, C is worked out for every second need where needs lie close together, and drawn straight between them.
 int stride=shared&&Unit<spread[b->horizon]*apart?2:1;
 for(int i=0;i<m;i+=stride)extra[i]=correction(sum,sum2,gaps[i]);
 if(stride==2){if(m%2==0)extra[m-1]=correction(sum,sum2,gaps[m-1]);for(int i=1;i<m-1;i+=2)extra[i]=extra[i-1]+(extra[i+1]-extra[i-1])*(gaps[i]-gaps[i-1])/(gaps[i+1]-gaps[i-1]);}
 for(int i=0;i<m;i++)total+=w[need[i]]*sigmoid(odds(gaps[i])+extra[i]);
 return total;
}
static void only(int n,float *w){memset(w,0,Most*sizeof *w);if(n<Most)w[n<0?0:n]=1;}
static float reach(Board *b,int lines,int n,float expect){float w[Most];only(n,w);return reachAll(b,lines,w,expect);}
#ifndef TIE // what a point is worth beside the chance, for when the chances are all alike
#define TIE 3e-7f
#endif
/* The best of n landings from b. w[k] weighs the needs once k Tetrises are made. mean: the best by points alone. */
static int choose(const Board *b,int end,const float (*w)[Most],Board *c,int n,float *chance,int *mean){
 int best=-1;float top=-INFINITY,most=-INFINITY;*mean=-1;*chance=0;
 for(int i=0;i<n;i++){
  int lines=end-c[i].linesCleared,got=c[i].score-b->score;float e=c[i].finished||lines<=0?0:forecast(c+i,lines)+(trained<0?0:bias[c[i].horizon]),p=0;
  if(trained>=0)p=reachAll(c+i,lines,w[got/Unit],e);
  float u=trained<0?got+e:p+TIE*(got+e);
  if(u>top){top=u;best=i;*chance=p;}if(got+e>most){most=got+e;*mean=i;}
 }
 return best;
}
typedef struct {Board b;int end,need;} Game; // need: in Tetrises
static int over(const Game *g){return g->b.finished||g->b.linesCleared>=g->end||g->need<=0||g->need*Unit>most(g->end-g->b.linesCleared);}
static long moves,changed;
static Game step1(const Game *g,int piece,float *chance){ // the best landing, and its chance
 Board c[MAXC];Game a=*g;float w[2][Most];only(g->need,w[0]);only(g->need-1,w[1]);int safe,best=choose(&g->b,g->end,w,c,choices(&g->b,piece,c),chance,&safe);
 if(best<0){a.b.finished=1;return a;}
 moves++;changed+=best!=safe;a.need-=(c[best].score-g->b.score)/Unit;a.b=c[best];return a;
}
static void openPoints(const char *net,const char *records){
 initTables();initBasis();FILE *f=fopen(net,"rb");assert(f&&fread(&points,sizeof points,1,f)==1&&fgetc(f)==EOF);fclose(f);
 build(&points,&pointsTable);cacheAt=1;tabulate(&points,&pointsTable);cacheAt=0;
 f=fopen(records,"rb");assert(f&&!fseek(f,0,SEEK_END));pooled=ftell(f)/sizeof(Record);rewind(f);pool=malloc(pooled*sizeof(Record));assert(pool&&fread(pool,sizeof(Record),pooled,f)==(size_t)pooled);fclose(f);
 static double sum[CAP+1],mean[CAP+1],count[CAP+1];
 for(long i=0;i<pooled;i+=1+pooled/300000){Board b=boardOf(pool[i].rows);double d=pool[i].points-forecast(&b,pool[i].lines);sum[b.horizon]+=d*d;mean[b.horizon]+=d;count[b.horizon]++;}
 for(int n=1;n<=CAP;n++){double a=0,m=0,w=0;for(int k=n-n/8-2<1?1:n-n/8-2;k<=n+n/8+2&&k<=CAP;k++){a+=sum[k];m+=mean[k];w+=count[k];}assert(w>50);m/=w;bias[n]=getenv("BIAS")?m:0;spread[n]=sqrt(a/w-bias[n]*bias[n]);}
}
// ---------------- training ----------------
typedef struct {Board b;float known[K],odds,y;} Example;
static Game live[Streams];static Pieces rng[Streams];static Example buf[N];static int cursor;static double loss,ended,met,hoped;
static void begin(int j){
 Game g;do{
  Record *r=pool+(long)(uniform(&dice)*pooled);if(uniform(&dice)<.1)g=(Game){.end=130};else g=(Game){boardOf(r->rows),r->lines,0};
  float p=forecast(&g.b,g.end);g.need=(int)floorf((p+spread[g.b.horizon]*(5*uniform(&dice)-2.5f))/Unit+.5f);
 }while(over(&g));
 live[j]=g;rng[j].state=(uint32_t)(uniform(&dice)*4294967296.);hoped+=reach(&g.b,g.end,g.need,forecast(&g.b,g.end));
}
#ifndef TRACE
#define TRACE .875f
#endif
static void collect(void){
 static float V[N];static int last[N];
 for(int i=0;i<N;i++){
  int j=cursor;cursor=(cursor+1)%Streams;Game g=live[j],next=g;Example *e=buf+i;int lines=g.end-g.b.linesCleared;float p=forecast(&g.b,lines),gap=(g.need*Unit-Unit/2-p)/spread[g.b.horizon];
  e->b=g.b;e->odds=odds(gap);tell(gap,e->known);if(lined)tellLines(lines,e->known+Gap);else memset(e->known+Gap,0,(K-Gap)*sizeof(float));V[i]=reach(&g.b,lines,g.need,p);e->y=0;int drawn=nextPiece(rng+j);
  for(int q=0;q<7;q++){float r;Game a=step1(&g,q,&r);e->y+=r/7;if(q==drawn)next=a;}
  last[i]=over(&next);live[j]=next;if(last[i]){ended++;met+=next.need<=0;begin(j);}
 }
 for(int i=N-1;i>=0;i--)if(!last[i]&&i+Streams<N)buf[i].y+=TRACE*(buf[i+Streams].y-V[i+Streams]);
}
static void fit(void){
 for(int epoch=0;epoch<3;epoch++){
  for(int i=0;i<N;i++){int k=i+(int)(uniform(&dice)*(N-i));Example t=buf[i];buf[i]=buf[k];buf[k]=t;}
  for(int i=0;i<N;i+=100){
   static Table dt;static Net g;static Told q;memset(&dt,0,sizeof dt);memset(&g,0,sizeof g);memset(&q,0,sizeof q);
   for(int j=i;j<i+100;j++){
    Example *e=buf+j;Cache c;Base z;float dh[D];prepare(&e->b,&s.net,&online,&z,&c);mul(K,D,1,e->known,(const float*)told.net.cond,z.h);finish(&s.net,z.h,&c);
    float f=sigmoid(e->odds+logit(&s.net,&c))-e->y;if(!epoch)loss+=f*f;
    for(int a=0;a<D;a++){dh[a]=f*s.net.win[a];g.win[a]+=f*c.sum[a];}g.win[D]+=f;
    backSum(&c,dh,&g,&dt,&e->b);for(int a=0;a<K;a++)for(int b=0;b<D;b++)q.cond[a][b]+=e->known[a]*dh[b];
   }
   kernelGradient(&g,&dt);update(&g);
   for(int j=0;j<K*D;j++)step((float*)&told.net+j,(float*)&told.m+j,(float*)&told.v+j,((float*)&q)[j]);
  }
 }
 ema();for(int j=0;j<K*D;j++){float *x=(float*)&told.target+j;*x+=FOLLOW*(((float*)&told.net)[j]-*x);}
}
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+1e-9*t.tv_nsec;}
/* What is saved is an average of the target network over about the last tenth of the updates. */
static Net meanNet;static Told meanTold;
static void average(long u,long updates){float a=1.f/(u<updates/10+1?u:updates/10+1);float *x=(float*)&meanNet,*y=(float*)&s.target;
 for(int i=0;i<(int)(sizeof(Net)/4);i++)x[i]+=a*(y[i]-x[i]);x=(float*)&meanTold;y=(float*)&told.target;for(int i=0;i<K*D;i++)x[i]+=a*(y[i]-x[i]);}
static void save(const char *path){char tmp[200];sprintf(tmp,"%s.tmp",path);FILE *f=fopen(tmp,"wb");assert(f&&fwrite(&meanNet,sizeof(Net),1,f)==1&&fwrite(&meanTold,sizeof(float)*D,lined?K:Gap,f)==(size_t)(lined?K:Gap)&&!fclose(f)&&!rename(tmp,path));}
static void train(unsigned seed,long updates){
 dice.state=seed*2654435761u;s.net=points;memset(s.net.win,0,sizeof s.net.win);s.target=s.net;build(&s.net,&online);build(&s.target,&slow);
 if(getenv("FROM")){FILE *f=fopen(getenv("FROM"),"rb");assert(f&&fread(&s.net,sizeof(Net),1,f)==1);readRest(f,&told.net);fclose(f);s.target=s.net;told.target=told.net;build(&s.net,&online);build(&s.target,&slow);} // carry on from a trained correction
 if(getenv("LINED"))lined=1;
 for(int i=0;i<Streams;i++)begin(i);
 char name[80];sprintf(name,"goal-%u.csv",seed);FILE *log=fopen(name,"w");assert(log);fprintf(log,"update,seconds,games,met,expected_at_start,error,changed_pct\n");double start=now();
 for(long u=1;u<=updates;u++){
  double left=1-(u-1.)/updates;learningRate=baseRate*(left>.25?1:.03+.97*left/.25);collect();fit();average(u,updates);
  if(u%50==0){fprintf(log,"%ld,%.0f,%.0f,%.4f,%.4f,%.4f,%.2f\n",u,now()-start,ended,met/ended,hoped/ended,sqrt(loss/N/50),100.*changed/moves);fflush(log);ended=met=hoped=loss=0;moves=changed=0;}
  if(u%500==0||u==updates){sprintf(name,"goal-%u.bin",seed);save(name);}
 }
}
// ---------------- matches ----------------
enum {B=34};
static float bands[D+1][B],forecastClock[131][16];static Net forecaster;static Table forecasterTable;
static int formula; // TOTAL is -
static void openTotal(const char *path){
 if(!strcmp(path,"-")){formula=1;return;}
 float bias[D],w[D+1][B];FILE *f=fopen(path,"rb");assert(f);
#define READ(x) assert(fread(x,sizeof(x),1,f)==1)
 READ(forecaster.kernel);READ(forecaster.rows);READ(forecaster.cols);READ(forecaster.dense);READ(forecaster.residual);READ(bias);READ(w);assert(fgetc(f)==EOF);fclose(f);
 for(int i=0;i<=D;i++)memcpy(bands[i],w[i],sizeof bands[i]);
 for(int n=0;n<=130;n++){ // total.py's clock, with the hidden layer's bias in the input that is always 1
  for(int j=0;j<10;j++){double d=(log1p(n)-j*log(131)/9)/.5;forecastClock[n][j]=exp(-d*d);}
  forecastClock[n][10]=n/130.f;forecastClock[n][11]=1;for(int j=0;j<4;j++)forecastClock[n][12+j]=n%4==j;
 }
 for(int j=0;j<D;j++)forecaster.dense[Spatial+11][j]+=bias[j];
 build(&forecaster,&forecasterTable);cacheAt=2;tabulate(&forecaster,&forecasterTable);cacheAt=0;
}
static void forecastCounts(const Board *b,int lines,float *p){ // p: chance of each number of Tetrises to come
 if(formula){
  Board a=*b;float e=forecast(&a,lines),reached=1;e+=bias[a.horizon];int n=(lines+3)/4;
  for(int i=0;i<B;i++){float next=i<n&&i+1<B?sigmoid(odds((i*Unit+Unit/2-e)/spread[a.horizon])):0;p[i]=reached-next;reached=next;}
  return;
 }
 Cache c;float x[D]={0};Board a=*b;a.horizon=lines;cacheAt=2;hiddenSums(&a,&forecaster,forecastClock[lines],x);cacheAt=0; // with SWIFT=2 a clock is kept by its horizon, and this one goes by lines
finish(&forecaster,x,&c);
 memcpy(p,bands[D],B*sizeof *p);mul(D,B,1,c.sum,(const float*)bands,p);
 int n=(lines+3)/4+1;float top=p[0],sum=0;for(int i=1;i<n;i++)if(p[i]>top)top=p[i];
 for(int i=0;i<B;i++)sum+=p[i]=i<n?expf(p[i]-top):0;
 for(int i=0;i<B;i++)p[i]/=sum;
}
typedef struct {Board b;int end,count,last;} Side; // end: total lines; count: Tetrises with the head start; last: the piece of the last one
static int done(const Side *x){return x->b.finished||x->b.linesCleared>=x->end;}
/* w[k][n]: what the chance of n or more Tetrises adds to the chance to win, once I have made k. See the top for ties. */
static void weigh(const Side *me,const Side *rival,float w[Made][Most]){
 float p[B]={1};if(!done(rival))forecastCounts(&rival->b,rival->end-rival->b.linesCleared,p);
 for(int k=0;k<Made;k++){
  float before=0;
  for(int m=0;m<Most;m++){ // v: what m more, and no others, is worth
   float v=0;
   for(int r=0;r<B;r++){int d=me->count+k+m-rival->count-r;v+=p[r]*(d>0?1:d<0?0:m?(r?.5f:0):r?1:k?0:me->last<rival->last?1:me->last>rival->last?0:.5f);}
   w[k][m]=v-before;before=v;
  }
 }
}
static void landed(Side *x,const Board *a,int piece){int n=a->tetrises-x->b.tetrises;x->count+=n;if(n)x->last=piece;x->b=*a;} // piece: counted from 1
static float result(const Side *x,const Side *y){int d=x->count!=y->count?x->count-y->count:y->last-x->last;return d>0?1:d<0?0:.5;}
/* From empty boards a rival with the same network plays the very same game until the first move that differs, so a rule that
   seldom differs wins narrowly by copying. A rival with a network of its own measures strength. */
static int searching,nes; // SEARCH_RIVAL in the environment: the rival is that network with race.c's search
/* searcher.c twice: for the rival by the NES rule or by Tetrises, and by Tetrises for this side. */
void nesOpen(const char*);void nesMove(const void*,int,int,void*);void rivalOpen(const char*);void rivalMove(const void*,int,int,void*);
void mineJudge(float (*)(const void*,int,int,const float*,float));void mineOpen(const char*);void mineMiss(const float*,const float*);void mineAim(const void*,int,int,const float (*)[Most],void*);void mineMove(const void*,int,int,void*);void mineWin(const void*,int,int,const float (*)[Most],int,int,void*);
static float judge(const void *b,int lines,int h,const float *w,float expect){Board a=*(const Board*)b;a.horizon=h;return reachAll(&a,lines,w,expect);}
/* The rival as another process, so that each side plays with the build that suits its network. It's asked with a Turn and answers with
   a Moved, both by pipe. The time is its own, without the pipe's. */
#include <unistd.h>
typedef struct {Side me,rival;int piece,turn;} Turn;typedef struct {Side to;double seconds;} Moved;
static FILE *asks,*answers;static double spent[2],played[2]; // seconds and moves of each side
static void hire(const char *command){
 int a[2],b[2];assert(!pipe(a)&&!pipe(b));if(!fork()){dup2(a[0],0);dup2(b[1],1);close(a[0]);close(a[1]);close(b[0]);close(b[1]);execl("/bin/sh","sh","-c",command,(char*)0);_exit(127);}
 close(a[0]);close(b[1]);asks=fdopen(a[1],"wb");answers=fdopen(b[0],"rb");
}
static void moveSide(Side*,int,int,int,const Side*);
static double now(void);
static void hired(Side *x,int piece,int turn,const Side *rival){
 if(done(x))return;
 Turn t={*x,*rival,piece,turn};Moved m;assert(fwrite(&t,sizeof t,1,asks)==1&&!fflush(asks)&&fread(&m,sizeof m,1,answers)==1);*x=m.to;spent[1]+=m.seconds;
}
static void serve(int rule){Turn t;while(fread(&t,sizeof t,1,stdin)==1){double t0=now();moveSide(&t.me,t.piece,t.turn,rule,&t.rival);Moved m={t.me,now()-t0};assert(fwrite(&m,sizeof m,1,stdout)==1&&!fflush(stdout));}}
static void moveRival(Side *x,int piece,int turn){
 if(done(x))return;
 if(searching){Board a;(nes?nesMove:rivalMove)(&x->b,piece,x->end,&a);landed(x,&a,turn);return;}
 Board c[MAXC];int n=choices(&x->b,piece,c),best=-1;float top=-INFINITY;
 for(int i=0;i<n;i++){int lines=x->end-c[i].linesCleared;static const int rule[5]={0,40,100,300,1200};float u=nes?rule[c[i].linesCleared-x->b.linesCleared]:c[i].score-x->b.score;if(!c[i].finished&&lines>0){Cache k;c[i].horizon=piecesLeft(c+i,lines);cacheAt=4;u+=1000*cached(c+i,&rivalNet,&k);cacheAt=0;}if(u>top){top=u;best=i;}}
 if(best<0){x->b.finished=1;return;}
 landed(x,c+best,turn);
}
static void moveSide(Side *x,int piece,int turn,int rule,const Side *rival){
 if(done(x))return;
 int mean;float chance,w[Made][Most];trained=rule;if(rule>=0)weigh(x,rival,w);
 if(wide<0){Board a;if(rule<0)mineMove(&x->b,piece,x->end,&a);else mineAim(&x->b,piece,x->end,w,&a);landed(x,&a,turn);return;}
 if(wide){Board a;mineWin(&x->b,piece,x->end,rule<0?0:w,wide,narrow,&a);landed(x,&a,turn);return;}
 Board c[MAXC];int best=choose(&x->b,x->end,w,c,choices(&x->b,piece,c),&chance,&mean);if(best<0){x->b.finished=1;return;}
 if(rule>=0){moves++;changed+=best!=mean;}landed(x,c+best,turn);
}
/* LUCK in the environment: how lucky each piece was. The value is the chance to win once both sides have placed the piece, each
   by the points network without search and by the forecasts with C = 0. A piece's luck is its value less the average over all
   seven, so luck averages to nothing whatever the value is worth, and a win less its luck has the same average with less noise. */
static float standing(const Side *x,const Side *y){float w[Made][Most];weigh(x,y,w);if(done(x))return w[0][0];Board b=x->b;int lines=x->end-b.linesCleared;float e=forecast(&b,lines);return reachAll(&b,lines,w[0],e+bias[b.horizon]);}
static void place(Side *x,int piece,int turn){if(done(x))return;Board c[MAXC];float chance;int mean;trained=-1;int best=choose(&x->b,x->end,0,c,choices(&x->b,piece,c),&chance,&mean);if(best<0)x->b.finished=1;else landed(x,c+best,turn);}
static double luckOf(const Side *x,const Side *y,int piece,int turn){
 int was=trained;double v[7],sum=0;
 for(int q=0;q<7;q++){Side a=*x,b=*y;place(&a,q,turn);place(&b,q,turn);trained=0;sum+=v[q]=standing(&a,&b);}
 trained=was;return v[piece]-sum/7;
}
/* Handicapped games: each side has a budget for its own pieces' odds, by the rule `rarer` of budget.h, with a piece's worth the
   points network's value of its best landing. Both share seven exponential draws a turn, and each gets the piece whose draw
   over its odds is least, so without favour they get the same pieces. Neither player is told, and the forecasts, its own and of
   its rival, are of even pieces. */
static double favour[2];static int favoured;static long same,dealt;
static void deal(const Side *x,Pieces *rng,int *piece,double dealt7[2][7]){
 double draw[7];for(int q=0;q<7;q++)draw[q]=-log1p(-uniform(rng));
 for(int k=0;k<2;k++){
  double worth[7]={0},*odds=dealt7[k];Board c[MAXC];float chance;int mean,was=trained;trained=-1;
  if(favour[k]&&!done(x+k))for(int q=0;q<7;q++){
   int best=choose(&x[k].b,x[k].end,0,c,choices(&x[k].b,q,c),&chance,&mean);worth[q]=0;if(best<0)continue;
   int lines=x[k].end-c[best].linesCleared;worth[q]=c[best].score-x[k].b.score+(c[best].finished||lines<=0?0:forecast(c+best,lines));
  }
  trained=was;budgetOdds(ruleRarer,done(x+k)?0:favour[k],worth,odds);
  piece[k]=0;for(int q=1;q<7;q++)if(draw[q]*odds[piece[k]]<draw[piece[k]]*odds[q])piece[k]=q;
 }
 if(!done(x)&&!done(x+1)){dealt++;same+=piece[0]==piece[1];}
}
/* Luck when each side's odds are its own. For each side in turn: the value once its own piece is placed and the other side hasn't
   moved, less the average of that over the odds it was dealt by. That averages to nothing for each side, however the two pieces hang together. */
static double luckOfDeal(const Side *x,const int *piece,double odds[2][7],int turn){
 int was=trained;double luck=0;
 for(int k=0;k<2;k++)if(!done(x+k)){double v[7],mean=0;for(int q=0;q<7;q++){Side s[2]={x[0],x[1]};place(s+k,q,turn);trained=0;mean+=odds[k][q]*(v[q]=standing(s,s+1));}luck+=v[piece[k]]-mean;}
 trained=was;return luck;
}
static void matches(int rule,const char *starts,int first,int count){ // a start is two records with their head starts in `points`, 1200 a Tetris
 FILE *f=fopen(starts,"rb");Record r[2];assert(f&&!fseek(f,first*2L*sizeof(Record),SEEK_SET));printf("start,seat,win,tetrises,rival_tetrises,last,rival_last,topped,rival_topped,pieces,luck\n");int measure=getenv("LUCK")!=0;
 if(getenv("FAVOUR")){favoured=sscanf(getenv("FAVOUR"),"%lf,%lf",favour,favour+1);assert(favoured==2);}
 for(int i=0;i<count&&fread(r,sizeof *r,2,f)==2;i++)for(int seat=0;seat<2;seat++){
  if(seat&&!memcmp(r[0].rows,r[1].rows,sizeof r[0].rows)&&r[0].lines==r[1].lines&&r[0].points==r[1].points)break; // the same match again
  Side x[2];for(int k=0;k<2;k++){Record *a=r+(k^seat);x[k]=(Side){boardOf(a->rows),a->lines,a->points/Unit,0};}
  Pieces rng={r[0].game}; // both move on the same piece, neither seeing the other's landing for it
  int turn=0;double luck=0;while(!done(x)||!done(x+1)){int two[2];double dealtBy[2][7];if(favoured)deal(x,&rng,two,dealtBy);else two[0]=two[1]=nextPiece(&rng);int p=two[0];Side was=x[0];turn++;if(measure)luck+=favoured?luckOfDeal(x,two,dealtBy,turn):luckOf(x,x+1,p,turn);double t0=now();int live=!done(x),liveRival=!done(x+1);moveSide(x,p,turn,rule,x+1);double t1=now();if(asks)hired(x+1,two[1],turn,&was);else if(rivals)moveRival(x+1,two[1],turn);else moveSide(x+1,two[1],turn,-1,&was);
   if(live){spent[0]+=t1-t0;played[0]++;}if(liveRival){if(!asks)spent[1]+=now()-t1;played[1]++;}}
  printf("%d,%d,%.1f,%d,%d,%d,%d,%d,%d,%d,%.4f\n",first+i,seat,result(x,x+1),x[0].count,x[1].count,x[0].last,x[1].last,x[0].b.finished,x[1].b.finished,turn,luck);
 }
 fprintf(stderr,"%.1f%% of moves differ from playing for points; ms a move %.3f, rival %.3f\n",100.*changed/moves,1e3*spent[0]/played[0],1e3*spent[1]/played[1]);
 if(favoured)fprintf(stderr,"same piece %.1f%%\n",100.*same/dealt);
}
/* The rival's own player (T) takes over from this one (W) after 0, STEP, 2 STEP, ... pieces, always on the same pieces against the same rival.
   T for the whole game is the rival's twin, so it draws. T after k + 1 steps less T after k is what W's moves in that step are worth, and
   the steps add up to W's whole edge. A line for each number of steps: the standing when T takes over, before the piece is seen (chance: of winning by the forecasts, the mean of both sides' view), then the game's
   end with T playing on. The last line of a start is W to the end. LUCK is always measured. The rival's game doesn't depend on this side,
   so it's played once. */
enum {Longest=1000};
static int alike(const Side *x,const Side *y){return !memcmp(x->b.rows,y->b.rows,sizeof x->b.rows)&&x->b.linesCleared==y->b.linesCleared&&x->b.finished==y->b.finished&&x->count==y->count&&x->last==y->last;}
static int height(const Board *b){for(int i=0;i<20;i++)if(b->rows[i])return 20-i;return 0;}
static void split(int rule,const char *starts,int first,int count){
 static Side them[Longest+1],me[Longest+1];static double luck[Longest+1];static int piece[Longest+1];int step=getenv("STEP")?atoi(getenv("STEP")):50;assert(searching&&wide<0&&rule>=0);
 FILE *f=fopen(starts,"rb");Record r[2];assert(f&&!fseek(f,first*2L*sizeof(Record),SEEK_SET));
 printf("start,steps,piece,tetrises,rival_tetrises,last,rival_last,lines,rival_lines,height,rival_height,done,rival_done,chance,win,luck,final,rival_final,topped,rival_topped,same_as_next\n");
 for(int i=0;i<count&&fread(r,sizeof *r,2,f)==2;i++){
  assert(!memcmp(r[0].rows,r[1].rows,sizeof r[0].rows)&&r[0].lines==r[1].lines&&r[0].points==r[1].points);
  Pieces rng={r[0].game};me[0]=them[0]=(Side){boardOf(r[0].rows),r[0].lines,r[0].points/Unit,0};int ends=0,own=0;luck[0]=0;
  for(int t=1;t<=Longest;t++)piece[t]=nextPiece(&rng);
  while(!done(them+ends)){assert(ends<Longest);them[ends+1]=them[ends];double t0=now();moveRival(them+ends+1,piece[ends+1],ends+1);spent[1]+=now()-t0;played[1]++;ends++;}
#define THEM(t) (them+((t)<ends?(t):ends))
  while(!done(me+own)){assert(own<Longest);int t=own+1;luck[t]=luck[own]+luckOf(me+own,THEM(own),piece[t],t);me[t]=me[own];double t0=now();moveSide(me+t,piece[t],t,rule,THEM(own));spent[0]+=now()-t0;played[0]++;own++;}
  int steps=(own+step-1)/step;static struct {double win,luck;int final,topped,same;} end[Longest+1];
  for(int k=steps;k>=0;k--){
   int at=k*step<own?k*step:own,t=at,same=0;Side x=me[at];double sum=luck[at];
   while(!done(&x)||t<ends){
    if(t>at&&t%step==0&&t<own&&alike(&x,me+t)){same=t/step;break;}
    t++;sum+=luckOf(&x,THEM(t-1),piece[t],t);if(!k)x=*THEM(t);else if(!done(&x))moveRival(&x,piece[t],t); // the twin's game is the rival's
   }
   if(same){end[k]=end[same];end[k].luck+=sum-luck[t];end[k].same=same==k+1;}else{end[k].win=result(&x,them+ends);end[k].luck=sum;end[k].final=x.count;end[k].topped=x.b.finished;end[k].same=0;}
  }
  for(int k=0;k<=steps;k++){
   int t=k*step<own?k*step:own;const Side *x=me+t,*y=THEM(t);
   printf("%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%.4f,%.1f,%.4f,%d,%d,%d,%d,%d\n",first+i,k,t,x->count,y->count,x->last,y->last,x->end-x->b.linesCleared,y->end-y->b.linesCleared,height(&x->b),height(&y->b),done(x),done(y),
    (standing(x,y)+1-standing(y,x))/2,end[k].win,end[k].luck,end[k].final,them[ends].count,end[k].topped,them[ends].b.finished,end[k].same);
  }
 }
 fprintf(stderr,"ms a move %.3f, rival %.3f\n",1e3*spent[0]/played[0],1e3*spent[1]/played[1]);
}
/* What the two players do on the same boards: along this side's games against the rival, every move beside the one the rival's own player
   would make there. chance: of winning after each landing, by the forecasts. The boards are printed where the landings differ. */
static void differ(int rule,const char *starts,int first,int count){
 static Side them[Longest+1];static int piece[Longest+1];assert(searching&&wide<0&&rule>=0);
 FILE *f=fopen(starts,"rb");Record r[2];assert(f&&!fseek(f,first*2L*sizeof(Record),SEEK_SET));
 printf("start,piece,kind,tetrises,rival_tetrises,lines,rival_lines,cleared,other_cleared,height,other_height,dead,other_dead,chance,other_chance,board,rival,landing,other\n");
 for(int i=0;i<count&&fread(r,sizeof *r,2,f)==2;i++){
  Pieces rng={r[0].game};Side x=them[0]=(Side){boardOf(r[0].rows),r[0].lines,r[0].points/Unit,0};int ends=0;
  for(int t=1;t<=Longest;t++)piece[t]=nextPiece(&rng);
  while(!done(them+ends)){assert(ends<Longest);them[ends+1]=them[ends];moveRival(them+ends+1,piece[ends+1],ends+1);ends++;}
  for(int t=1;!done(&x);t++){
   assert(t<=Longest);const Side *y=THEM(t-1),*z=THEM(t);Side a=x,b=x;moveSide(&a,piece[t],t,rule,y);moveRival(&b,piece[t],t);int differs=!alike(&a,&b);
   printf("%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,",first+i,t,piece[t],x.count,y->count,x.end-x.b.linesCleared,y->end-y->b.linesCleared,a.b.linesCleared-x.b.linesCleared,b.b.linesCleared-x.b.linesCleared,height(&a.b),height(&b.b),a.b.finished,b.b.finished);
   if(differs){const Board *all[]={&x.b,&y->b,&a.b,&b.b};printf("%.4f,%.4f",standing(&a,z),standing(&b,z));for(int k=0;k<4;k++){putchar(',');for(int j=0;j<20;j++)printf("%03x",all[k]->rows[j]);}puts("");}else puts(",,,,,");
   x=a;
  }
 }
}
/* Playing to win throughout (W), and the same but with the rival's own player whenever ahead in Tetrises made (H): the same pieces and rival.
   The two are one game until W is first ahead. */
static void ahead(int rule,const char *starts,int first,int count){
 static Side them[Longest+1];static int piece[Longest+1];assert(searching&&wide<0&&rule>=0);double took[2]={0};long made[2]={0};
 FILE *f=fopen(starts,"rb");Record r[2];assert(f&&!fseek(f,first*2L*sizeof(Record),SEEK_SET));
 printf("start,win,luck,tetrises,topped,pieces,h_win,h_luck,h_tetrises,h_topped,h_pieces,h_plain,rival_tetrises,rival_topped\n");
 for(int i=0;i<count&&fread(r,sizeof *r,2,f)==2;i++){
  Pieces rng={r[0].game};Side x=them[0]=(Side){boardOf(r[0].rows),r[0].lines,r[0].points/Unit,0},h=x;int ends=0,from=0,plain=0;double luck=0,hluck=0;
  for(int t=1;t<=Longest;t++)piece[t]=nextPiece(&rng);
  while(!done(them+ends)){assert(ends<Longest);them[ends+1]=them[ends];moveRival(them+ends+1,piece[ends+1],ends+1);ends++;}
  int split=0,t=0,u;
  while(!done(&x)||t<ends){
   if(!split&&!done(&x)&&x.count>THEM(t)->count){split=1;h=x;hluck=luck;from=t;}
   t++;luck+=luckOf(&x,THEM(t-1),piece[t],t);if(!done(&x)){double t0=now();moveSide(&x,piece[t],t,rule,THEM(t-1));took[0]+=now()-t0;made[0]++;}
  }
  int pieces=t;u=t;if(!split){h=x;hluck=luck;}
  else for(u=from;!done(&h)||u<ends;){
   u++;hluck+=luckOf(&h,THEM(u-1),piece[u],u);if(done(&h))continue;double t0=now();
   if(h.count>THEM(u-1)->count){moveRival(&h,piece[u],u);plain++;}else moveSide(&h,piece[u],u,rule,THEM(u-1));took[1]+=now()-t0;made[1]++;
  }
  printf("%d,%.1f,%.4f,%d,%d,%d,%.1f,%.4f,%d,%d,%d,%d,%d,%d\n",first+i,result(&x,them+ends),luck,x.count,x.b.finished,pieces,result(&h,them+ends),hluck,h.count,h.b.finished,u,plain,them[ends].count,them[ends].b.finished);
 }
 fprintf(stderr,"ms a move %.3f, with plain when ahead %.3f\n",1e3*took[0]/made[0],1e3*took[1]/made[1]);
}
static void solo(const char *starts,int first,int count){ // the first board of each start. With the same pieces, two such players make a match
 FILE *f=fopen(starts,"rb");Record r[2];assert(f&&!fseek(f,first*2L*sizeof(Record),SEEK_SET));printf("start,tetrises,last,lines,topped,pieces\n");
 for(int i=0;i<count&&fread(r,sizeof *r,2,f)==2;i++){
  Side x={boardOf(r[0].rows),r[0].lines,0,0};Pieces rng={r[0].game};int turn=0;
  while(!done(&x)){turn++;moveRival(&x,nextPiece(&rng),turn);}
  printf("%d,%d,%d,%d,%d,%d\n",first+i,x.count,x.last,x.b.linesCleared,x.b.finished,turn);
 }
}
/* Both players hold the same board. The lead is the fewest Tetrises that give one of two independent draws from the forecast
   an 85% chance to end ahead of the other, ties half. The landing is printed for that lead, for none, and for as far behind. */
static void compare(const char *positions,int count){
 FILE *f=fopen(positions,"rb");assert(f);Record r;uint32_t last=-1;int made=0;printf("game,lines,piece,lead,rows,chance_ahead,ahead,chance_level,level,chance_behind,behind\n");
 while(made<count&&fread(&r,sizeof r,1,f)==1){
  if(r.damaged||r.game==last||r.piece<20||r.lines<10)continue;last=r.game;made++; // the first such position of each game
  Side x={boardOf(r.rows),r.lines,0,0};float p[B];forecastCounts(&x.b,r.lines,p);int lead=1;
  for(;lead<B;lead++){float sum=0;for(int i=0;i<B;i++)for(int j=0;j<B;j++)sum+=p[i]*p[j]*(j-i<lead?1:j-i==lead?.5f:0);if(sum>=.85f)break;}
  int piece=(r.game*2654435761u>>16)%7;Board c[MAXC];int n=choices(&x.b,piece,c);if(!n)continue;
  printf("%u,%d,%d,%d,",r.game,r.lines,piece,lead);for(int i=0;i<20;i++)printf("%03x",r.rows[i]);
  for(int k=0;k<3;k++){Side y=x;y.count=k==0?-lead:k==1?0:lead;float w[Made][Most],chance;int mean;weigh(&x,&y,w);int best=choose(&x.b,x.end,w,c,n,&chance,&mean);
   printf(",%.3f,",chance);for(int i=0;i<20;i++)printf("%03x",c[best].rows[i]);printf(":%d",c[best].linesCleared);}
  puts("");
 }
}
int main(int argc,char **argv){
 assert(argc>=6);if(getenv("TRUST")&&strcmp(argv[1],"train"))trust=atof(getenv("TRUST"));if(getenv("SKIP"))skip=atof(getenv("SKIP"));if(getenv("APART"))apart=atof(getenv("APART"));if(getenv("WITHIN"))within=atoi(getenv("WITHIN"));if(!strcmp(argv[1],"check")&&strcmp(argv[4],"-")){initTables();initBasis();}else openPoints(argv[2],argv[3]); // the forecast network needs no points
 if(!strcmp(argv[1],"train")){train(strtoul(argv[4],0,10),atol(argv[5]));return 0;}
 if(!strcmp(argv[1],"check")){
  openTotal(argv[4]);FILE *f=fopen(argv[5],"rb");assert(f&&argc==7);Record r;
  for(int i=0;i<atoi(argv[6])&&fread(&r,sizeof r,1,f)==1;i++){Board b=boardOf(r.rows);float p[B];forecastCounts(&b,r.lines,p);for(int j=0;j<B;j++)printf("%.6f%c",p[j],j<B-1?',':'\n');}
  return 0;
 }
 assert(argc>=8||!strcmp(argv[1],"serve")&&argc==6);trained=!strcmp(argv[4],"-")?-1:strcmp(argv[4],"0")!=0;
 if(trained>0){FILE *f=fopen(argv[4],"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1);readRest(f,&told.target);fclose(f);build(&s.target,&slow);}
 if(trained>0&&getenv("SECOND")){FILE *f=fopen(getenv("SECOND"),"rb");assert(f&&fread(&second,sizeof(Net),1,f)==1);readRest(f,&secondTold);fclose(f);pair=1;build(&second,&secondTable);cacheAt=3;tabulate(&second,&secondTable);cacheAt=0;}
 if(trained>0)tellAll();
 if(getenv("RIVAL")){FILE *f=fopen(getenv("RIVAL"),"rb");assert(f&&fread(&rivalNet,sizeof rivalNet,1,f)==1&&fgetc(f)==EOF);fclose(f);rivals=1;build(&rivalNet,&rivalTable);cacheAt=4;tabulate(&rivalNet,&rivalTable);cacheAt=0;}
 if(getenv("SEARCH_RIVAL")){(getenv("RIVAL_NES")?nesOpen:rivalOpen)(getenv("SEARCH_RIVAL"));rivals=searching=1;}
 nes=getenv("RIVAL_NES")!=0;
 if(!strcmp(argv[1],"solo")){assert(rivals&&argc==9);solo(argv[6],atoi(argv[7]),atoi(argv[8]));return 0;}
 if(getenv("SEARCH_MINE")){if(!strcmp(getenv("SEARCH_MINE"),"adaptive"))wide=-1;else sscanf(getenv("SEARCH_MINE"),"%d,%d",&wide,&narrow);char *own[][2]={{"MINE_PRICE","PRICE"},{"MINE_ADAPT","ADAPT"},{"MINE_PRUNER","PRUNER_NET"}};for(int i=0;i<3;i++)if(getenv(own[i][0]))setenv(own[i][1],getenv(own[i][0]),1);mineOpen(argv[2]);mineMiss(spread,bias);if(trained>0||getenv("JUDGE"))mineJudge(judge);}
 if(!strcmp(argv[1],"serve")){openTotal(argv[5]);serve(trained);return 0;}
 if(!strcmp(argv[1],"match")){assert(argc==9);if(getenv("RIVAL_COMMAND"))hire(getenv("RIVAL_COMMAND"));openTotal(argv[5]);matches(trained,argv[6],atoi(argv[7]),atoi(argv[8]));return 0;}
 if(!strcmp(argv[1],"split")){assert(argc==9);openTotal(argv[5]);split(trained,argv[6],atoi(argv[7]),atoi(argv[8]));return 0;}
 if(!strcmp(argv[1],"differ")){assert(argc==9);openTotal(argv[5]);differ(trained,argv[6],atoi(argv[7]),atoi(argv[8]));return 0;}
 if(!strcmp(argv[1],"ahead")){assert(argc==9);openTotal(argv[5]);ahead(trained,argv[6],atoi(argv[7]),atoi(argv[8]));return 0;}
 if(!strcmp(argv[1],"compare")){assert(trained>=0);openTotal(argv[5]);compare(argv[6],atoi(argv[7]));return 0;}
 assert(!strcmp(argv[1],"reach"));printf("game,need,tetrises,topped\n");
 for(int i=atoi(argv[5]);i<atoi(argv[5])+atoi(argv[6]);i++)for(int k=7;k<argc;k++){ // plays on after the need is met or lost
  int need=atoi(argv[k]);Pieces r={3970000000u+i};Game g={.end=130,.need=need};while(!g.b.finished&&g.b.linesCleared<130){float p;g=step1(&g,nextPiece(&r),&p);}
  printf("%d,%d,%d,%d\n",i,need,need-g.need,g.b.finished);
 }
 fprintf(stderr,"%.1f%% of moves differ from playing for points\n",100.*changed/moves);
}
