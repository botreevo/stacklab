/* Playing for a score: 130-line games where the aim is to finish on at least so many points.

   goal train POINTS RECORDS SEED UPDATES       fit a network to the chance of reaching a need, by self-play
   goal reach POINTS RECORDS NET FIRST N NEED... games from empty, NET against playing for points on the same pieces
   goal match POINTS RECORDS NET TOTAL STARTS FIRST N     two players, NET against playing for points, from uneven starts
   goal solo POINTS RECORDS - TOTAL STARTS FIRST N        the rival's games alone, with its Tetrises
   goal compare POINTS RECORDS NET TOTAL POSITIONS N      the landing on one board when ahead and when behind
                                                RIVAL or SEARCH_RIVAL is the rival's network, the second with the search of searcher.c.
                                                SEARCH_MINE=5,3 looks two ahead for this side, on POINTS = SEARCH_RIVAL's network
                                                BIAS=1 also takes POINTS' average miss on RECORDS into account
   goal check POINTS RECORDS TOTAL POSITIONS N            the forecast's bands, to compare with total.py

   POINTS is a row-and-column network that plays for points, with a clock of 340 pieces. It stays as it is.
   RECORDS are positions from total.c, where games begin. NET is a file from `train`, - for playing for points, or 0 for
   C = 0. TOTAL is a forecast from total.py export: the chance of each of 64 equal bands of the points still to come.

   The log odds of reaching the need are 1.7 (P - need) / S + C. P is the points network's forecast of the points still to
   come and S how far such forecasts miss, by the clock, measured on RECORDS. The clock counts pieces, so clearing a line
   doesn't move it: with S by lines left, a player who is behind would keep its lines for the sake of a wide S. C is the network trained here. It begins as a
   copy of the points network with an output of zero, so that at first every landing ranks as it does for points, and it
   learns what that leaves out: which boards give an even or an uneven score, and what playing for the need changes. It is
   told how far the need lies from P, in S. Its target is the chance after the best landing for each of the seven next
   pieces, with the need less what was scored, and the trace is zen.c's. A game ends when the need is met or can't be.

   In a match both players have a board of their own and the same pieces, and play until 130 lines are cleared or the stack
   is too high. The higher score wins and a tie is half. NET takes the chance of reaching each of 32 evenly likely final
   scores of its rival, by TOTAL, and averages them. */
