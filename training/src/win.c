/* 130-line games for two, played to win: each player has a board of their own and the same pieces, and plays until
   130 lines are cleared or the stack is too high. The higher final score wins and a tie is half.

   win check TOTAL RECORDS N                   the forecast's bands for the first N records, to compare with total.py
   win match TOTAL POINTS STARTS FIRST N RULE  games from N uneven starts, RULE against the points player on both sides
   win train TOTAL POINTS SEED UPDATES RECORDS...  see below

   TOTAL is a forecast from total.py export: the chance of each of 64 equal bands of the points still to come.
   POINTS is the 27K network, which plays for points. RULE=win picks the landing likeliest to win, taking the two
   forecasts as independent. RULE=mean picks by the forecast's mean, and RULE=points is the points player again. RULE=FILE:win or
   FILE:mix is a network from `train`, choosing by its chance to win with the correction or without. FILE:mean
   goes by the average points.

   The trained network also sees the rival. Against each of 17 even steps of what its own lines left could pay, it is told
   the chance that the rival ends below that. So everything about the score, the rival's board and the rival's lines
   reaches it as one curve, the forecast from TOTAL. It gives three outputs, about what its own choices lead to: the
   average points still to come, their spread as chances of 0, 400, 800, ..., moved up or down to that average, and a
   correction to the chance to win that those two and the curve give, added to its log odds. All are fitted
   to what follows the best landing for each of the seven next pieces, as in zen.c. The rival is the points player,
   on the same pieces, and its new board after each of them is what the next step is judged against: that is how the
   correction learns what sharing the pieces does. Matches begin at pairs of recorded positions with a head start
   that makes the forecast's chance to win an even draw from 2% to 98%, and one in ten from two empty boards.
   Training starts from POINTSNET, a row-and-column network that plays for points with a clock of 340 pieces. For 300
   updates only the two new outputs are fitted, then everything is. */
