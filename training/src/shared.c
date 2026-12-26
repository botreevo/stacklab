/* Does the first part of one goal's network serve another goal? PLAN.md, "One shared reading of the board".
   A new network learns a finished one's values of landings, on boards from the finished one's own play, and can have its first part taken
   from a third network and frozen. The loss and rates are fitted/distil_zen.c's. All fits with one SEED see the same boards.

   shared SEED STEPS TEACHER.bin OUT_PREFIX       writes OUT_PREFIX-1.bin to -4.bin after an eighth, a quarter, a half and all of the steps
   shared judge SEED DECISIONS TEACHER.bin NET.bin...   what each network's choices lose a move by the teacher's values, on fresh boards
   CUT=592 freezes the filters and the row and column sums, CUT=64 also the first hidden layer's weights from the board, CUT=0 nothing.
   FIRST=net.bin is where the frozen part comes from. Without it, it's random.
   JOINT=file GOALS=n GOAL=0..n-1 with JOINTCUT=592 or 64: n of these programs at once, one a goal, share that first part and train it together
   through the file, in step. Each keeps its own top. A goal's gradient for the shared part is divided by its usual size, so all count alike, or WEIGHT times as much.
   -DHID=96 is a wider network. The teacher still has 64.
   SAVE=1000: every so many steps all that's needed to go on is kept in OUT_PREFIX.save-STEP, the last one only. RESUME=STEP goes on from there, to the bit.
   Build for the goal: as for its self-play, with TEN=1, or CAP=1 for a survivor, whose output is a log risk; else points. DELTA=2, CACHES=2, SURVIVAL=0.
   Values are in thousands of points, or in natural logs of the chance or risk.
   -DLONG=1, with CAP=1, TETRIS_ONLY=1 and the player's DISCOUNT, is the 10,000-piece player at one price on dying, PRICE in points a life (772496): two outputs,
   points to come and the log of the risk (both.c). A landing is worth its points + points to come - PRICE x risk. Both outputs are learned, RISKWEIGHT (.1) times as
   much for the risk's log. The teacher is a dial network by tools/onedial.py. */