#define CACHES 5 // 0 the trained network, 1 the points network, 2 the forecast, 3 a second trained network, 4 the rival
#include "net.h"
#include <time.h>
#include <stddef.h>
_Static_assert(SPATIAL&&DELTA==2&&CAP==340&&WIDTH==16,"build with make goal");
typedef struct {uint32_t game;uint16_t rows[20];uint8_t lines,damaged,topped,slips;int32_t points;uint32_t piece;} Record;
enum {K=11,Streams=64,N=1000};
typedef struct {float cond[K][D];} Told; // the need's share of the hidden layer
static struct {Told net,target,m,v;} told;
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
static void tell(float gap,float *k){gap=gap<-4?-4:gap>4?4:gap;for(int i=0;i<K-1;i++){float d=(gap+4.5f-i)/1.f;k[i]=expf(-d*d);}k[K-1]=0;}
static float odds(float gap){float x=-1.7f*gap;return x<-12?-12:x>12?12:x;}
static float sigmoid(float x){return 1/(1+expf(-x));}
// The chance that board b, with these lines to go, still scores `need`. expect is the points network's forecast.
static int within=130; // WITHIN in the environment: C is used once this few lines are left
static float trust=1; // TRUST in the environment: how much of C to use when playing
static int trained=1; // 0: C = 0, -1: play for points
static void hiddenSums(const Board *b,const Net *net,const float *clock,float *x){ // as cached() in spatial.h, but added to x
 mul(16,D,1,clock,(const float*)(net->dense+Spatial),x);
 for(int y=0;y<18;y++){const float *t=rowShare(b,net,y);
#pragma omp simd
  for(int j=0;j<D;j++)x[j]+=t[j];}
 for(int y=0;y<10;y++){const float *t=colShare(b,net,y);
#pragma omp simd
  for(int j=0;j<D;j++)x[j]+=t[j];}
}
static float reachAny(Board *b,int lines,const int *needs,int n,float expect){ // the average over n needs
 float sum[D]={0},sum2[D]={0},total=0;int ready=0;
 for(int i=0;i<n;i++){
  if(needs[i]<=0){total++;continue;}
  if(b->finished||lines<=0||needs[i]>most(lines))continue;
  float gap=(needs[i]-expect)/spread[b->horizon],x[D],k[K];if(trained<1||lines>within){total+=sigmoid(odds(gap));continue;}
  if(!ready){hiddenSums(b,&s.target,basis[b->horizon],sum);ready=1;if(pair){cacheAt=3;hiddenSums(b,&second,basis[b->horizon],sum2);cacheAt=0;}}
  Cache c;memcpy(x,sum,sizeof x);tell(gap,k);mul(K,D,1,k,(const float*)told.target.cond,x);finish(&s.target,x,&c);float extra=logit(&s.target,&c);
  if(pair){memcpy(x,sum2,sizeof x);mul(K,D,1,k,(const float*)secondTold.cond,x);finish(&second,x,&c);extra=(extra+logit(&second,&c))/2;}
  total+=sigmoid(odds(gap)+trust*extra);
 }
 return total/n;
}
static float reach(Board *b,int lines,int need,float expect){return reachAny(b,lines,&need,1,expect);}
#ifndef TIE // what a point is worth beside the chance, for when the chances are all alike
#define TIE 3e-7f
#endif
/* The best of n landings from b, by its chance to reach needs. mean: by points alone. */
static int choose(const Board *b,int end,const int *needs,int count,Board *c,int n,float *chance,int *mean){
 int best=-1;float top=-INFINITY,most=-INFINITY;*mean=-1;*chance=0;int left[32];
 for(int i=0;i<n;i++){
  int lines=end-c[i].linesCleared,got=c[i].score-b->score;float e=c[i].finished||lines<=0?0:forecast(c+i,lines)+(trained<0?0:bias[c[i].horizon]),p=0;
  if(trained>=0){for(int k=0;k<count;k++)left[k]=needs[k]-got;p=reachAny(c+i,lines,left,count,e);}
  float u=trained<0?got+e:p+TIE*(got+e);
  if(u>top){top=u;best=i;*chance=p;}if(got+e>most){most=got+e;*mean=i;}
 }
 return best;
}
typedef struct {Board b;int end,need;} Game;
static int over(const Game *g){return g->b.finished||g->b.linesCleared>=g->end||g->need<=0||g->need>most(g->end-g->b.linesCleared);}
static long moves,changed;
static Game step1(const Game *g,int piece,float *chance){ // the best landing, and its chance
 Board c[MAXC];Game a=*g;int safe,best=choose(&g->b,g->end,&g->need,1,c,choices(&g->b,piece,c),chance,&safe);
 if(best<0){a.b.finished=1;return a;}
 moves++;changed+=best!=safe;a.need-=c[best].score-g->b.score;a.b=c[best];return a;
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
  float p=forecast(&g.b,g.end);g.need=20*(int)((p+spread[g.b.horizon]*(5*uniform(&dice)-2.5))/20);
 }while(over(&g));
 live[j]=g;rng[j].state=(uint32_t)(uniform(&dice)*4294967296.);hoped+=reach(&g.b,g.end,g.need,forecast(&g.b,g.end));
}
#ifndef TRACE
#define TRACE .875f
#endif
static void collect(void){
 static float V[N];static int last[N];
 for(int i=0;i<N;i++){
  int j=cursor;cursor=(cursor+1)%Streams;Game g=live[j],next=g;Example *e=buf+i;int lines=g.end-g.b.linesCleared;float p=forecast(&g.b,lines),gap=(g.need-p)/spread[g.b.horizon];
  e->b=g.b;e->odds=odds(gap);tell(gap,e->known);V[i]=reach(&g.b,lines,g.need,p);e->y=0;int drawn=nextPiece(rng+j);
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
static void save(const char *path){char tmp[200];sprintf(tmp,"%s.tmp",path);FILE *f=fopen(tmp,"wb");assert(f&&fwrite(&meanNet,sizeof(Net),1,f)==1&&fwrite(&meanTold,sizeof(Told),1,f)==1&&!fclose(f)&&!rename(tmp,path));}
static void train(unsigned seed,long updates){
 dice.state=seed*2654435761u;s.net=points;memset(s.net.win,0,sizeof s.net.win);s.target=s.net;build(&s.net,&online);build(&s.target,&slow);
 for(int i=0;i<Streams;i++)begin(i);
 char name[80];sprintf(name,"goal-%u.csv",seed);FILE *log=fopen(name,"w");assert(log);fprintf(log,"update,seconds,games,met,expected_at_start,error,changed_pct\n");double start=now();
 for(long u=1;u<=updates;u++){
  double left=1-(u-1.)/updates;learningRate=baseRate*(left>.25?1:.03+.97*left/.25);collect();fit();average(u,updates);
  if(u%50==0){fprintf(log,"%ld,%.0f,%.0f,%.4f,%.4f,%.4f,%.2f\n",u,now()-start,ended,met/ended,hoped/ended,sqrt(loss/N/50),100.*changed/moves);fflush(log);ended=met=hoped=loss=0;moves=changed=0;}
  if(u%500==0||u==updates){sprintf(name,"goal-%u.bin",seed);save(name);}
 }
}
// ---------------- matches ----------------
enum {B=64,Q=32};
static float bands[D+1][B],forecastClock[131][16];static Net forecaster;static Table forecasterTable;
static void openTotal(const char *path){
 float bias[D],w[D+1][B+100];FILE *f=fopen(path,"rb");assert(f); // 100 more outputs, which nothing here uses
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
static void forecastBands(const Board *b,int lines,float *p){ // p: chance of each band
 Cache c;float x[D]={0};cacheAt=2;hiddenSums(b,&forecaster,forecastClock[lines],x);cacheAt=0;finish(&forecaster,x,&c);
 memcpy(p,bands[D],B*sizeof *p);mul(D,B,1,c.sum,(const float*)bands,p);
 float top=p[0],sum=0;for(int i=1;i<B;i++)if(p[i]>top)top=p[i];
 for(int i=0;i<B;i++)sum+=p[i]=expf(p[i]-top);
 for(int i=0;i<B;i++)p[i]/=sum;
}
typedef struct {Board b;int end,score;} Side; // end: total lines; score includes the head start
static int done(const Side *x){return x->b.finished||x->b.linesCleared>=x->end;}
static int needsOf(const Side *me,const Side *rival,int *needs){ // what I still need against evenly likely ends of the rival's game
 int gap=rival->score-me->score;if(done(rival)){needs[0]=gap;needs[1]=gap+1;return 2;} // a tie is half
 int lines=rival->end-rival->b.linesCleared,k=0;float p[B],sum=0;forecastBands(&rival->b,lines,p);
 for(int q=0;q<Q;q++){float at=(q+.5f)/Q;while(k<B-1&&sum+p[k]<at)sum+=p[k++];float f=(at-sum)/p[k];needs[q]=gap+(int)((k+(f>1?1:f))*most(lines)/B)+1;}
 return Q;
}
/* From empty boards a rival with the same network plays the very same game until the first move that differs, so a rule that
   seldom differs wins narrowly by copying. A rival with a network of its own measures strength. */
static int searching; // SEARCH_RIVAL in the environment: the rival is that network with race.c's search
void searcherOpen(const char*);void searcherMove(const void*,int,int,void*);void searcherMiss(const float*,const float*);void searcherWin(const void*,int,int,const int*,int,int,int,void*);
static void moveRival(Side *x,int piece){
 if(done(x))return;
 if(searching){Board a;searcherMove(&x->b,piece,x->end,&a);x->score+=a.score-x->b.score;x->b=a;return;}
 Board c[MAXC];int n=choices(&x->b,piece,c),best=-1;float top=-INFINITY;
 for(int i=0;i<n;i++){int lines=x->end-c[i].linesCleared;float u=c[i].score;if(!c[i].finished&&lines>0){Cache k;c[i].horizon=piecesLeft(c+i,lines);cacheAt=4;u+=1000*cached(c+i,&rivalNet,&k);cacheAt=0;}if(u>top){top=u;best=i;}}
 if(best<0){x->b.finished=1;return;}
 x->score+=c[best].score-x->b.score;x->b=c[best];
}
static void moveSide(Side *x,int piece,int rule,const Side *rival){
 if(done(x))return;
 int needs[Q],n=0,mean;float chance;trained=rule;if(rule>=0)n=needsOf(x,rival,needs);
 if(wide){Board a;searcherWin(&x->b,piece,x->end,needs,n,wide,narrow,&a);x->score+=a.score-x->b.score;x->b=a;return;}
 Board c[MAXC];int best=choose(&x->b,x->end,needs,n,c,choices(&x->b,piece,c),&chance,&mean);if(best<0){x->b.finished=1;return;}
 if(rule>=0){moves++;changed+=best!=mean;}x->score+=c[best].score-x->b.score;x->b=c[best];
}
static void matches(int rule,const char *starts,int first,int count){ // a start is two records with their head starts in `points`
 FILE *f=fopen(starts,"rb");Record r[2];assert(f&&!fseek(f,first*2L*sizeof(Record),SEEK_SET));printf("start,seat,win,score,rival,topped,rival_topped,tetrises,rival_tetrises\n");
 for(int i=0;i<count&&fread(r,sizeof *r,2,f)==2;i++)for(int seat=0;seat<2;seat++){
  if(seat&&!memcmp(r[0].rows,r[1].rows,sizeof r[0].rows)&&r[0].lines==r[1].lines&&r[0].points==r[1].points)break; // the same match again
  Side x[2];for(int k=0;k<2;k++){Record *a=r+(k^seat);x[k]=(Side){boardOf(a->rows),a->lines,a->points};}
  Pieces rng={r[0].game}; // both move on the same piece, neither seeing the other's landing for it
  while(!done(x)||!done(x+1)){int p=nextPiece(&rng);Side was=x[0];moveSide(x,p,rule,x+1);if(rivals)moveRival(x+1,p);else moveSide(x+1,p,-1,&was);}
  printf("%d,%d,%.1f,%d,%d,%d,%d,%d,%d\n",first+i,seat,x[0].score>x[1].score?1:x[0].score<x[1].score?0:.5,x[0].score,x[1].score,x[0].b.finished,x[1].b.finished,x[0].b.tetrises,x[1].b.tetrises);
 }
 fprintf(stderr,"%.1f%% of moves differ from playing for points\n",100.*changed/moves);
}
/* The rival's games alone, from the first board of each start. With the same pieces, two such players make a match. */
static void solo(const char *starts,int first,int count){
 FILE *f=fopen(starts,"rb");Record r[2];assert(f&&!fseek(f,first*2L*sizeof(Record),SEEK_SET));printf("start,tetrises,lines,score,topped,pieces,last_tetris\n");
 for(int i=0;i<count&&fread(r,sizeof *r,2,f)==2;i++){
  Side x={boardOf(r[0].rows),r[0].lines,0};Pieces rng={r[0].game};int pieces=0,last=0;
  while(!done(&x)){int was=x.b.tetrises;moveRival(&x,nextPiece(&rng));pieces++;if(x.b.tetrises>was)last=pieces;}
  printf("%d,%d,%d,%d,%d,%d,%d\n",first+i,x.b.tetrises,x.b.linesCleared,x.score,x.b.finished,pieces,last);
 }
}
/* Both players hold the same board. The lead is what gives one of two independent draws from the forecast an 85% chance to
   end ahead of the other. The landing is printed for that lead, for none, and for being as far behind. */
static void compare(const char *positions,int count){
 FILE *f=fopen(positions,"rb");assert(f);Record r;uint32_t last=-1;int made=0;printf("game,lines,piece,lead,rows,chance_ahead,ahead,chance_level,level,chance_behind,behind\n");
 while(made<count&&fread(&r,sizeof r,1,f)==1){
  if(r.damaged||r.game==last||r.piece<20||r.lines<10)continue;last=r.game;made++; // the first such position of each game
  Side x={boardOf(r.rows),r.lines,0};float p[B],sum=0;forecastBands(&x.b,r.lines,p);int g=0; // chance that the draws differ by less than g bands
  for(;g<B;g++){sum=0;for(int i=0;i<B;i++)for(int j=0;j<B;j++)if(i-j<g)sum+=p[i]*p[j];if(sum>=.85f)break;}
  int lead=g*most(r.lines)/B/20*20,piece=(r.game*2654435761u>>16)%7;Board c[MAXC];int n=choices(&x.b,piece,c);if(!n)continue;
  printf("%u,%d,%d,%d,",r.game,r.lines,piece,lead);for(int i=0;i<20;i++)printf("%03x",r.rows[i]);
  for(int k=0;k<3;k++){Side y=x;y.score=k==0?-lead:k==1?0:lead;int needs[Q],m=needsOf(&x,&y,needs),mean;float chance;int best=choose(&x.b,x.end,needs,m,c,n,&chance,&mean);
   printf(",%.3f,",chance);for(int i=0;i<20;i++)printf("%03x",c[best].rows[i]);printf(":%d",c[best].linesCleared);}
  puts("");
 }
}
int main(int argc,char **argv){
 assert(argc>=6);if(getenv("TRUST")&&strcmp(argv[1],"train"))trust=atof(getenv("TRUST"));if(getenv("WITHIN"))within=atoi(getenv("WITHIN"));openPoints(argv[2],argv[3]);
 if(!strcmp(argv[1],"train")){train(strtoul(argv[4],0,10),atol(argv[5]));return 0;}
 if(!strcmp(argv[1],"check")){
  openTotal(argv[4]);FILE *f=fopen(argv[5],"rb");assert(f&&argc==7);Record r;
  for(int i=0;i<atoi(argv[6])&&fread(&r,sizeof r,1,f)==1;i++){Board b=boardOf(r.rows);float p[B];forecastBands(&b,r.lines,p);for(int j=0;j<B;j++)printf("%.6f%c",p[j],j<B-1?',':'\n');}
  return 0;
 }
 assert(argc>=8);trained=!strcmp(argv[4],"-")?-1:strcmp(argv[4],"0")!=0;
 if(trained>0){FILE *f=fopen(argv[4],"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fread(&told.target,sizeof(Told),1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.target,&slow);}
 if(trained>0&&getenv("SECOND")){FILE *f=fopen(getenv("SECOND"),"rb");assert(f&&fread(&second,sizeof(Net),1,f)==1&&fread(&secondTold,sizeof(Told),1,f)==1&&fgetc(f)==EOF);fclose(f);pair=1;build(&second,&secondTable);cacheAt=3;tabulate(&second,&secondTable);cacheAt=0;}
 if(getenv("RIVAL")){FILE *f=fopen(getenv("RIVAL"),"rb");assert(f&&fread(&rivalNet,sizeof rivalNet,1,f)==1&&fgetc(f)==EOF);fclose(f);rivals=1;build(&rivalNet,&rivalTable);cacheAt=4;tabulate(&rivalNet,&rivalTable);cacheAt=0;}
 if(getenv("SEARCH_RIVAL")){searcherOpen(getenv("SEARCH_RIVAL"));rivals=searching=1;}
 if(!strcmp(argv[1],"solo")){assert(rivals&&argc==9);solo(argv[6],atoi(argv[7]),atoi(argv[8]));return 0;}
 if(getenv("SEARCH_MINE")){sscanf(getenv("SEARCH_MINE"),"%d,%d",&wide,&narrow);assert(rivals&&trained<1);if(!searching)searcherOpen(argv[2]);searcherMiss(spread,bias);}
 if(!strcmp(argv[1],"match")){assert(argc==9);openTotal(argv[5]);matches(trained,argv[6],atoi(argv[7]),atoi(argv[8]));return 0;}
 if(!strcmp(argv[1],"compare")){assert(trained>=0);openTotal(argv[5]);compare(argv[6],atoi(argv[7]));return 0;}
 assert(!strcmp(argv[1],"reach"));printf("game,need,score,topped\n");
 for(int i=atoi(argv[5]);i<atoi(argv[5])+atoi(argv[6]);i++)for(int k=7;k<argc;k++){ // plays on after the need is met or lost
  int need=atoi(argv[k]);Pieces r={3970000000u+i};Game g={.end=130,.need=need};while(!g.b.finished&&g.b.linesCleared<130){float p;g=step1(&g,nextPiece(&r),&p);}
  printf("%d,%d,%d,%d\n",i,need,need-g.need,g.b.finished);
 }
 fprintf(stderr,"%.1f%% of moves differ from playing for points\n",100.*changed/moves);
}