#define CACHES 2 // the trained network and the rival's forecast
#ifndef WINLOSS // weight of the chance to win's loss beside the points'
#define WINLOSS 1.f
#endif
#ifndef HEADRATE // the spread's own weights learn this many times faster
#define HEADRATE 10.f
#endif
#ifndef SHARED // how much of the spread's and the correction's losses reach the layers under them
#define SHARED .01f
#endif
#include "net.h"
#include <time.h>
#include <stddef.h>
_Static_assert(SPATIAL&&DELTA==2&&CAP==340&&WIDTH==16&&D==64,"build with make win");
void pointsOpen(const char*);void pointsMove(const Board*,int,int,Board*);
enum {B=64,Atoms=100};
typedef struct {uint32_t game;uint16_t rows[20];uint8_t lines,damaged,topped,slips;int32_t points;uint32_t piece;} Record;
static float bands[D+1][B],atoms[D+1][Atoms];
static int most(int lines){return 1200*((lines+3)/4);}
static Board boardOf(const uint16_t *rows){Board b={0};memcpy(b.rows,rows,sizeof b.rows);for(int i=0;i<20;i++)for(int j=0;j<10;j++)b.cols[j]|=(uint32_t)(rows[i]>>(9-j)&1)<<(19-i);return b;}
static Net forecaster;static Table forecasterTable;static float forecastClock[131][16];
static void openTotal(const char *path){
 float bias[D];FILE *f=fopen(path,"rb");assert(f);
#define READ(x) assert(fread(x,sizeof(x),1,f)==1)
 READ(forecaster.kernel);READ(forecaster.rows);READ(forecaster.cols);READ(forecaster.dense);READ(forecaster.residual);READ(bias);{float w[D+1][B+Atoms];READ(w);for(int i=0;i<=D;i++){memcpy(bands[i],w[i],sizeof bands[i]);memcpy(atoms[i],w[i]+B,sizeof atoms[i]);}}assert(fgetc(f)==EOF);fclose(f);
 for(int n=0;n<=130;n++){ // total.py's clock, with the hidden layer's bias in the input that is always 1
  for(int j=0;j<10;j++){double d=(log1p(n)-j*log(131)/9)/.5;forecastClock[n][j]=exp(-d*d);}
  forecastClock[n][10]=n/130.f;forecastClock[n][11]=1;for(int j=0;j<4;j++)forecastClock[n][12+j]=n%4==j;
 }
 for(int j=0;j<D;j++)forecaster.dense[Spatial+11][j]+=bias[j];
 build(&forecaster,&forecasterTable);cacheAt=1;tabulate(&forecaster,&forecasterTable);cacheAt=0;
}
static void hiddenSums(const Board *b,const Net *net,const float *clock,float *x){ // as cached() in spatial.h, but added to x
 mul(16,D,1,clock,(const float*)(net->dense+Spatial),x);
 for(int y=0;y<18;y++){const float *t=rowShare(b,net,y);
#pragma omp simd
  for(int j=0;j<D;j++)x[j]+=t[j];}
 for(int y=0;y<10;y++){const float *t=colShare(b,net,y);
#pragma omp simd
  for(int j=0;j<D;j++)x[j]+=t[j];}
}
static void forecastBands(Board *b,int lines,float *p){ // p: chance of each band
 Cache c;float x[D]={0};b->finished=0;cacheAt=1;hiddenSums(b,&forecaster,forecastClock[lines],x);cacheAt=0;finish(&forecaster,x,&c);
 memcpy(p,bands[D],B*sizeof *p);mul(D,B,1,c.sum,(const float*)bands,p);
 float top=p[0],sum=0;for(int i=1;i<B;i++)if(p[i]>top)top=p[i];
 for(int i=0;i<B;i++)sum+=p[i]=expf(p[i]-top);
 for(int i=0;i<B;i++)p[i]/=sum;
}
typedef struct {Board b;int end,score;} Side; // end: total lines; score includes the head start
static int done(const Side *x){return x->b.finished||x->b.linesCleared>=x->end;}
/* The chance that the other player ends below each multiple of STEP points, ties counting half, and linear between. */
#define STEP 100
enum {Grid=1200*33/STEP+2};
typedef struct {float below[Grid];int base,sure;} Rival; // sure: finished on `base` points
static void study(Side *x,Rival *r){
 r->base=x->score;r->sure=done(x);if(r->sure)return;
 float p[B];int lines=x->end-x->b.linesCleared;forecastBands(&x->b,lines,p);
 double width=most(lines)/(double)B;
 for(int g=0;g<Grid;g++){double at=g*STEP/width,c=0;int k=at<B?(int)at:B;for(int i=0;i<k;i++)c+=p[i];if(k<B)c+=(at-k)*p[k];r->below[g]=c>1?1:c;}
}
static float beats(const Rival *r,double points){ // the chance that `points` is enough
 double x=points-r->base;if(r->sure)return x>0?1:x<0?0:.5f;
 if(x<=0)return 0;x/=STEP;int g=(int)x;if(g>=Grid-1)return 1;return r->below[g]+(x-g)*(r->below[g+1]-r->below[g]);
}
static float chance(Side *x,const Rival *r,double *mean){
 if(done(x)){*mean=x->score;return beats(r,x->score);}
 float p[B];int lines=x->end-x->b.linesCleared;forecastBands(&x->b,lines,p);
 double width=most(lines)/(double)B,win=0,m=0;
 for(int i=0;i<B;i++){win+=p[i]*beats(r,x->score+(i+.5)*width);m+=p[i]*(i+.5)*width;}
 *mean=x->score+m;return win;
}
// ---------------- the network that sees the rival ----------------
enum {K=17,Atom=400};
typedef struct {float cond[K][D],atoms[D+1][Atoms];} Head;
static struct {Head net,target,m,v;} h;
static int atomsFor(int lines){return most(lines)/Atom+1;}
static void curve(const Rival *r,int score,int lines,float *k){for(int i=0;i<K;i++)k[i]=beats(r,score+i*most(lines)/(K-1.));}
static inline float fastExp(float x){ // within 3e-6, relative
 x=x<-80?-80:x;x*=1.44269504f;float f=x-__builtin_floorf(x);int i=(int)__builtin_floorf(x);
 float y=1+f*(.693147180f+f*(.240226507f+f*(.0555041087f+f*(.00961812911f+f*.00133335581f))));union{int i;float f;}u={.i=(i+127)<<23};return y*u.f;
}
static void soften(int n,float *p){float top=p[0],sum=0;for(int i=1;i<n;i++)top=p[i]>top?p[i]:top;
#pragma omp simd reduction(+:sum)
 for(int i=0;i<n;i++){p[i]=fastExp(p[i]-top);sum+=p[i];}
 sum=1/sum;for(int i=0;i<n;i++)p[i]*=sum;}
