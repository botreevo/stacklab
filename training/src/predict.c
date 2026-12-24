/* Predicts how many more Tetrises a weakened player (dropplay.c) will make in the 100-piece game. It chooses no moves.
     predict train START OUT SEED STEPS FILE...    learns from games recorded with BOARDS=. START: step 1's network (goals.c), whose layers it
                                                   starts from, or - for random weights. Writes OUT at the end and OUT.N every EVERY steps
     predict say NET FILE > CHANCES                11 float32 for each board of FILE: the chance of 0, 1, ... 10 more
   It sees the board, the pieces left, the share of units the player has dropped and how many more it's going
   for, 1 to 10. The chances add to 1, and counts the cells rule out get 0.
   In the environment: PEAK the highest learning rate (.001), BATCHES boards a step (128), LAMBDA (1): a board's target is LAMBDA of what the next
   recorded board of its game is taught and 1-LAMBDA of what the averaged network says there, and the final count at the end of a game.
   Build as goals.c with -DINPUTS=48, 16 of them the clock, and DELTA=0. FOLLOW is how fast the averaged network, the one saved, follows. */
#include <time.h>
#include "net.h"
enum {Most=10,Out=Most+1,Shares=17,Told=INPUTS-16};
_Static_assert(Told>=Shares+10&&SPATIAL&&!Extra,"build with INPUTS=48 and SPATIAL=1");
typedef struct {uint16_t rows[20];uint8_t left,made,final,topped,goal,aim,decided,none;float dropped;uint32_t game;} Seen; // as dropplay.c writes them
_Static_assert(sizeof(Seen)==56,"no holes");
typedef struct {float w[D+1][Out];} Head;
static struct {Head net,target,m,v;} head;
static float setting(const char *name,float other){char *v=getenv(name);return v?atof(v):other;}
static int seeing(const Seen *z,Board *b){ // sets the inputs beside the board, and returns the most that can still be made
 *b=(Board){0};int cells=4*z->left;
 for(int y=0;y<20;y++){cells+=__builtin_popcount(z->rows[y]);for(int x=0;x<10;x++)if(z->rows[y]>>(9-x)&1)flip(b,y,x);}
 b->horizon=z->left;float *t=basis[z->left]+16;memset(t,0,Told*sizeof *t);
 float u=z->dropped*(Shares-1);int i=u;if(i>Shares-2)i=Shares-2;t[i]=1-(u-i);t[i+1]=u-i; // linear between 17 shares
 t[Shares+z->aim-1]=1;
 int most=cells/40;return most<z->left?most<Most?most:Most:z->left;
}
static void chances(const Head *h,const Cache *c,int most,float *p){
 float z[Out],top=-INFINITY,sum=0;memcpy(z,h->w[D],sizeof z);mul(D,Out,1,c->sum,(const float*)(h->w+0),z);
 for(int k=0;k<=most;k++)if(z[k]>top)top=z[k];
 for(int k=0;k<Out;k++)sum+=p[k]=k<=most?expf(z[k]-top):0;
 for(int k=0;k<=most;k++)p[k]/=sum;
}
static void say(const Seen *z,int learner,float *p){Board b;int most=seeing(z,&b);Cache c;forward(&b,learner?&s.net:&s.target,learner?&online:&slow,&c);chances(learner?&head.net:&head.target,&c,most,p);}
static Seen *load(const char *name,long *n){FILE *f=fopen(name,"rb");assert(f);fseek(f,0,SEEK_END);*n=ftell(f)/sizeof(Seen);rewind(f);Seen *z=malloc(*n*sizeof*z);assert(z&&(long)fread(z,sizeof*z,*n,f)==*n);fclose(f);return z;}
static void start(const char *name){ // step 1's network has 16 inputs beside the board
 typedef struct {float kernel[Bits+1][H],rows[10*H+1][R],cols[18*H+1][C],dense[Spatial+16][D],residual[D+1][D],out[D+1],win[D+1];} Old;static Old o;
 FILE *f=fopen(name,"rb");assert(f&&fread(&o,sizeof o,1,f)==1);fclose(f);memset(&s.net,0,sizeof s.net);
 memcpy(s.net.kernel,o.kernel,sizeof o.kernel);memcpy(s.net.rows,o.rows,sizeof o.rows);memcpy(s.net.cols,o.cols,sizeof o.cols);memcpy(s.net.dense,o.dense,sizeof o.dense);memcpy(s.net.residual,o.residual,sizeof o.residual);
}
static void follow(void){ // as ema(), without rebuilding the tables each time
#define PARAM(x) s.target.x+=(FOLLOW)*(s.net.x-s.target.x)
 EACH_PARAM;
#undef PARAM
}
static void write_(const char *name){FILE *f=fopen(name,"wb");assert(f&&fwrite(&s.target,sizeof s.target,1,f)==1&&fwrite(&head.target,sizeof head.target,1,f)==1);assert(!fclose(f));}
#ifdef FORECAST // as a library, for listplay.c: -shared -fPIC -DFORECAST
void forecastOpen(const char *name){initTables();initBasis();FILE *f=fopen(name,"rb");assert(f&&fread(&s.target,sizeof s.target,1,f)==1&&fread(&head.target,sizeof head.target,1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.target,&slow);}
void forecast(const uint16_t *rows,int left,float setting_,int aim,float *p){Seen z={.left=left,.aim=aim,.dropped=setting_};memcpy(z.rows,rows,sizeof z.rows);say(&z,0,p);}
#else
int main(int argc,char **argv){
 assert(argc>=4);initTables();initBasis();
 if(!strcmp(argv[1],"say")){
  FILE *f=fopen(argv[2],"rb");assert(f&&fread(&s.target,sizeof s.target,1,f)==1&&fread(&head.target,sizeof head.target,1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.target,&slow);
  long n;Seen *z=load(argv[3],&n);for(long i=0;i<n;i++){float p[Out];say(z+i,0,p);assert(fwrite(p,sizeof p,1,stdout)==1);}return fclose(stdout);
 }
 assert(argc>=7&&!strcmp(argv[1],"train"));int seed=atoi(argv[4]);long steps=atol(argv[5]);Pieces first={seed*7919u+3};initNet(&s.net,&first);if(strcmp(argv[2],"-"))start(argv[2]);
 memset(&s.m,0,sizeof s.m);memset(&s.v,0,sizeof s.v);s.target=s.net;build(&s.net,&online);build(&s.target,&slow);
 float peak=setting("PEAK",1e-3f),lambda=setting("LAMBDA",1);int per=setting("BATCHES",128),files=argc-6;long every=setting("EVERY",1e9);
 Pieces g={seed*7919u+18};int *order=malloc(files*sizeof*order);for(int i=0;i<files;i++)order[i]=i;int at=files;long n=0,used=0;Seen *z=0;float (*y)[Out]=0;long *deal=0;double loss=0;long shown=0;
 for(long step_=1;step_<=steps;step_++){
  static Net grad;static Table dt;static Head gh;memset(&grad,0,sizeof grad);memset(&dt,0,sizeof dt);memset(&gh,0,sizeof gh);
  for(int i=0;i<per;i++){
   if(used==n){if(lambda<1)build(&s.target,&slow); // the next file, its boards in random order
    if(at==files){at=0;for(int a=files-1;a>0;a--){int b=uniform(&g)*(a+1),t=order[a];order[a]=order[b];order[b]=t;}}
    free(z);free(y);free(deal);z=load(argv[6+order[at++]],&n);used=0;y=calloc(n,sizeof*y);deal=malloc(n*sizeof*deal);
    for(long a=n-1;a>=0;a--){
     deal[a]=a;int more=z[a].final-z[a].made;assert(more>=0&&more<=Most);
     if(lambda==1||a==n-1||z[a+1].game!=z[a].game)y[a][more]=1;
     else{float p[Out];say(z+a+1,0,p);int d=z[a+1].made-z[a].made;for(int k=d;k<Out;k++)y[a][k]=lambda*y[a+1][k-d]+(1-lambda)*p[k-d];}
    }
    for(long a=n-1;a>0;a--){long b=uniform(&g)*(a+1),t=deal[a];deal[a]=deal[b];deal[b]=t;}
   }
   long a=deal[used++];Board b;int most=seeing(z+a,&b);Cache c;float p[Out],back_[D],d[Out];forward(&b,&s.net,&online,&c);chances(&head.net,&c,most,p);
   for(int k=0;k<Out;k++){d[k]=p[k]-y[a][k];assert(k<=most||y[a][k]<1e-6f);if(k>most)d[k]=0;}
   int more=z[a].final-z[a].made;loss-=logf(p[more]>1e-9f?p[more]:1e-9f);shown++;
   for(int k=0;k<Out;k++)gh.w[D][k]+=d[k]/per;
   for(int h=0;h<D;h++){float v=0;for(int k=0;k<Out;k++){v+=d[k]*head.net.w[h][k];gh.w[h][k]+=d[k]*c.sum[h]/per;}back_[h]=v/per;}
   backSum(&c,back_,&grad,&dt,&b);
  }
  kernelGradient(&grad,&dt);learningRate=peak*(step_<500?step_/500.f:1)*(.01f+.99f*.5f*(1+cosf((float)M_PI*step_/steps)));update(&grad);
  for(int h=0;h<=D;h++)for(int k=0;k<Out;k++)step(&head.net.w[h][k],&head.m.w[h][k],&head.v.w[h][k],gh.w[h][k]);
  follow();for(int h=0;h<=D;h++)for(int k=0;k<Out;k++)head.target.w[h][k]+=(FOLLOW)*(head.net.w[h][k]-head.target.w[h][k]);
  if(step_%2000==0||step_==steps){printf("step %ld loss %.4f %.0fs\n",step_,loss/shown,clock()/(double)CLOCKS_PER_SEC);fflush(stdout);loss=shown=0;}
  if(step_%every==0&&step_<steps){char name[600];snprintf(name,sizeof name,"%s.%ld",argv[3],step_);write_(name);}
 }
 write_(argv[3]);
}
#endif