#include "zen.c"
#include <pthread.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
_Static_assert(DELTA==2&&CACHES==2&&SPATIAL&&!SURVIVAL,"see the top of src/shared.c");
#if !TEN
#define TENFLOOR 0 // not used
#endif
#ifndef LONG
#define LONG 0
#endif
enum {Decisions=64,Slots=4096,Endless=CAP==1&&!TEN,Survivor=Endless&&!LONG,WholeGame=TEN?100:340};
#if TEN||(CAP==1&&!LONG)
#define SOFT .5f // how far behind the best a landing counts for 1/e as much
#else
#define SOFT .3f
#endif
typedef struct {Board b;int n,wild;Pieces p;} Slot; // wild: one move in twenty is at random
static int cut;static Net first;static Table firstTable;
static void readTo(const char *name,Net *net){FILE *f=fopen(name,"rb");assert(f&&fread(net,sizeof *net,1,f)==1&&fgetc(f)==EOF);fclose(f);}
// The teacher has 64 units a hidden layer. In a wider build it's set in one with nothing in the units over, so its values are the same.
static void teacher(const char *name){
 if(D==64){readTo(name,&s.target);return;}
 typedef struct {float below[sizeof s.net.kernel+sizeof s.net.rows+sizeof s.net.cols>>2],dense[F][64],residual[65][64],out[65],win[65];} Small;static Small t;Net *n=&s.target;
 _Static_assert(!DEEP&&!SEES&&D>=64,"a plain network");FILE *f=fopen(name,"rb");assert(f&&fread(&t,sizeof t,1,f)==1&&fgetc(f)==EOF);fclose(f);
 memset(n,0,sizeof *n);memcpy(n->kernel,t.below,sizeof t.below);for(int i=0;i<F;i++)memcpy(n->dense[i],t.dense[i],sizeof t.dense[i]);
 for(int i=0;i<64;i++){memcpy(n->residual[i],t.residual[i],sizeof t.residual[i]);n->out[i]=t.out[i];n->win[i]=t.win[i];}
 memcpy(n->residual[D],t.residual[64],sizeof t.residual[64]);n->out[D]=t.out[64];n->win[D]=t.win[64];
}
static int startLeft(Pieces *p){
#if TEN
 return uniform(p)<.5?CAP:10*(2+(int)(8*uniform(p)));
#else
 return 1+(int)(uniform(p)*WholeGame);
#endif
}
static void begin(Slot *z,unsigned seed,int i){*z=(Slot){.wild=i&1,.p={seed*100003u+7*i+1}};z->n=startLeft(&z->p);}
static int clockOf(int left){return Endless?1:left;}
static float life=772.496f,afresh,riskWeight=.1f; // LONG: thousands of points a life, what an empty board has to come, and the risk's share of the loss
static float risks[200]; // LONG: the teacher's log risk of the landings worths() last valued
// What a landing is worth to the player besides the network's value, and whether the network is asked. left: pieces to come after it
static int asked(const Board *was,const Board *a,int left,float *worth){
 *worth=0;
#if TEN
 float v;(void)was;if(tenKnown(a,left,&v)){*worth=v>0?logf(v)+TENSHIFT:-INFINITY;return 0;}return 1;
#else
 if(Survivor){if(a->finished)*worth=-INFINITY;return !a->finished;}
 *worth=.001f*(a->score-was->score);if(LONG){if(a->finished)*worth+=afresh-life;return !a->finished;}return !a->finished&&left>0;
#endif
}
static float both(float out,float risk){return out-life*expf(risk<0?risk:0);}
static float good(float out){return Survivor?-out:TEN&&out<TENFLOOR?TENFLOOR:out;}
// The learner's value. With a frozen first part its sums come from tables.
static float learner(const Board *b,Cache *c){
 if(!cut)return forward(b,&s.net,&online,c);
 float h[D]={0};cacheAt=1;enum {me=0};
 if(cut==64){
  for(int y=0;y<18;y++){const float *q=rowShare(b,&first,y);for(int j=0;j<D;j++)h[j]+=q[j];}
  for(int x=0;x<10;x++){const float *q=colShare(b,&first,x);for(int j=0;j<D;j++)h[j]+=q[j];}
  memset(c->x,0,Spatial*sizeof(float));
 }else{
  for(int y=0;y<18;y++){float z[R];memcpy(z,first.rows[10*H],sizeof z);for(int x=0;x<10;x++){const float *q=cache.row[x][window(b,y,x)];for(int j=0;j<R;j++)z[j]+=q[j];}activate(R,z,c->x+y*R);}
  for(int x=0;x<10;x++){float z[C];memcpy(z,first.cols[18*H],sizeof z);for(int y=0;y<18;y++){const float *q=cache.col[y][window(b,y,x)];for(int j=0;j<C;j++)z[j]+=q[j];}activate(C,z,c->x+18*R+x*C);}
  mul(Spatial,D,1,c->x,(const float*)(s.net.dense+0),h);
 }
 cacheAt=0;SETTINGS(b,c->x+Spatial);mul(F-Spatial,D,1,c->x+Spatial,(const float*)(s.net.dense+Spatial),h);
 return finish(&s.net,h,c);
}
static void freezeFrom(const char *name){
 if(name)readTo(name,&first);else first=s.net;
 memcpy(s.net.kernel,first.kernel,sizeof first.kernel);memcpy(s.net.rows,first.rows,sizeof first.rows);memcpy(s.net.cols,first.cols,sizeof first.cols);
 if(cut==64)memcpy(s.net.dense,first.dense,Spatial*sizeof first.dense[0]);
 build(&first,&firstTable);cacheAt=1;tabulate(&first,&firstTable);cacheAt=0;topOnly=1;
}
static void hold(Net *g){ // no gradient for what's frozen, so it stays to the last bit
 if(!cut)return;
 memset(g->kernel,0,sizeof g->kernel);memset(g->rows,0,sizeof g->rows);memset(g->cols,0,sizeof g->cols);if(cut==64)memset(g->dense,0,Spatial*sizeof g->dense[0]);
}
// The part shared by several goals, trained by all of them at once
enum {Below=Spatial*D+(int)((sizeof s.net.kernel+sizeof s.net.rows+sizeof s.net.cols)/sizeof(float))};
typedef struct {volatile int ready;pthread_barrier_t bar;float x[8][Below];} Meeting;
static Meeting *meet;static int goals,goal,jointCut;static double usual;
static int packed(Net *g,float *x,int out){ // out: from the network to x, else back
 int n=0;
#define PART(q,size) do{if(out)memcpy(x+n,q,size);else memcpy(q,x+n,size);n+=(size)/sizeof(float);}while(0)
 PART(g->kernel,sizeof g->kernel);PART(g->rows,sizeof g->rows);PART(g->cols,sizeof g->cols);if(jointCut==64)PART(g->dense,Spatial*sizeof g->dense[0]);
#undef PART
 return n;
}
static void joinUp(void){
 if(!getenv("JOINT"))return;
 goals=atoi(getenv("GOALS"));goal=atoi(getenv("GOAL"));jointCut=atoi(getenv("JOINTCUT"));assert(!cut&&goals>0&&goals<=8&&goal>=0&&goal<goals&&(jointCut==64||jointCut==592));
 int f=open(getenv("JOINT"),O_RDWR|O_CREAT,0600);assert(f>=0&&!ftruncate(f,sizeof *meet));meet=mmap(0,sizeof *meet,PROT_READ|PROT_WRITE,MAP_SHARED,f,0);assert(meet!=MAP_FAILED);
 if(!goal){pthread_barrierattr_t a;pthread_barrierattr_init(&a);pthread_barrierattr_setpshared(&a,PTHREAD_PROCESS_SHARED);pthread_barrier_init(&meet->bar,&a,goals);__sync_synchronize();meet->ready=1;}
 while(!meet->ready)usleep(1000);
 if(!goal)packed(&s.net,meet->x[0],1);
 pthread_barrier_wait(&meet->bar);packed(&s.net,meet->x[0],0);pthread_barrier_wait(&meet->bar); // all start from the first one's
}
static void together(Net *g){
 if(!meet||goals==1)return;
 static float sum[Below];float *x=meet->x[goal];int n=packed(g,x,1);double q=0;for(int i=0;i<n;i++)q+=x[i]*x[i];
 usual=usual?.99*usual+.01*q:q;static float weight;if(!weight)weight=getenv("WEIGHT")?atof(getenv("WEIGHT")):1;float by=weight/(sqrt(usual)+1e-12);for(int i=0;i<n;i++)x[i]*=by;
 pthread_barrier_wait(&meet->bar);
 memset(sum,0,sizeof sum);for(int k=0;k<goals;k++)for(int i=0;i<n;i++)sum[i]+=meet->x[k][i]/goals;
 pthread_barrier_wait(&meet->bar);packed(g,sum,0);
}
static void onward(Slot *z,const Board *a,int n,const float *u,int best){
 int k=best;if(z->wild&&n&&uniform(&z->p)<.05f){int m=(int)(uniform(&z->p)*n);if(u[m]>-INFINITY)k=m;}
 float v;(void)v;
 if(!n||best<0||a[k].finished||--z->n==0
#if TEN
  ||tenKnown(a+k,z->n,&v)
#endif
 ){z->b=(Board){0};z->n=Endless||TEN?startLeft(&z->p):WholeGame;}
 else{z->b=a[k];z->b.score=z->b.linesCleared=z->b.tetrises=0;}
}
static int worths(const Slot *z,int piece,Board *a,float *worth,int *ask,float *y,float *u,int *best){
 Board b=z->b;b.horizon=clockOf(z->n);int n=choices(&b,piece,a);assert(n<=200);*best=-1;
 for(int i=0;i<n;i++){
  Cache c;ask[i]=asked(&b,a+i,z->n-1,worth+i);y[i]=0;
  if(ask[i]){a[i].horizon=clockOf(z->n-1);y[i]=cached(a+i,&s.target,&c);}
  if(LONG&&ask[i])risks[i]=logit(&s.target,&c);
  u[i]=ask[i]?worth[i]+(LONG?both(y[i],risks[i]):good(y[i])):worth[i];if(u[i]>(*best<0?-INFINITY:u[*best]))*best=i;
 }
 return n;
}
static void emptyBoard(void){
 if(!LONG)return;
 if(getenv("PRICE"))life=atof(getenv("PRICE"))/1000;if(getenv("RISKWEIGHT"))riskWeight=atof(getenv("RISKWEIGHT"));
 Board b={0};b.horizon=1;Cache c;afresh=forward(&b,&s.target,&slow,&c);
}
// The teacher plays each on for up to a whole game's pieces first, so that the boards are from all through a game at once.
static void warm(Slot *z){
 for(int left=(int)(uniform(&z->p)*WholeGame);left>0;left--){Board a[MAXC];float w[200],y[200],u[200];int ask[200],best,n=worths(z,nextPiece(&z->p),a,w,ask,y,u,&best);onward(z,a,n,u,best);}
}
static void judge(int argc,char **argv){
 unsigned seed=atoi(argv[2]);long many=atol(argv[3]);init(seed);teacher(argv[4]);build(&s.target,&slow);emptyBoard();
 int nets=argc-5;double *lost=calloc(nets,sizeof *lost),*square=calloc(nets,sizeof *square),*other=calloc(nets,sizeof *other);long asks=0;
 static Table tables[40];Net *net=malloc(nets*sizeof *net);assert(nets<=40&&net);
 for(int k=0;k<nets;k++){readTo(argv[5+k],net+k);build(net+k,tables+k);}
 static Slot slot[256];for(int i=0;i<256;i++){begin(slot+i,seed,2*i);warm(slot+i);} // none wild
 for(long t=0;t<many;t++){
  Slot *z=slot+t%256;Board a[MAXC];float worth[200],y[200],u[200];int ask[200],best,n=worths(z,nextPiece(&z->p),a,worth,ask,y,u,&best);
  if(best>=0){asks++;for(int k=0;k<nets;k++){
   int mine=-1;float top=-INFINITY;Cache c;
   for(int i=0;i<n;i++){float v=worth[i];if(ask[i]){float o=forward(a+i,net+k,tables+k,&c);v+=LONG?both(o,logit(net+k,&c)):good(o);}if(v>top){top=v;mine=i;}}
   float d=mine<0||u[mine]==-INFINITY?10:fminf(10,u[best]-u[mine]);lost[k]+=d;square[k]+=d*d;other[k]+=mine!=best;}}
  onward(z,a,n,u,best);
 }
 for(int k=0;k<nets;k++){double m=lost[k]/asks;printf("%s,%ld,%.5f,%.5f,%.4f\n",argv[5+k],asks,m,sqrt((square[k]/asks-m*m)/asks),other[k]/asks);}
}
// Everything that changes from step to step. x: loss sums and the time so far
static void state(const char *prefix,int step,int out,Slot *slot,Pieces *coin,double *x,long *count){
 char name[600],part[620];snprintf(name,sizeof name,"%s.save-%d",prefix,step);snprintf(part,sizeof part,"%s.part",name);FILE *f=fopen(out?part:name,out?"wb":"rb");assert(f);
#define KEEP(p,n) assert((out?fwrite(p,n,1,f):fread(p,n,1,f))==1)
 KEEP(&s.net,sizeof(Net));KEEP(&s.m,sizeof(Net));KEEP(&s.v,sizeof(Net));KEEP(&adamStep,sizeof adamStep);KEEP(&correctM,sizeof correctM);KEEP(&correctV,sizeof correctV);KEEP(&usual,sizeof usual);
 KEEP(slot,Slots*sizeof *slot);KEEP(coin,sizeof *coin);KEEP(x,5*sizeof *x);KEEP(count,sizeof *count);
#undef KEEP
 if(out)fsync(fileno(f));assert(!fclose(f)&&(!out||!rename(part,name)));
}
int main(int argc,char **argv){
#if TEN
 tenSetup();
#endif
 if(argc>5&&!strcmp(argv[1],"judge")){judge(argc,argv);return 0;}
 assert(argc==5);unsigned seed=atoi(argv[1]);int steps=atoi(argv[2]);init(seed);cut=getenv("CUT")?atoi(getenv("CUT")):0;assert(cut==0||cut==64||cut==592);
 teacher(argv[3]);build(&s.target,&slow);emptyBoard();if(cut)freezeFrom(getenv("FIRST"));joinUp();
 float peak=getenv("PEAK")?atof(getenv("PEAK")):.002f;static Slot slot[Slots];static Net grad;static Table dt;static Cache c[200];Pieces coin={seed*7919u+17};
 for(int i=0;i<Slots;i++){begin(slot+i,seed,i);warm(slot+i);}
 {double sum=0,sumRisk=0;long k=0;for(int i=0;i<Slots;i++){Board a[MAXC];float w[200],y[200],u[200];int ask[200],best;Slot z=slot[i];int n=worths(&z,nextPiece(&z.p),a,w,ask,y,u,&best);for(int j=0;j<n;j++)if(ask[j]){sum+=y[j];if(LONG)sumRisk+=risks[j];k++;}}s.net.out[D]=sum/k;if(LONG)s.net.win[D]=sumRisk/k;} // the level is given
 build(&s.net,&online);
 {Cache x,y;Board b={0};for(int i=0;cut&&i<6;i++){Board a[MAXC];b.horizon=1;int n=choices(&b,i%7,a);b=a[n/2];b.horizon=1;float p=learner(&b,&x),q=forward(&b,&s.net,&online,&y);if(fabsf(p-q)>1e-3f*(1+fabsf(q))){printf("tables differ: %g %g\n",p,q);return 1;}}}
 double t0=now(),lc=0,ll=0,lr=0,lk=0;long count=0;int every=getenv("SAVE")?atoi(getenv("SAVE")):0,from=getenv("RESUME")?atoi(getenv("RESUME")):0,kept=from;assert(!cut||(!every&&!from));
 if(from){double x[5];state(argv[4],from,0,slot,&coin,x,&count);lc=x[0];ll=x[1];lr=x[2];lk=x[3];t0-=x[4];build(&s.net,&online);}
 for(int step=from+1;step<=steps;step++){
  memset(&grad,0,sizeof grad);memset(&dt,0,sizeof dt);
  for(int d=0;d<Decisions;d++){
   Slot *z=slot+((long)(step-1)*Decisions+d*61)%Slots;Board a[MAXC];float worth[200],y[200],u[200],e[200],w[200];int ask[200],best,n=worths(z,nextPiece(&z->p),a,worth,ask,y,u,&best);
   if(best>=0){
    double W=0,mean=0,off=0;float d[200];float top=-INFINITY,got=0;
    for(int i=0;i<n;i++){
     e[i]=w[i]=0;float mine=worth[i];
     if(ask[i]){float o=learner(a+i,c+i);if(LONG){float l=logit(&s.net,c+i);mine+=both(o,l);d[i]=l-risks[i];}else mine+=good(o);e[i]=o-y[i];if(TEN&&y[i]<TENFLOOR)e[i]=o<TENFLOOR?0:o-TENFLOOR;w[i]=.05f+expf((u[i]-u[best])/SOFT);W+=w[i];mean+=w[i]*e[i];}
     if(mine>top){top=mine;got=u[i];}
    }
    if(W>0){mean/=W;ll+=mean*mean;for(int i=0;i<n;i++)if(w[i]>0){
     float x=e[i]-mean,keep=w[i]>.25f?1:w[i]/.25f;lc+=w[i]/W*x*x;
     if(LONG){off=d[i];lk+=w[i]/W*off*off;if(uniform(&coin)<keep){float by=w[i]/W/Decisions/keep;backBoth(c+i,by*(x+.1*mean),by*riskWeight*off,&grad,&dt,a+i);}}else
     if(uniform(&coin)<keep)back(c+i,(float)(w[i]/W*(x+.1*mean)/Decisions/keep),0,&grad,&dt,a+i);}}
    lr+=got==-INFINITY?10:fminf(10,u[best]-got);count++;
   }
   onward(z,a,n,u,best);
  }
  if(!cut)kernelGradient(&grad,&dt);
  hold(&grad);together(&grad);learningRate=peak*(step<500?step/500.f:1)*(.02f+.98f*.5f*(1+cosf((float)M_PI*step/steps)));update(&grad);
  if(step%(steps/20)==0){printf("%d,%.0f,%.5f,%.5f,%.5f",step,now()-t0,sqrt(lc/count),sqrt(ll/count),lr/count);if(LONG)printf(",%.4f",sqrt(lk/count));puts("");fflush(stdout);lc=ll=lr=lk=count=0;}
  for(int k=1;k<=4;k++)if(step==steps>>(4-k)){char name[600];snprintf(name,sizeof name,"%s-%d.bin",argv[4],k);FILE *f=fopen(name,"wb");assert(f&&fwrite(&s.net,sizeof(Net),1,f)==1&&!fclose(f));}
  if(every&&step%every==0&&step<steps){double x[5]={lc,ll,lr,lk,now()-t0};state(argv[4],step,1,slot,&coin,x,&count);if(meet)pthread_barrier_wait(&meet->bar); // the last one goes only when all goals have the new one
   if(kept){char name[600];snprintf(name,sizeof name,"%s.save-%d",argv[4],kept);remove(name);}kept=step;}
 }
 if(kept){if(meet)pthread_barrier_wait(&meet->bar);char name[600];snprintf(name,sizeof name,"%s.save-%d",argv[4],kept);remove(name);}
}