static void outputs(const Net *net,const Head *head,const Cache *c,int n,float *p,float *extra){ // extra: the correction to the log odds of winning
 float z[Atoms];memcpy(z,head->atoms[D],sizeof z);mul(D,Atoms,1,c->sum,(const float*)head->atoms,z);soften(n,z);memcpy(p,z,n*sizeof *p);*extra=logit(net,c);
}
/* The trained network keeps the clock of the one it began from, in pieces left. Four cells a piece, ten a line, and about
   60 cells left on the board at the end give the pieces that a board and its lines left come to. Counting the board's cells
   matters: without them clearing a line would seem to cost time and stacking would seem free. */
static int piecesLeft(const Board *b,int lines){int cells=10*lines+60;for(int i=0;i<20;i++)cells-=__builtin_popcount(b->rows[i]);int n=cells/4;return n<1?1:n>CAP?CAP:n;}
static float see(const Board *b,int lines,const float *known,float *p,float *extra){ // known: the curve's share of the hidden layer
 float x[D];Cache c;memcpy(x,known,sizeof x);hiddenSums(b,&s.target,basis[piecesLeft(b,lines)],x);
 float v=finish(&s.target,x,&c);outputs(&s.target,&h.target,&c,atomsFor(lines),p,extra);return 1000*v;
}
static void knowing(const Rival *r,int score,int lines,float *known){float k[K];curve(r,score,lines,k);memset(known,0,D*sizeof *known);mul(K,D,1,k,(const float*)h.target.cond,known);}
enum {BYWIN,BYMIX,BYMEAN};static int by=BYWIN; // see RULE
/* What each atom is worth against the rival, from Pad atoms below the lowest to as many above the highest. */
enum {Pad=10};
static void price(const Rival *r,int score,int n,float *worth){for(int j=-Pad;j<n+Pad;j++)worth[j+Pad]=beats(r,score+Atom*j);}
static float mixed(const float *p,int n,const float *worth,float mean){ // p, moved so that its average is `mean`, against the rival
 float now=0,a=0,b=0;
#pragma omp simd reduction(+:now)
 for(int j=0;j<n;j++)now+=p[j]*j;
 float at=mean/Atom-now;at=at<-Pad+1?-Pad+1:at>Pad-1.01f?Pad-1.01f:at;int k=(int)floorf(at);float f=at-k;worth+=Pad+k;
#pragma omp simd reduction(+:a,b)
 for(int j=0;j<n;j++){a+=p[j]*worth[j];b+=p[j]*worth[j+1];}
 return a+f*(b-a);
}
static float corrected(float v,float extra){v=v<1e-5f?1e-5f:v>1-1e-5f?1-1e-5f:v;return 1/(1+(1-v)/v*expf(-extra));}
/* The best landing for `piece`. Ties, as when a match is decided, go to the most points.
   `bold` says how far to trust the differences between landings' spreads. At 0 every landing is given the spread of the one
   with the most points, moved to its own average, which is playing for points. At 1 each has its own. Searching for the
   likeliest win among 35 landings finds the errors in their spreads as readily as real chances, so training raises it slowly. */
