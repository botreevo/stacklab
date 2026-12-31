/* Learning to steer: from random weights, a network of the row-and-column shape learns to reach a target board (PLAN.md,
   "Learning to steer before learning to play"). Afterwards the target is taken away and selfprice.c trains the same weights to play.

   steer train SEED UPDATES KEEP     resumable: the same command carries on.
   steer play MODEL OUT SEED HOW     the weights for selfprice's both:OUT. HOW is what the target's weights become: blank or same, see player
   steer test MODEL GAMES [SHOW]     new targets, against always taking the landing nearest to the target. SHOW=n draws n of them

   Every filter sees the same 4x3 window of the board and of the target, so it can tell them apart cell by cell. That adds 12 weights a filter.
   The clock's inputs hold the pieces left, up to Far. With k left the first output is the cells that will differ at the end, in tens, and the
   second the log-odds that none will. Play takes the landing with the least cells less Exact times the chance of a match.
     value(board, target, k) = mean over the next piece of the best landing's value(landing, target, k-1),  and at 0 the count itself
   That holds for any target, so half of what is learned from has the board really reached, some pieces on, put in the target's place.

   Targets are boards that a game went on to reach from the start: K pieces by a simple player with tastes of its own (Taste). K is drawn up to
   a longest that grows from 3 to Far over the first half of the training. No other network and nobody's boards are used. */
