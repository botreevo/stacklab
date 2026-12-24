// LABELS=1: every small batch of self-play also takes a step's worth of playout labels, so what the playouts taught stays asked for while self-play goes on.
// The loss is fitted/searchfit.c's with SQUARES=1 FREE=1, which taught the record network. Included by zen.c, before train().
// Environment: LABELS_FILE, from fitted/labelpack.c; LEAVES_FILE, the leaves it goes with; PER labelled positions a small batch (8);
// WEIGHT of the labels' loss (1); SELF, the weight of self-play's (1; at 0 no game is played, only labels are taught); HOLD (.01) and LEVEL (.1) as in searchfit.c.
// Which positions come up depends only on the update's number and LABELS_SEED, so a run cut into chunks gives the same bytes as a whole one.
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
enum {Most=4,Held=8,LEAVES=49};
typedef struct {uint16_t rows[20];int16_t left;} Leaf;
typedef struct {uint16_t before[20];short left,k;long at;float own[Most],y[Most],a[Most],b[Most],was[Most];} Position; // as in searchfit.c
static struct {const Position *p;const Leaf (*l)[LEAVES];const Net *old;Table before;long n;int per;float weight,self,hold,level;unsigned long step;unsigned seed;} label={.self=1};
static float setting(const char *name,float usual){return getenv(name)?atof(getenv(name)):usual;}
static const void *mapped(const char *name,long *size){int f=open(name,O_RDONLY);struct stat t;assert(f>=0&&!fstat(f,&t));void *p=mmap(0,*size=t.st_size,PROT_READ,MAP_SHARED,f,0);assert(p!=MAP_FAILED);return p;}
static void labelsOpen(void){ // LABELS_FILE is the network the labels' values were read from, then the positions
 long size,leaves;const char *all=mapped(getenv("LABELS_FILE"),&size);label.old=(const Net*)all;label.p=(const Position*)(all+sizeof(Net));assert((size-sizeof(Net))%sizeof(Position)==0);label.n=(size-sizeof(Net))/sizeof(Position);
 label.l=mapped(getenv("LEAVES_FILE"),&leaves);const Position *q=label.p+label.n-1;assert(leaves==(long)((q->at+q->k)*sizeof*label.l));build(label.old,&label.before);
 label.per=setting("PER",8);label.weight=setting("WEIGHT",1);label.self=setting("SELF",1);label.hold=setting("HOLD",.01f);label.level=setting("LEVEL",.1f);label.seed=setting("LABELS_SEED",1);
}
static Board labelBoard(const uint16_t *r,int left){Board b={0};for(int i=0;i<20;i++)for(int j=0;j<10;j++)if(r[i]>>(9-j)&1)flip(&b,i,j);b.horizon=left;return b;}
static void teachLabels(Net *grad,Table *dt){ // adds the labels' share to a small batch's gradient
 if(!label.n)return;
 float *g=(float*)grad;if(label.self!=1){for(int i=0;i<(int)(sizeof(Net)/4);i++)g[i]*=label.self;g=(float*)dt;for(int i=0;i<(int)(sizeof(Table)/4);i++)g[i]*=label.self;}
 for(int i=0;i<label.per;i++){
  // A long stride with no factor in common with n goes through every position once before any comes again.
  unsigned long t=label.step++;long stride=(long)(.6180339887*label.n);while(1){long a=stride,b=label.n;while(b){long c=a%b;a=b;b=c;}if(a==1)break;stride++;}
  const Position *q=label.p+(t*stride+label.seed*7919ul)%label.n;Pieces draw={(unsigned)(t*2654435761u)^(label.seed*7919u+18)};
  static Cache c[Most][LEAVES];static Board b[Most][LEAVES];float e[Most],shift=0,mean=0;
  for(int j=0;j<q->k;j++){const Leaf *l=label.l[q->at+j];float now=0;for(int m=0;m<LEAVES;m++)if(l[m].left){b[j][m]=labelBoard(l[m].rows,l[m].left);now+=forward(b[j]+m,&s.net,&online,c[j]+m)/LEAVES;}
   now-=q->was[j];shift+=now/q->k;e[j]=q->own[j]+now-q->y[j];mean+=e[j]/q->k;}
  for(int j=0;j<q->k;j++){float d=label.weight*(e[j]-mean+label.level*mean)/label.per/LEAVES;const Leaf *l=label.l[q->at+j];
   for(int m=0;m<LEAVES;m++)if(l[m].left)back(c[j]+m,d,probability(&s.net,c[j]+m),grad,dt,b[j]+m);}
  if(label.hold>0){ // other landings, of a random piece on the board before: move them as the labelled ones moved, and no more
   Board z=labelBoard(q->before,q->left+1),a[MAXC];int count=choices(&z,(int)(uniform(&draw)*7),a);
   for(int j=0;j<Held&&count;j++){Board *x=a+(int)(uniform(&draw)*count);if(x->finished)continue;x->horizon=q->left;Cache o,w;
    float d=forward(x,&s.net,&online,&w)-forward(x,label.old,&label.before,&o)-shift;back(&w,label.weight*label.hold*d/label.per/Held,probability(&s.net,&w),grad,dt,x);}
  }
 }
}
