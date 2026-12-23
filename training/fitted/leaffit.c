// Teach a network the search's own opinion of the boards at the end of the search's look (src/leaves.c, valued by src/leaflabels.c).
// usage: leaffit SEED STEPS IN.bin OUT.bin TRAIN.leaves TRAIN.labels VALID.leaves VALID.labels     build with the network's own flags
// Leaves come 49 to a landing. The target for a board is its value now plus (label - own value), from the DEPTH-ahead label (3).
// Loss: LEAF x the mean square over boards + GROUP x the square of a landing's mean error, which is what the search adds up.
// HOLD keeps random other replies on the same boards, less the mean change of the taught ones, near their old values. RATE is the highest learning
// rate, PER landings a step. Every EVERY steps it writes OUT.bin.STEP and prints the share of the correction it has learned, on VALID:
// over boards, and over landings' means.
#include "../src/zen.c"
typedef struct {uint16_t rows[20];int16_t left;} Leaf;
typedef float Label[4];
static Board board(const Leaf *l){Board b={0};for(int i=0;i<20;i++)for(int j=0;j<10;j++)if(l->rows[i]>>(9-j)&1)flip(&b,i,j);b.horizon=l->left;return b;}
static void *load(const char *name,size_t size,long *n){FILE *f=fopen(name,"rb");assert(f);fseek(f,0,SEEK_END);*n=ftell(f)/size;rewind(f);void *p=malloc(*n*size);assert(p&&fread(p,size,*n,f)==(size_t)*n);fclose(f);return p;}
static float setting(const char *name,float other){char *v=getenv(name);return v?atof(v):other;}
int main(int argc,char **argv){
 assert(argc==9);unsigned seed=atoi(argv[1]);long steps=atol(argv[2]);initTables();initBasis();init(seed);
 float peak=setting("RATE",1e-4f),leafWeight=setting("LEAF",1),group=setting("GROUP",0),hold=setting("HOLD",.1f);int per=setting("PER",16),every=setting("EVERY",5000),depth=setting("DEPTH",3);
 FILE *f=fopen(argv[3],"rb");assert(f&&fread(&s.net,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);memset(&s.m,0,sizeof s.m);memset(&s.v,0,sizeof s.v);build(&s.net,&online);
 static Net old;static Table before;old=s.net;before=online;
 long n,nv,m;Leaf (*L)[49]=load(argv[5],49*sizeof(Leaf),&n);Label (*Y)[49]=load(argv[6],49*sizeof(Label),&m);assert(n==m);
 Leaf (*Lv)[49]=load(argv[7],49*sizeof(Leaf),&nv);Label (*Yv)[49]=load(argv[8],49*sizeof(Label),&m);assert(nv==m);
 int *order=malloc(n*sizeof*order);for(long i=0;i<n;i++)order[i]=i;
 Pieces g={seed*7919u+18};long k=0;double off=0;long seen=0;
 for(long i=0;i<nv&&i<200;i++)for(int j=0;j<49;j++)if(Lv[i][j].left){Cache c;Board b=board(Lv[i]+j);off=fmax(off,fabs(1000*forward(&b,&s.net,&online,&c)-Yv[i][j][0]));}
 printf("%ld landings, %ld to check; own values agree to %.2f\n",n,nv,off);assert(off<1);off=0;
 for(long step=0;step<=steps;step++){
  if(step%every==0||step==steps){ // how much of the correction is learned
   double e=0,z=0,ez=0,zz=0,em=0,zm=0;long c1=0;
   for(long i=0;i<nv;i++){double a=0,b=0;for(int j=0;j<49;j++)if(Lv[i][j].left){Cache c;Board x=board(Lv[i]+j);double want=Yv[i][j][depth]-Yv[i][j][0],got=1000*forward(&x,&s.net,&online,&c)-Yv[i][j][0],d=got-want;e+=d*d;z+=want*want;a+=d/49;b+=want/49;c1++;}
    ez+=a*a;zz+=b*b;em+=a;zm+=b;}
   printf("step %ld boards %.1f%% landings %.1f%% (less their mean %.1f%%) fit %.1f %.0fs\n",step,100*(1-e/z),100*(1-ez/zz),100*(1-(ez-em*em/nv)/(zz-zm*zm/nv)),seen?1000*sqrt(off/seen):0,now());fflush(stdout);off=seen=0;
   if(step){char name[600];if(step<steps)snprintf(name,sizeof name,"%s.%ld",argv[4],step);else snprintf(name,sizeof name,"%s",argv[4]);f=fopen(name,"wb");assert(f&&fwrite(&s.net,sizeof(Net),1,f)==1);fclose(f);}
   if(step==steps)break;
  }
  static Net grad;static Table dt;memset(&grad,0,sizeof grad);memset(&dt,0,sizeof dt);
  for(int i=0;i<per;i++){
   if(k==n)k=0;long at=k+(long)(uniform(&g)*(n-k));int q=order[at];order[at]=order[k];order[k++]=q;
   static Cache c[49];static Board b[49];float d[49],mean=0,shift=0;int live=0;
   for(int j=0;j<49;j++)if(L[q][j].left){b[j]=board(L[q]+j);float v=forward(b+j,&s.net,&online,c+j);d[j]=v-.001f*Y[q][j][depth];shift+=v-.001f*Y[q][j][0];mean+=d[j]/49;off+=d[j]*d[j];seen++;live++;}
   if(!live)continue;shift/=live;
   for(int j=0;j<49;j++)if(L[q][j].left)back(c+j,(leafWeight*d[j]+group*mean)/per/49,probability(&s.net,c+j),&grad,&dt,b+j);
   if(hold>0)for(int h=0;h<8;h++){
    int j=(int)(uniform(&g)*49);if(L[q][j].left<2)continue;Board a[MAXC];int count=choices(b+j,(int)(uniform(&g)*7),a);if(!count)continue;
    Board *x=a+(int)(uniform(&g)*count);if(x->finished)continue;x->horizon=L[q][j].left-1;Cache o,w;
    float e=forward(x,&s.net,&online,&w)-forward(x,&old,&before,&o)-shift;back(&w,hold*e/per/8,probability(&s.net,&w),&grad,&dt,x);
   }
  }
  kernelGradient(&grad,&dt);learningRate=peak*(step<200?(step+1)/200.f:1)*(.05f+.95f*.5f*(1+cosf((float)M_PI*step/steps)));update(&grad);
 }
}
