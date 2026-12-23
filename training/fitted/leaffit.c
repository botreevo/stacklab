// Teach a network the search's own opinion of the boards at the end of the search's look (src/leaves.c, valued by src/leaflabels.c).
// usage: leaffit SEED STEPS IN.bin OUT.bin TRAIN.leaves TRAIN.labels VALID.leaves VALID.labels     build with the network's own flags
// Leaves come 49 to a landing. The target for a board is its value now plus (label - own value), from the DEPTH-ahead label (3).
// Loss: LEAF x the mean square over boards + GROUP x the square of a landing's mean error, which is what the search adds up.
// HOLD keeps random other replies on the same boards, less the mean change of the taught ones, near their old values. RATE is the highest learning
// rate, PER landings a step. Every EVERY steps it writes OUT.bin.STEP and prints the share of the correction it has learned, on VALID:
// over boards, and over landings' means.
// PLACES names a file with a line "position weight" for each landing of TRAIN (tools/leafplaces.py). Then a step takes PER whole positions, the
// weight multiplies their loss, and GAP x the square of a landing's mean error less its position's is added: the search only compares
// rivals. CHECK is the same for VALID, and prints the share of the correction learned between rivals.
// PLAYS names the landing lines TRAIN's leaves were made from, with what playouts of each landing were worth (as for fitted/searchfit.c). PLAY x
// the square of what the search's gaps between rivals still miss of the playouts' (10 pieces) is added. Needs PLACES. A landing whose labels all repeat
// its own values (leaflabels with DEPTH=0) counts as unlabelled: it is taught by its playouts only.
#include "../src/zen.c"
#include <sys/mman.h>
typedef struct {uint16_t rows[20];int16_t left;} Leaf;
typedef float Label[4];
static Board board(const Leaf *l){Board b={0};for(int i=0;i<20;i++)for(int j=0;j<10;j++)if(l->rows[i]>>(9-j)&1)flip(&b,i,j);b.horizon=l->left;return b;}
static void *load(const char *name,size_t size,long *n){FILE *f=fopen(name,"rb");assert(f);fseek(f,0,SEEK_END);*n=ftell(f)/size;assert(*n*(long)size==ftell(f));void *p=mmap(0,*n*size,PROT_READ,MAP_SHARED,fileno(f),0);assert(p!=MAP_FAILED);fclose(f);return p;} // shared, so that several fits fit in memory
static float setting(const char *name,float other){char *v=getenv(name);return v?atof(v):other;}
enum{MOST=40};
static int *places(const char *var,long n,float *w,long *groups){ // where each position's landings start; without a file each landing is its own position
 int *at=malloc((n+1)*sizeof*at);char *name=getenv(var);FILE *f=name?fopen(name,"r"):0;assert(!name||f);long g=0;int last=-1;
 for(long i=0;i<n;i++){int p=i;w[i]=1;if(f)assert(fscanf(f,"%d %f",&p,w+i)==2);if(p!=last)at[g++]=i;last=p;assert(i-at[g-1]<MOST);}
 if(f){int p;assert(fscanf(f,"%d",&p)==EOF);fclose(f);}at[g]=n;*groups=g;return at;
}
int main(int argc,char **argv){
 assert(argc==9);unsigned seed=atoi(argv[1]);long steps=atol(argv[2]);initTables();initBasis();init(seed);
 float peak=setting("RATE",1e-4f),leafWeight=setting("LEAF",1),group=setting("GROUP",0),gapWeight=setting("GAP",0),playWeight=setting("PLAY",0),hold=setting("HOLD",.1f);int per=setting("PER",16),every=setting("EVERY",5000),depth=setting("DEPTH",3);
 FILE *f=fopen(argv[3],"rb");assert(f&&fread(&s.net,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);memset(&s.m,0,sizeof s.m);memset(&s.v,0,sizeof s.v);build(&s.net,&online);
 static Net old;static Table before;old=s.net;before=online;
 long n,nv,m;Leaf (*L)[49]=load(argv[5],49*sizeof(Leaf),&n);Label (*Y)[49]=load(argv[6],49*sizeof(Label),&m);assert(n==m);
 Leaf (*Lv)[49]=load(argv[7],49*sizeof(Leaf),&nv);Label (*Yv)[49]=load(argv[8],49*sizeof(Label),&m);assert(nv==m);
 float *weight=malloc(n*sizeof*weight),*unused=malloc(nv*sizeof*unused);long groups,checks;int *start=places("PLACES",n,weight,&groups),*check=places("CHECK",nv,unused,&checks);
 float *play=0;char *none=calloc(n,1);long bare=0; // what a landing's playouts say its search value should rise by; is it unlabelled
 for(long i=0;i<n;i++){int same=1,any=0;for(int j=0;j<49;j++){any|=L[i][j].left>1;same&=Y[i][j][depth]==Y[i][j][0];}bare+=none[i]=same&&any;}
 if(playWeight){FILE *p=fopen(getenv("PLAYS"),"r");assert(p);play=malloc(n*sizeof*play);char line[600];for(long i=0;i<n;i++){float own,a,b;assert(fgets(line,sizeof line,p)&&sscanf(line,"%*d,%*d,%*d,%*d,%*d,%*d,%f,%*[0-9a-f],%*[0-9a-f],%*f,%*f,%f,%f",&own,&a,&b)==3);play[i]=.001f*((a+b)/2-own);}assert(!fgets(line,sizeof line,p));fclose(p);}
 double missed=0;long rivals=0;int *order=malloc(groups*sizeof*order);for(long i=0;i<groups;i++)order[i]=i;
 Pieces g={seed*7919u+18};long k=0;double off=0;long seen=0;
 for(long i=0;i<nv&&i<200;i++)for(int j=0;j<49;j++)if(Lv[i][j].left){Cache c;Board b=board(Lv[i]+j);off=fmax(off,fabs(1000*forward(&b,&s.net,&online,&c)-Yv[i][j][0]));}
 printf("%ld landings (%ld unlabelled), %ld to check; own values agree to %.2f\n",n,bare,nv,off);assert(off<1);off=0;
 for(long step=0;step<=steps;step++){
  if(step%every==0||step==steps){ // how much of the correction is learned
   double e=0,z=0,ez=0,zz=0,em=0,zm=0,eg=0,zg=0;long c1=0;
   for(long v=0;v<checks;v++){double A=0,B=0,A2=0,B2=0;int many=check[v+1]-check[v];for(long i=check[v];i<check[v+1];i++){double a=0,b=0;for(int j=0;j<49;j++)if(Lv[i][j].left){Cache c;Board x=board(Lv[i]+j);double want=Yv[i][j][depth]-Yv[i][j][0],got=1000*forward(&x,&s.net,&online,&c)-Yv[i][j][0],d=got-want;e+=d*d;z+=want*want;a+=d/49;b+=want/49;c1++;}
    ez+=a*a;zz+=b*b;em+=a;zm+=b;A+=a;B+=b;A2+=a*a;B2+=b*b;}
    eg+=A2-A*A/many;zg+=B2-B*B/many;}
   printf("step %ld boards %.1f%% landings %.1f%% (less their mean %.1f%%) gaps %.1f%% fit %.1f plays %.2f %.0fs\n",step,100*(1-e/z),100*(1-ez/zz),100*(1-(ez-em*em/nv)/(zz-zm*zm/nv)),zg>1e-6?100*(1-eg/zg):0,seen?1000*sqrt(off/seen):0,rivals?1000*sqrt(missed/rivals):0,now());fflush(stdout);off=seen=missed=rivals=0;
   if(step){char name[600];if(step<steps)snprintf(name,sizeof name,"%s.%ld",argv[4],step);else snprintf(name,sizeof name,"%s",argv[4]);f=fopen(name,"wb");assert(f&&fwrite(&s.net,sizeof(Net),1,f)==1);fclose(f);}
   if(step==steps)break;
  }
  static Net grad;static Table dt;memset(&grad,0,sizeof grad);memset(&dt,0,sizeof dt);
  for(int i=0;i<per;i++){
   if(k==groups)k=0;long at=k+(long)(uniform(&g)*(groups-k));int p=order[at];order[at]=order[k];order[k++]=p;
   static Cache c[MOST][49];static Board b[MOST][49];float d[MOST][49],mean[MOST]={0},shift[MOST]={0},rise[MOST]={0},all=0,allPlay=0;int labelled=0,live[MOST]={0},many=start[p+1]-start[p];
   for(int r=0;r<many;r++){int q=start[p]+r;
    for(int j=0;j<49;j++)if(L[q][j].left){Board *x=&b[r][j];*x=board(L[q]+j);float v=forward(x,&s.net,&online,&c[r][j]),e=v-.001f*Y[q][j][depth];d[r][j]=e;shift[r]+=v-.001f*Y[q][j][0];mean[r]+=e/49;live[r]++;if(!none[q]){off+=e*e;seen++;}}
    if(play){rise[r]=shift[r]/49-play[q];allPlay+=rise[r]/many;}
    if(!none[q]){all+=mean[r];labelled++;}}
   if(labelled)all/=labelled;
   for(int r=0;r<many;r++){int q=start[p]+r;if(!live[r])continue;float w=weight[q]/per,teach=!none[q],pull=play?playWeight*(rise[r]-allPlay):0;shift[r]/=live[r];if(play){missed+=(rise[r]-allPlay)*(rise[r]-allPlay);rivals++;}
    for(int j=0;j<49;j++)if(L[q][j].left)back(&c[r][j],w*(teach*(leafWeight*d[r][j]+group*mean[r]+gapWeight*(mean[r]-all))+pull)/49,probability(&s.net,&c[r][j]),&grad,&dt,&b[r][j]);
    if(hold>0)for(int h=0;h<8;h++){
     int j=(int)(uniform(&g)*49);if(L[q][j].left<2)continue;Board a[MAXC];int count=choices(&b[r][j],(int)(uniform(&g)*7),a);if(!count)continue;
     Board *x=a+(int)(uniform(&g)*count);if(x->finished)continue;x->horizon=L[q][j].left-1;Cache o,m;
     float e=forward(x,&s.net,&online,&m)-forward(x,&old,&before,&o)-shift[r];back(&m,w*hold*e/8,probability(&s.net,&m),&grad,&dt,x);
    }
   }
  }
  kernelGradient(&grad,&dt);learningRate=peak*(step<200?(step+1)/200.f:1)*(.05f+.95f*.5f*(1+cosf((float)M_PI*step/steps)));update(&grad);
 }
}