static float bold=1;static int borrow; // borrow: take the spreads from TOTAL's forecast of a points player instead
static int choose(const Side *x,int piece,const Rival *r,Board *c){
 static float p[MAXC][Atoms];float mean[MAXC],extra[MAXC],known[5][D],worth[5][Atoms+2*Pad],top=-INFINITY;int n=choices(&x->b,piece,c),m[MAXC],ready=0,best=-1;
 for(int i=0;i<n;i++){
  int cleared=c[i].linesCleared-x->b.linesCleared,score=x->score+c[i].score-x->b.score,lines=x->end-c[i].linesCleared;mean[i]=score;m[i]=0;
  if(!c[i].finished&&lines>0){
   m[i]=atomsFor(lines);if(!(ready>>cleared&1)){ready|=1<<cleared;knowing(r,score,lines,known[cleared]);price(r,score,Atoms,worth[cleared]);}
   mean[i]+=see(c+i,lines,known[cleared],p[i],extra+i);
   if(borrow){Cache k;float z[D]={0};cacheAt=1;hiddenSums(c+i,&forecaster,forecastClock[lines],z);cacheAt=0;finish(&forecaster,z,&k);
    float q[Atoms];memcpy(q,atoms[D],sizeof q);mul(D,Atoms,1,k.sum,(const float*)atoms,q);soften(m[i],q);memcpy(p[i],q,sizeof q);}
  }
  if(mean[i]>top){top=mean[i];best=i;}
 }
 if(by==BYMEAN||best<0||!m[best])return best;
 int safe=best;top=-INFINITY;
 for(int i=0;i<n;i++){
  int cleared=c[i].linesCleared-x->b.linesCleared,score=x->score+c[i].score-x->b.score;float u;
  if(!m[i])u=beats(r,score);
  else{
   float v=mixed(p[i],m[i],worth[cleared],mean[i]-score);if(by==BYWIN)v=corrected(v,extra[i]);
   u=bold<1?bold*v+(1-bold)*mixed(p[safe],m[safe],worth[cleared],mean[i]-score):v;
  }
  u+=1e-7f*mean[i];if(u>top){top=u;best=i;}
 }
 return best;
}
static void openTrained(const char *path){FILE *f=fopen(path,"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fread(&h.target,sizeof(Head),1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.target,&slow);}
static void saveTrained(const char *path){char tmp[200];sprintf(tmp,"%s.tmp",path);FILE *f=fopen(tmp,"wb");assert(f&&fwrite(&s.target,sizeof(Net),1,f)==1&&fwrite(&h.target,sizeof(Head),1,f)==1&&!fclose(f)&&!rename(tmp,path));}
enum {POINTS,MEAN,WIN,TRAINED};
static long moves,changed; // changed: moves where winning and points disagree, by the same forecast
static void moveSide(Side *x,int piece,int rule,Side *other){
 if(done(x))return;
 if(rule==POINTS){Board a;pointsMove(&x->b,piece,x->end,&a);x->score+=a.score-x->b.score;x->b=a;return;}
 if(rule==TRAINED){Rival r;study(other,&r);Board c[MAXC];int k=choose(x,piece,&r,c);if(k<0){x->b.finished=1;return;}moves++;x->score+=c[k].score-x->b.score;x->b=c[k];return;}
 Board c[MAXC];int n=choices(&x->b,piece,c),best=-1,byMean=-1;double top=-INFINITY,topMean=-INFINITY;Rival r;if(rule==WIN)study(other,&r);
 for(int i=0;i<n;i++){
  Side y={c[i],x->end,x->score+c[i].score-x->b.score};double mean,u;
  if(rule==WIN)u=chance(&y,&r,&mean)+1e-7*mean;else{Rival none={.sure=1};chance(&y,&none,&mean);u=mean;}
  if(u>top){top=u;best=i;}if(mean>topMean){topMean=mean;byMean=i;}
 }
 if(best<0){x->b.finished=1;return;}
 moves++;changed+=best!=byMean;
 x->score+=c[best].score-x->b.score;x->b=c[best];
}
// Both move on the same piece, neither seeing the other's landing for it.
static double game(Side a,int ruleA,Side b,int ruleB,uint32_t seed,int *scoreA,int *scoreB){
 Pieces rng={seed};
 while(!done(&a)||!done(&b)){int p=nextPiece(&rng);Side was=a;moveSide(&a,p,ruleA,&b);moveSide(&b,p,ruleB,&was);}
 *scoreA=a.score;*scoreB=b.score;return a.score>b.score?1:a.score<b.score?0:.5;
}
// ---------------- training ----------------
enum {Streams=64,N=1000};
typedef struct {Side me,rival;Pieces rng;} Match;
typedef struct {Board b;float known[K],y[Atoms],mean,win,odds;int n;} Example; // odds: the log odds of winning before the correction
static Match live[Streams];static Example buf[N];static Record *pool;static long pooled;static Pieces dice;static int cursor;
static int warming; // the first updates fit only the new outputs, to play by the points output
static double lossPoints,lossSpread,lossWin,ended,won;
static float fair(Side *x,const Rival *r){double m;return chance(x,r,&m);}
static void begin(Match *m){
 Record *a=pool+(long)(uniform(&dice)*pooled),*b;int near=uniform(&dice)<.7;
 do b=pool+(long)(uniform(&dice)*pooled);while(b->game==a->game||(near&&abs(a->lines-b->lines)>10));
 if(uniform(&dice)<.1){m->me=m->rival=(Side){{{0}},130,0};}
 else{m->me=(Side){boardOf(a->rows),a->lines,0};m->rival=(Side){boardOf(b->rows),b->lines,0};}
 m->rng.state=(uint32_t)(uniform(&dice)*4294967296.);
 double want=.02+.96*uniform(&dice);int low=-40000,high=40000;Rival r;study(&m->rival,&r); // my head start, by halving
 while(high-low>20){int mid=low+(high-low)/2;m->me.score=mid;if(fair(&m->me,&r)<want)low=mid;else high=mid;}
 m->me.score=high/20*20;
}
static void place(const float *p,int n,double points,float weight,float *y){ // adds weight x p, moved up by points, to y
 double at=points/Atom;int k=(int)at;float f=at-k;
 for(int i=0;i<n;i++){int j=i+k;if(j>=Atoms)j=Atoms-1;y[j]+=weight*p[i]*(1-f);if(f>0)y[j+1<Atoms?j+1:j]+=weight*p[i]*f;}
}
#ifndef TRACE
#define TRACE .875f
#endif
static float oddsOf(const float *p,int n,const Rival *r,int score,float mean){
 float worth[Atoms+2*Pad];price(r,score,n,worth);float v=mixed(p,n,worth,mean);v=v<1e-5f?1e-5f:v>1-1e-5f?1-1e-5f:v;return logf(v/(1-v));
}
static void collect(void){
 static float V[N][Atoms],W[N],M[N];static double gain[N];static int over[N];
 for(int i=0;i<N;i++){
  Match *m=live+cursor;cursor=(cursor+1)%Streams;Example *e=buf+i;Side was=m->me;Rival r;study(&m->rival,&r);
  int lines=was.end-was.b.linesCleared;float known[D];e->b=was.b;e->b.horizon=piecesLeft(&was.b,lines);e->n=atomsFor(lines);curve(&r,was.score,lines,e->known);
  knowing(&r,was.score,lines,known);M[i]=see(&e->b,lines,known,V[i],W+i);e->odds=oddsOf(V[i],e->n,&r,was.score,M[i]);W[i]=1/(1+expf(-W[i]-e->odds));memset(e->y,0,sizeof e->y);e->win=e->mean=0;
  int drawn=nextPiece(&m->rng);Side mine=was,theirs=m->rival;
  for(int p=0;p<7;p++){
   Board c[MAXC];int k=choose(&was,p,&r,c);Side a=was,b=m->rival;moveSide(&b,p,POINTS,0);
   if(k<0)a.b.finished=1;else{a.score+=c[k].score-was.b.score;a.b=c[k];}
   Rival q;study(&b,&q);double got=a.score-was.score;e->mean+=got/7;
   if(done(&a)){float one=1;place(&one,1,got,1/7.f,e->y);e->win+=beats(&q,a.score)/7;}
   else{float P[Atoms],w;int l=a.end-a.b.linesCleared;knowing(&q,a.score,l,known);float mean=see(&a.b,l,known,P,&w);w=1/(1+expf(-w-oddsOf(P,atomsFor(l),&q,a.score,mean)));e->mean+=mean/7;place(P,atomsFor(l),got,1/7.f,e->y);e->win+=w/7;}
   if(p==drawn){mine=a;theirs=b;}
  }
  gain[i]=mine.score-was.score;over[i]=done(&mine);m->me=mine;m->rival=theirs;
  if(over[i]){study(&theirs,&r);won+=beats(&r,mine.score);ended++;begin(m);}
 }
 for(int i=N-1;i>=0;i--){int k=i+Streams;if(over[i]||k>=N)continue;
  float d[Atoms];for(int j=0;j<buf[k].n;j++)d[j]=buf[k].y[j]-V[k][j];place(d,buf[k].n,gain[i],TRACE,buf[i].y);buf[i].win+=TRACE*(buf[k].win-W[k]);buf[i].mean+=TRACE*(buf[k].mean-M[k]);}
}
static void fit(void){
 const float rate=learningRate;
 for(int epoch=0;epoch<3;epoch++){
  for(int i=0;i<N;i++){int k=i+(int)(uniform(&dice)*(N-i));Example t=buf[i];buf[i]=buf[k];buf[k]=t;}
  for(int i=0;i<N;i+=100){
   static Table dt;static Net g;static Head q;memset(&dt,0,sizeof dt);memset(&g,0,sizeof g);memset(&q,0,sizeof q);
   for(int j=i;j<i+100;j++){
    Example *e=buf+j;Cache c;Base z;float p[Atoms],w,dh[D]={0};
    prepare(&e->b,&s.net,&online,&z,&c);mul(K,D,1,e->known,(const float*)h.net.cond,z.h);float v=finish(&s.net,z.h,&c)-.001f*e->mean;outputs(&s.net,&h.net,&c,e->n,p,&w);w=1/(1+expf(-w-e->odds));
    float d[Atoms]={0},f=WINLOSS*(w-e->win);for(int a=0;a<e->n;a++)d[a]=p[a]-e->y[a];
    if(!epoch){lossPoints+=1e6*v*v;for(int a=0;a<e->n;a++)lossSpread-=e->y[a]*logf(p[a]+1e-9f);lossWin+=(w-e->win)*(w-e->win);}
    for(int a=0;a<D;a++){for(int b=0;b<e->n;b++){dh[a]+=SHARED*d[b]*h.net.atoms[a][b];q.atoms[a][b]+=d[b]*c.sum[a];}dh[a]+=SHARED*f*s.net.win[a]+v*s.net.out[a];g.win[a]+=f*c.sum[a];g.out[a]+=v*c.sum[a];}
    for(int b=0;b<e->n;b++)q.atoms[D][b]+=d[b];g.win[D]+=f;g.out[D]+=v;
    backSum(&c,dh,&g,&dt,&e->b);
    for(int a=0;a<K;a++)for(int b=0;b<D;b++)q.cond[a][b]+=e->known[a]*dh[b];
   }
   kernelGradient(&g,&dt);
   if(warming){memset(g.kernel,0,offsetof(Net,win));}update(&g);
   learningRate*=HEADRATE;for(int j=warming?K*D:0;j<(int)(sizeof(Head)/4);j++){if(j==K*D)learningRate=rate*HEADRATE;else if(!j)learningRate=rate;step((float*)&h.net+j,(float*)&h.m+j,(float*)&h.v+j,((float*)&q)[j]);}
   learningRate=rate;
  }
 }
 ema();for(int j=0;j<(int)(sizeof(Head)/4);j++){float *x=(float*)&h.target+j;*x+=FOLLOW*(((float*)&h.net)[j]-*x);}
}
static int modeOf(const char *x){static const char *names[]={"win","mix","mean"};for(int i=0;i<3;i++)if(!strcmp(x,names[i]))return i;abort();}
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+1e-9*t.tv_nsec;}
static void train(char **argv,int files){
 pointsOpen(argv[3]);unsigned seed=strtoul(argv[4],0,10);long updates=atol(argv[5]);dice.state=seed*2654435761u;
 for(int i=0;i<files;i++){FILE *f=fopen(argv[6+i],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f)/sizeof(Record);rewind(f);pool=realloc(pool,(pooled+n)*sizeof(Record));assert(pool&&fread(pool+pooled,sizeof(Record),n,f)==(size_t)n);pooled+=n;fclose(f);}
 FILE *f=fopen(getenv("POINTSNET"),"rb");assert(f&&fread(&s.net,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);
 for(int i=0;i<=D;i++)for(int j=0;j<Atoms;j++)h.net.atoms[i][j]=.02f*(uniform(&dice)-.5f);
 for(int j=0;j<=D;j++)s.net.win[j]=0;
 if(getenv("FROM")){openTrained(getenv("FROM"));s.net=s.target;h.net=h.target;}
 s.target=s.net;h.target=h.net;build(&s.net,&online);build(&s.target,&slow);
 for(int i=0;i<Streams;i++)begin(live+i);
 char name[80];sprintf(name,"log-%u.csv",seed);FILE *log=fopen(name,"w");assert(log);fprintf(log,"update,seconds,matches,won,points_error,spread_loss,win_error\n");double start=now();
 for(long u=1;u<=updates;u++){
  double left=1-(u-1.)/updates;learningRate=baseRate*(left>.25?1:.03+.97*left/.25);warming=!getenv("FROM")&&u<=300;
  by=getenv("BY")?modeOf(getenv("BY")):warming?BYMEAN:u<=1000?BYMIX:BYWIN;
  collect();fit();
  if(u%50==0){fprintf(log,"%ld,%.0f,%.0f,%.4f,%.0f,%.4f,%.4f\n",u,now()-start,ended,won/(ended?ended:1),sqrt(lossPoints/N/50),lossSpread/N/50,sqrt(lossWin/N/50));fflush(log);ended=won=lossPoints=lossSpread=lossWin=0;}
  if(u%500==0||u==updates){sprintf(name,"win-%u.bin",seed);saveTrained(name);}
 }
}
int main(int argc,char **argv){
 initTables();initBasis();assert(argc>=5);openTotal(argv[2]);
 if(!strcmp(argv[1],"check")){
  FILE *f=fopen(argv[3],"rb");assert(f);Record r;
  for(int i=0;i<atoi(argv[4])&&fread(&r,sizeof r,1,f)==1;i++){Board b=boardOf(r.rows);float p[B];forecastBands(&b,r.lines,p);for(int j=0;j<B;j++)printf("%.6f%c",p[j],j<B-1?',':'\n');}
  return 0;
 }
 if(!strcmp(argv[1],"train")){assert(argc>=7);train(argv,argc-6);return 0;}
 assert(!strcmp(argv[1],"match")&&argc==8);pointsOpen(argv[3]);
 char *colon=strchr(argv[7],':');if(colon){*colon=0;by=modeOf(colon+1);if(getenv("BOLD"))bold=atof(getenv("BOLD"));borrow=getenv("BORROW")!=0;openTrained(argv[7]);}
 int rule=colon?TRAINED:!strcmp(argv[7],"win")?WIN:!strcmp(argv[7],"mean")?MEAN:POINTS,first=atoi(argv[5]);
 FILE *f=fopen(argv[4],"rb");assert(f&&!fseek(f,first*2L*sizeof(Record),SEEK_SET));Record r[2];
 // A start is two records, with the head start in points in `points`, and the seed of its pieces in the first one's `game`.
 printf("start,seat,win,score,rival\n");
 for(int i=0;i<atoi(argv[6])&&fread(r,sizeof *r,2,f)==2;i++)for(int seat=0;seat<2;seat++){
  Side x[2];for(int k=0;k<2;k++)x[k]=(Side){boardOf(r[k].rows),r[k].lines,r[k].points};
  int mine,theirs;double w=game(x[seat],rule,x[!seat],POINTS,r[0].game,&mine,&theirs);
  printf("%d,%d,%.1f,%d,%d\n",first+i,seat,w,mine,theirs);
 }
 fprintf(stderr,"%ld moves, %.2f%% differ from the forecast's best mean\n",moves,100.*changed/(moves?moves:1));
}