#include <stddef.h>
#include <unistd.h>
#pragma push_macro("main")
#define main unused_main
#include "zen.c"
#pragma pop_macro("main")
#if !SPATIAL || DEEP || SEES || CAP!=1 || SWIFT>1 || H%16
#error "steer.c is for the plain row-and-column shape with CAP=1 and WIDTH a multiple of 16"
#endif
enum {Far=20,Games=100,Rounds=N/2/Games,Past=N/2};
static const float Exact=.4f,Dead=8; // tens of cells
typedef float Aim[Bits][H];
static struct {Aim net,target,m,v;} aim;
typedef struct {float b[Patterns][H],t[Patterns][H];} Views; // the filters' sums for a window of the board, with the bias, and of the target
static Views seen __attribute__((aligned(64))),known __attribute__((aligned(64))); // the learner's and the playing network's
static float clocks[Far+1][INPUTS];
static void sums(float t[Patterns][H],const float k[][H],const float *bias){
 for(int j=0;j<H;j++)t[0][j]=bias?bias[j]:0;
 for(int p=1;p<Patterns;p++){const float *a=t[p&(p-1)],*w=k[__builtin_ctz(p)];
#pragma omp simd
  for(int j=0;j<H;j++)t[p][j]=a[j]+w[j];}
}
static void views(Views *v,const Net *n,const Aim *a){sums(v->b,n->kernel,n->kernel[Bits]);sums(v->t,*a,0);}
static int apart(const Board *a,const Board *b){int n=0;for(int i=0;i<20;i++)n+=__builtin_popcount(a->rows[i]^b->rows[i]);return n;}
static int cellsOf(const Board *b){int n=0;for(int i=0;i<20;i++)n+=__builtin_popcount(b->rows[i]);return n;}
// ---------------- the network with a target ----------------
typedef struct {float target[18][10][H],cells[18][10*H],rows[18*R],cols[10*C],h[D];Board b;} Ground;
static void ground(const Board *b,const Board *t,int k,const Net *net,const Views *v,Ground *z,Cache *c){
 float columns[10][18*H];z->b=*b;
 for(int y=0;y<18;y++)for(int x=0;x<10;x++){
  const float *p=v->b[window(b,y,x)],*q=v->t[window(t,y,x)];float *o=z->cells[y]+x*H;memcpy(z->target[y][x],q,sizeof z->target[y][x]);
#pragma omp simd
  for(int j=0;j<H;j++)o[j]=act(p[j]+q[j]);
  memcpy(columns[x]+y*H,o,H*sizeof(float));
 }
 for(int y=0;y<18;y++){memcpy(z->rows+y*R,net->rows[10*H],sizeof net->rows[0]);mul(10*H,R,1,z->cells[y],(const float*)(net->rows+0),z->rows+y*R);}
 for(int x=0;x<10;x++){memcpy(z->cols+x*C,net->cols[18*H],sizeof net->cols[0]);mul(18*H,C,1,columns[x],(const float*)(net->cols+0),z->cols+x*C);}
 activate(18*R,z->rows,c->x);activate(10*C,z->cols,c->x+18*R);memcpy(c->x+Spatial,clocks[k],sizeof clocks[k]);
 memset(z->h,0,sizeof z->h);mul(F,D,1,c->x,(const float*)(net->dense+0),z->h);
}
// A landing, by the windows where it differs from the ground.
static float reached(const Ground *z,const Board *b,const Net *net,const Views *v,Cache *c){
 float cols[10*C],h[D];int used=0;memcpy(cols,z->cols,sizeof cols);memcpy(h,z->h,sizeof h);
 uint32_t was[21],is[21];for(int y=0;y<21;y++){was[y]=row(&z->b,y);is[y]=row(b,y);}
 for(int y=0;y<18;y++){
  uint32_t d=(was[y]^is[y])|(was[y+1]^is[y+1])|(was[y+2]^is[y+2])|(was[y+3]^is[y+3]);if(!d)continue;
  float r[R],u[R],w[R];memcpy(r,z->rows+y*R,sizeof r);
  for(int x=0;x<10;x++)if(d>>x&7){
   const float *p=v->b[(is[y]>>x&7)|(is[y+1]>>x&7)<<3|(is[y+2]>>x&7)<<6|(is[y+3]>>x&7)<<9],*q=z->target[y][x],*o=z->cells[y]+x*H;float e[H];
#pragma omp simd
   for(int j=0;j<H;j++)e[j]=act(p[j]+q[j])-o[j];
   mul(H,R,1,e,(const float*)(net->rows+x*H),r);mul(H,C,1,e,(const float*)(net->cols+y*H),cols+x*C);used|=1<<x;
  }
  activate(R,r,w);activate(R,z->rows+y*R,u);for(int i=0;i<R;i++)w[i]-=u[i];
  mul(R,D,1,w,(const float*)(net->dense+y*R),h);
 }
 for(int x=0;x<10;x++)if(used>>x&1){
  float u[C],w[C];activate(C,cols+x*C,w);activate(C,z->cols+x*C,u);for(int i=0;i<C;i++)w[i]-=u[i];
  mul(C,D,1,w,(const float*)(net->dense+18*R+x*C),h);
 }
 return finish(net,h,c);
}
static float sigmoid(float z){return 1/(1+expf(-z));}
typedef struct {float cells,match;} Hope;
static Hope end(const Board *b,const Board *t){if(b->finished)return (Hope){Dead,0};int n=apart(b,t);return (Hope){n*.1f,n==0};}
// The best landing of a piece with k left after it.
static Hope bestLanding(const Board *b,const Board *t,int piece,int k,const Ground *z,const Net *net,const Views *v,Board *out){
 Board c[MAXC];int n=choices(b,piece,c),at=-1;float low=INFINITY;Hope best={Dead,0};
 for(int i=0;i<n;i++){
  if(c[i].finished)continue;
  Hope x;if(k){Cache a;x.cells=reached(z,c+i,net,v,&a);x.match=sigmoid(logit(net,&a));}else x=end(c+i,t);
  float s=x.cells-Exact*x.match;if(s<low){low=s;at=i;best=x;}
 }
 if(at<0){*out=*b;out->finished=1;return best;}
 *out=c[at];out->score=out->linesCleared=out->tetrises=0;
 if(k)best.cells=fminf(Dead,fmaxf(0,best.cells));
 return best;
}
// ---------------- simple players for the targets ----------------
typedef struct {float hole,bump,high,deep,line,well,luck;int column;} Taste; // column: where the well is kept, -1 for none
static Taste taste(Pieces *r){
 Taste t;t.hole=expf(3.5f*uniform(r)-1);t.bump=expf(3*uniform(r)-2);t.high=.6f*uniform(r);t.deep=expf(2*uniform(r)-2);t.line=4*uniform(r)-2;
 double u=uniform(r);t.column=u<.35?-1:u<.65?0:u<.95?9:(int)(10*uniform(r));t.well=t.column<0?0:expf(3*uniform(r)-1);
 t.luck=uniform(r)<.5?0:expf(3*uniform(r)-1);return t; // luck: how untidily it plays
}
static float dislike(const Board *b,const Taste *t,int lines){
 int h[10],holes=0,high=0;float bump=0,deep=0;
 for(int j=0;j<10;j++){h[j]=bitLength(b->cols[j]);holes+=h[j]-__builtin_popcount(b->cols[j]);if(j!=t->column)high+=h[j];}
 int last=-1;for(int j=0;j<10;j++){if(j==t->column)continue;if(last>=0){int d=abs(h[j]-h[last]);bump+=d;if(d>2)deep+=d-2;}last=j;}
 return t->hole*holes+t->bump*bump+t->high*high+t->deep*deep+(t->column<0?0:t->well*h[t->column])-t->line*lines*(lines==4?4:1);
}
static Board simple(const Board *b,int piece,const Taste *t,Pieces *r){
 Board c[MAXC];int n=choices(b,piece,c),at=-1;float low=INFINITY;
 for(int i=0;i<n;i++){if(c[i].finished)continue;float x=dislike(c+i,t,c[i].linesCleared-b->linesCleared)-(t->luck?t->luck*logf(-logf(uniform(r)*.999998+1e-6))*-1:0);if(x<low){low=x;at=i;}}
 if(at<0){Board a=*b;a.finished=1;return a;}
 c[at].score=c[at].linesCleared=c[at].tetrises=0;return c[at];
}
// A board that a game reaches from b in k pieces. 0 if it died, several times over.
static int target(const Board *b,int k,Pieces *r,Board *t){
 for(int tries=0;tries<5;tries++){Taste a=taste(r);*t=*b;for(int i=0;i<k&&!t->finished;i++)*t=simple(t,nextPiece(r),&a,r);if(!t->finished)return 1;}
 return 0;
}
// ---------------- training ----------------
typedef struct {Board b,t;int k;float cells,match;} Lesson;
typedef struct {Board path[Far+1],t;int all,at;Pieces r;Board crowd;Taste taste;int age;} Game;
static struct {Game g[Games];Lesson past[8192];long pasts,learned,done;Pieces dice;double seconds;} w;
static Lesson book[N];static double offCells,offMatch;
static int longest(double through){return 3+(int)((Far-3)*fmin(1,through/.5)+1e-9);}
// Another simple game goes on beside each stream, for boards to start from.
static void stroll(Game *g,int pieces){
 while(pieces--){
  if(!g->age--||g->crowd.finished){g->crowd=(Board){0};g->taste=taste(&g->r);g->age=20+(int)(180*uniform(&g->r));}
  g->crowd=simple(&g->crowd,nextPiece(&g->r),&g->taste,&g->r);
 }
}
static void set(Game *g,int far){
 stroll(g,3);
 for(;;){
  Board b=g->path[g->at];if(b.finished||uniform(&g->r)<.5)b=g->crowd;
  g->at=0;g->all=2+(int)((far-1)*uniform(&g->r));g->path[0]=b;
  if(!b.finished&&target(&b,g->all,&g->r,&g->t))return;
  g->crowd=(Board){0};g->path[0]=g->crowd;
 }
}
static Hope expect(const Board *b,const Board *t,int k,Board next[7]){ // k pieces left, the coming one included
 static PERTHREAD Ground z;Cache c;if(k>1)ground(b,t,k-1,&s.target,&known,&z,&c);
 Hope all={0,0};for(int p=0;p<7;p++){Hope x=bestLanding(b,t,p,k-1,&z,&s.target,&known,next+p);all.cells+=x.cells/7;all.match+=x.match/7;}
 return all;
}
static void collectAims(int far){
 for(int round=0;round<Rounds;round++){
  EACH(j,Games,"omp for schedule(dynamic,1)"){
   Game *g=w.g+j;Board next[7];if(g->at==g->all||g->path[g->at].finished)set(g,far);
   Board *b=g->path+g->at;int k=g->all-g->at;Hope x=expect(b,&g->t,k,next);
   book[round*Games+j]=(Lesson){*b,g->t,k,x.cells,x.match};g->path[++g->at]=next[nextPiece(&g->r)];
  }DONE
  for(int j=0;j<Games;j++){Game *g=w.g+j;int n=g->at;if(n<g->all&&!g->path[n].finished)continue;if(g->path[n].finished)n--;
   for(int i=0;i<n;i++){int to=i+1+(int)(uniform(&w.dice)*(n-i));w.past[w.pasts++%8192]=(Lesson){g->path[i],g->path[to],to-i,0,0};}}
 }
 long have=w.pasts<8192?w.pasts:8192;if(have)for(int i=N/2;i<N;i++)book[i]=w.past[(long)(uniform(&w.dice)*have)];else memcpy(book+N/2,book,sizeof book/2);
 EACH(i,N/2,"omp for schedule(dynamic,4)"){Lesson *l=book+N/2+i;Board next[7];Hope x=expect(&l->b,&l->t,l->k,next);l->cells=x.cells;l->match=x.match;}DONE
}
typedef struct {float b[Patterns][H],t[Patterns][H];} Slopes; // by pattern, of the sums before activation
static void backAim(Cache *c,const Ground *z,float e,float d,Net *g,Slopes *dt,const Board *b,const Board *t){
 float dh[D],db[D],dx[F]={0};g->out[D]+=e;g->win[D]+=d;
 for(int j=0;j<D;j++){g->out[j]+=e*c->sum[j];g->win[j]+=d*c->sum[j];dh[j]=e*s.net.out[j]+d*s.net.win[j];}
 for(int j=0;j<D;j++){db[j]=dh[j]*deriv(c->branch[j]);g->residual[D][j]+=db[j];}
 mul(D,D,1,db,(const float*)(transposed.residual+0),dh);
 for(int j=0;j<D;j++)dh[j]*=deriv(c->h[j]);
 for(int i=0;i<D;i++)mul(1,D,1,c->h+i,db,g->residual[i]);
 for(int i=0;i<F;i++)mul(1,D,1,c->x+i,dh,g->dense[i]);
 mul(D,F,1,dh,(const float*)(transposed.dense+0),dx);
 for(int i=0;i<Spatial;i++)dx[i]*=c->x[i]>0?1:LEAK;
 for(int i=0;i<18*R;i++)g->rows[10*H][i%R]+=dx[i];
 for(int x=0;x<10;x++)for(int i=0;i<C;i++)g->cols[18*H][i]+=dx[18*R+x*C+i];
 float cells[18][10*H],columns[10][18*H];for(int x=0;x<10;x++)for(int y=0;y<18;y++)memcpy(columns[x]+y*H,z->cells[y]+x*H,H*sizeof(float));
 for(int i=0;i<10*H;i++)mul(18,R,10*H,(const float*)z->cells+i,dx,g->rows[i]);
 for(int i=0;i<18*H;i++)mul(10,C,18*H,(const float*)columns+i,dx+18*R,g->cols[i]);
 memset(cells,0,sizeof cells);memset(columns,0,sizeof columns);
 for(int y=0;y<18;y++)mul(R,10*H,1,dx+y*R,(const float*)(transposed.rows+0),cells[y]);
 for(int x=0;x<10;x++)mul(C,18*H,1,dx+18*R+x*C,(const float*)(transposed.cols+0),columns[x]);
 for(int y=0;y<18;y++)for(int x=0;x<10;x++){
  float *p=dt->b[window(b,y,x)],*q=dt->t[window(t,y,x)];const float *o=z->cells[y]+x*H;
#pragma omp simd
  for(int k=0;k<H;k++){float a=(cells[y][x*H+k]+columns[x][y*H+k])*(o[k]>0?1:LEAK);p[k]+=a;q[k]+=a;}
 }
}
static void fold(float d[Patterns][H],float g[][H],float *bias){ // d is spent
 for(int p=Patterns-1;p>0;p--){int i=31-__builtin_clz(p);
#pragma omp simd
  for(int j=0;j<H;j++){g[i][j]+=d[p][j];d[p^1<<i][j]+=d[p][j];}}
 if(bias)for(int j=0;j<H;j++)bias[j]+=d[0][j];
}
static void slopes(const Lesson *l,Net *g,Slopes *dt,double *off){
 static PERTHREAD Ground z;Cache c;ground(&l->b,&l->t,l->k,&s.net,&seen,&z,&c);
 float a=finish(&s.net,z.h,&c)-l->cells,d=sigmoid(logit(&s.net,&c))-l->match;off[0]+=a*a;off[1]+=d*d;backAim(&c,&z,a,d,g,dt,&l->b,&l->t);
}
static void learnAims(void){
 static Net gs[THREADS];static Slopes dts[THREADS];static Aim ga;double off[THREADS][2]={{0}};
 for(int epoch=0;epoch<3;epoch++){
  for(int i=0;i<N;i++){int k=i+(int)(uniform(&shuffle)*(N-i));Lesson t=book[i];book[i]=book[k];book[k]=t;}
  for(int i=0;i<N;i+=100){
   EACH(part,THREADS,"omp for schedule(static,1)"){
    memset(gs+part,0,sizeof(Net));memset(dts+part,0,sizeof(Slopes));double o[2]={0};
    for(int j=i+part*100/THREADS;j<i+(part+1)*100/THREADS;j++)slopes(book+j,gs+part,dts+part,o);
    if(!epoch){off[part][0]+=o[0];off[part][1]+=o[1];}
   }
   for(int k=1;k<THREADS;k++){float *a=(float*)gs,*b=(float*)(gs+k),*c=(float*)dts,*d=(float*)(dts+k);
    _Pragma("omp for schedule(static)") for(int j=0;j<(int)(sizeof(Net)/4);j++)a[j]+=b[j];
    _Pragma("omp for schedule(static)") for(int j=0;j<(int)(sizeof(Slopes)/4);j++)c[j]+=d[j];}
   DONE
   memset(ga,0,sizeof ga);fold(dts->b,gs->kernel,gs->kernel[Bits]);fold(dts->t,ga,0);
   for(int p=0;p<Bits;p++)for(int j=0;j<H;j++)step(&aim.net[p][j],&aim.m[p][j],&aim.v[p][j],ga[p][j]);
   update(gs);views(&seen,&s.net,&aim.net);
  }
 }
 for(int k=0;k<THREADS;k++){offCells+=off[k][0];offMatch+=off[k][1];}
 float *a=(float*)&s.target,*b=(float*)&s.net;for(int i=0;i<(int)(sizeof(Net)/4);i++)a[i]+=(FOLLOW)*(b[i]-a[i]);
 a=(float*)&aim.target;b=(float*)&aim.net;for(int i=0;i<(int)(sizeof(Aim)/4);i++)a[i]+=(FOLLOW)*(b[i]-a[i]);
 views(&known,&s.target,&aim.target);
}
// The same first weights as every other trainer's for this seed, and the target's weights from a stream of their own.
static void fresh(unsigned seed){
 init(seed);Pieces r={seed^0x3c6ef372u};
 for(int p=0;p<Bits;p++)for(int j=0;j<H;j++)aim.net[p][j]=sqrtf(6.f/Bits)*(uniform(&r)-.5f);
 memcpy(aim.target,aim.net,sizeof aim.net);views(&seen,&s.net,&aim.net);views(&known,&s.target,&aim.target);
}
__attribute__((unused)) static void openModel(const char *name){
 initTables();for(int k=0;k<=Far;k++)clockAt(k,Far,clocks[k]);
 FILE *f=fopen(name,"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fread(&aim.target,sizeof(Aim),1,f)==1&&fgetc(f)==EOF);fclose(f);views(&known,&s.target,&aim.target);
}
static void saveModel(unsigned seed,long u){char n[80];sprintf(n,"steer-%u-%ld.bin",seed,u);FILE *f=fopen(n,"wb");assert(f&&fwrite(&s.target,sizeof(Net),1,f)==1&&fwrite(&aim.target,sizeof(Aim),1,f)==1&&!fclose(f));}
__attribute__((unused)) static int train_(unsigned seed,long updates,long every){
 fresh(seed);for(int k=0;k<=Far;k++)clockAt(k,Far,clocks[k]);
 char name[80],tmp[90];sprintf(name,"steering-%u.bin",seed);sprintf(tmp,"%s.tmp",name);
 FILE *f=fopen(name,"rb"),*log;char out[80];sprintf(out,"steering-%u.csv",seed);long logged=0;
 if(f){assert(fread(&s,sizeof s,1,f)==1&&fread(&aim,sizeof aim,1,f)==1&&fread(&w,sizeof w,1,f)==1&&fread(&shuffle,sizeof shuffle,1,f)==1&&fread(&logged,sizeof logged,1,f)==1&&fgetc(f)==EOF);fclose(f);
  build(&s.net,&online);views(&seen,&s.net,&aim.net);views(&known,&s.target,&aim.target);log=fopen(out,"r+");assert(log&&!ftruncate(fileno(log),logged)&&!fseek(log,0,SEEK_END));
 }else{
  w.dice.state=seed^0x51ed270bu;for(int j=0;j<Games;j++){Game *g=w.g+j;g->r.state=(uint32_t)mix64(seed*1000003ull+j);stroll(g,1+(int)(100*uniform(&g->r)));g->path[0]=g->crowd;}
  log=fopen(out,"w");assert(log);fprintf(log,"update,seconds,longest,cells_error,match_error\n");
 }
 double start=now()-w.seconds,saved=now();
 while(w.done<updates){
  int far=longest((double)w.done/updates);collectAims(far);learnAims();long u=++w.done;w.seconds=now()-start;int last=u==updates;
  if(u%100&&!last)continue;
  long n=u%100?u%100:100;fprintf(log,"%ld,%.1f,%d,%.4f,%.4f\n",u,w.seconds,far,sqrt(offCells/n/N)*10,sqrt(offMatch/n/N));fflush(log);offCells=offMatch=0;
  if((every&&u%every==0)||last)saveModel(seed,u);
  if(last||now()-saved>60){logged=ftell(log);f=fopen(tmp,"wb");assert(f&&fwrite(&s,sizeof s,1,f)==1&&fwrite(&aim,sizeof aim,1,f)==1&&fwrite(&w,sizeof w,1,f)==1&&fwrite(&shuffle,sizeof shuffle,1,f)==1&&fwrite(&logged,sizeof logged,1,f)==1&&!fclose(f)&&!rename(tmp,name));saved=now();}
 }
 fclose(log);return 0;
}
// The network that goes on to play. The clock is held at its longest. blank: an empty target with no walls, so the target's weights go. same:
// the target is always the board itself, so they are added to the board's. The outputs begin again as the seed's own first ones.
static void player(const char *how,unsigned seed,Net *n){
 *n=s.target;
 if(!strcmp(how,"same"))for(int p=0;p<Bits;p++)for(int j=0;j<H;j++)n->kernel[p][j]+=aim.target[p][j];else assert(!strcmp(how,"blank"));
 float all[D]={0};mul(INPUTS,D,1,clocks[Far],(const float*)(n->dense+Spatial),all);memset(n->dense[Spatial],0,INPUTS*sizeof n->dense[0]);memcpy(n->dense[Spatial+15],all,sizeof all);
 Pieces gen={seed};static Net first;memset(&first,0,sizeof first);initNet(&first,&gen);memcpy(n->out,first.out,sizeof n->out);memset(n->win,0,sizeof n->win);n->win[D]=-10;
}
// ---------------- the test ----------------
static Board nearest(const Board *b,const Board *t,int piece){
 Board c[MAXC];int n=choices(b,piece,c),at=-1,low=1000;for(int i=0;i<n;i++)if(!c[i].finished){int d=apart(c+i,t);if(d<low){low=d;at=i;}}
 if(at<0){Board a=*b;a.finished=1;return a;}return c[at];
}
static void draw(const Board *a,const Board *b,const Board *c){
 int top=0;const Board *x[3]={a,b,c};for(int i=0;i<3;i++){int h=maxHeight(x[i]);if(h>top)top=h;}
 for(int y=20-top;y<20;y++){for(int i=0;i<3;i++){for(int j=0;j<10;j++)putchar(getCell(x[i],y,j)?'#':'.');printf("   ");}putchar('\n');}
}
__attribute__((unused)) static void test(int games,int show){
 static const int fars[]={2,3,5,8,12,16,20};
 puts("pieces,games,start_apart,exact,exact_nearest,gone,gone_se,gone_nearest,apart,apart_nearest,died,died_nearest,target_cells,end_cells,cleared_empty");
 for(int f=0;f<7;f++){
  int k=fars[f];double sum[2][5]={{0}},square=0,from=0,tc=0,ec=0,empty=0;long n=0;
#pragma omp parallel for schedule(dynamic,1) num_threads(4) reduction(+:sum,square,from,tc,ec,empty,n)
  for(int i=0;i<games;i++){
   Game g={0};g.r.state=(uint32_t)mix64(777000000ull+f*1000003ull+i);stroll(&g,1+(int)(100*uniform(&g.r)));Board b=g.crowd,t;if(b.finished||!target(&b,k,&g.r,&t))continue;
   int d0=apart(&b,&t);if(!d0)continue;
   Board at[2]={b,b};
   for(int left=k;left;left--){int p=nextPiece(&g.r);
    if(!at[0].finished){static _Thread_local Ground z;Cache c;Board o;if(left>1)ground(at,&t,left-1,&s.target,&known,&z,&c);bestLanding(at,&t,p,left-1,&z,&s.target,&known,&o);at[0]=o;}
    if(!at[1].finished)at[1]=nearest(at+1,&t,p);}
   n++;from+=d0;tc+=cellsOf(&t);ec+=cellsOf(at);empty+=cellsOf(at)<8;
   for(int h=0;h<2;h++){int d=apart(at+h,&t);double gone=at[h].finished?-1:fmax(-1,1-d/(double)d0);sum[h][0]+=!d;sum[h][1]+=gone;sum[h][2]+=d;sum[h][3]+=at[h].finished;if(!h)square+=gone*gone;}
   if(i<show)
#pragma omp critical
   {printf("# %d pieces: start, target, reached. %d apart, then %d (nearest: %d)\n",k,d0,apart(at,&t),apart(at+1,&t));draw(&b,&t,at);}
  }
  printf("%d,%ld,%.1f,%.4f,%.4f,%.3f,%.3f,%.3f,%.2f,%.2f,%.4f,%.4f,%.1f,%.1f,%.4f\n",k,n,from/n,sum[0][0]/n,sum[1][0]/n,sum[0][1]/n,sqrt((square/n-sum[0][1]/n*sum[0][1]/n)/n),sum[1][1]/n,sum[0][2]/n,sum[1][2]/n,sum[0][3]/n,sum[1][3]/n,tc/n,ec/n,empty/n);fflush(stdout);
 }
}
#ifndef CHECKING
int main(int argc,char **argv){
 if(argc==5&&!strcmp(argv[1],"train"))return train_(strtoul(argv[2],0,10),atol(argv[3]),atol(argv[4]));
 if(argc==6&&!strcmp(argv[1],"play")){static Net n;openModel(argv[2]);player(argv[5],strtoul(argv[4],0,10),&n);FILE *f=fopen(argv[3],"wb");assert(f&&fwrite(&n,sizeof n,1,f)==1&&!fclose(f));return 0;}
 if(argc>=4&&!strcmp(argv[1],"test")){openModel(argv[2]);test(atoi(argv[3]),argc>4?atoi(argv[4]):0);return 0;}
 fprintf(stderr,"usage: %s train SEED UPDATES KEEP | play MODEL OUT SEED blank|same | test MODEL GAMES [SHOW]\n",argv[0]);return 2;
}
#endif
