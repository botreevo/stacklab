// As playfit.c, but it corrects the boards the search's values come from, so that the search's gaps move to the playouts', not the network's plain ones.
// usage: searchfit SEED STEPS IN.bin OUT.bin TRAIN.csv VALID.csv TRAIN.leaves VALID.leaves     build with the network's own flags; leaves from src/leaves.c
// A line is a landing: seed,race,position,left,candidate,points,search,before,after,then the mean playout of each half after 3 pieces and of each
// half after 10 (points from before the move). Landings of a position are together, the player's choice first.
// MARK=10 or 3 picks the label. RATE is the highest learning rate, HOLD the weight that holds other landings,
// LEVEL the weight that holds the mean of a position's labelled landings (their differences come from the labels),
// FREE=1 takes that mean from the labels too, and the other landings are held to move with it, PER positions a step, EVERY writes OUT.bin.STEP.
// CHOICE=W adds W*HEAT times what a soft choice between the landings (softmax of the search's values, HEAT points wide) gives up against
// the playouts, and SQUARES=G weighs the squared gaps, 1 if not given. So SQUARES=0 CHOICE=1 teaches only which landing is better.
// The playouts enter that loss linearly, so their noise doesn't bias it.
// NEAR=H fits each rival's gap to the player's choice by itself, weighted by exp(-(gap/H)^2/2), the gap being IN.bin's search's, in points, and
// the weights averaging 1. They don't depend on the playouts, so the values aimed at stay the true ones: close calls just count for more.
// HOLED=W counts a position W times whose board before the move has two or more holes (empty cells with a filled one above), the weights averaging 1.
// SAVE=FILE writes the whole state there every SAVES steps (1,000), and a run that finds it goes on from it, to the same bytes. Same arguments, or the result is wrong.
// EVERY steps it prints, on VALID, the variance of what the network's plain gaps miss of the 10-piece playouts' gaps, without the playouts' noise:
// halves are multiplied, after the best line through the network's gap. Points squared.
#include "../src/zen.c"
#include <sys/mman.h>
#ifndef LEAVES // boards a landing: 49 two pieces ahead, 7 one ahead (src/leaves.c with -DDEEPER=0)
#define LEAVES 49
#endif
enum {Most=4,Held=8};
typedef struct {uint16_t rows[20];int16_t left;} Leaf;
typedef struct {uint16_t before[20];short left,k;long at;float own[Most],y[Most],a[Most],b[Most],was[Most];} Position; // at: its first landing's line
static Board board(const uint16_t *r,int left){Board b={0};for(int i=0;i<20;i++)for(int j=0;j<10;j++)if(r[i]>>(9-j)&1)flip(&b,i,j);b.horizon=left;return b;}
static void rows(const char *s,uint16_t *r){for(int i=0;i<20;i++){char h[4]={s[3*i],s[3*i+1],s[3*i+2]};r[i]=strtoul(h,0,16);}}
static Position *load(const char *name,const char *leaves,int mark,long *n,Leaf (**l)[LEAVES]){
 FILE *f=fopen(name,"r");assert(f);static char line[600];long room=0,at0=0;Position *p=0;*n=0;
 while(fgets(line,sizeof line,f)){
  int seed,race,at,left,c,points;float own,m[4];char b[64],a[64];
  assert(sscanf(line,"%d,%d,%d,%d,%d,%d,%f,%60[0-9a-f],%60[0-9a-f],%f,%f,%f,%f",&seed,&race,&at,&left,&c,&points,&own,b,a,m,m+1,m+2,m+3)==13);
  if(!c){if(*n==room)p=realloc(p,(room=room*2+1024)*sizeof*p);p[*n]=(Position){.left=left-1,.at=at0};rows(b,p[*n].before);++*n;}
  Position *q=p+*n-1;assert(c==q->k&&c<Most);q->k++;at0++;q->own[c]=.001f*own;q->y[c]=.001f*(mark==3?m[0]+m[1]:m[2]+m[3])/2;q->a[c]=m[2];q->b[c]=m[3];
 }
 fclose(f);f=fopen(leaves,"rb");assert(f);fseek(f,0,SEEK_END);assert(ftell(f)==(long)(at0*sizeof**l));*l=mmap(0,at0*sizeof**l,PROT_READ,MAP_SHARED,fileno(f),0);assert(*l!=MAP_FAILED);fclose(f);return p; // mapped, so fits running together share it
}
static float leafSum(const Leaf *l,const Net *net,const Table *t){float v=0;for(int i=0;i<LEAVES;i++)if(l[i].left){Cache c;Board b=board(l[i].rows,l[i].left);v+=forward(&b,net,t,&c)/LEAVES;}return v;}
static int holed(const Position *p){int n=0,roof=0;for(int i=0;i<20;i++){n+=__builtin_popcount(roof&~p->before[i]);roof|=p->before[i];}return n>1;}
static double missed(const Position *p,long n,Leaf (*l)[LEAVES],const Net *net,const Table *t,double *slope){
 double g=0,y=0,gg=0,gy=0,N=0;static float *G,*A,*B;G=realloc(G,n*3*sizeof*G);A=realloc(A,n*3*sizeof*A);B=realloc(B,n*3*sizeof*B);long m=0;
 for(long i=0;i<n;i++){float v[Most];for(int j=0;j<p[i].k;j++){v[j]=1000*(p[i].own[j]+leafSum(l[p[i].at+j],net,t)-p[i].was[j]);
   if(j){G[m]=v[j]-v[0];A[m]=p[i].a[j]-p[i].a[0];B[m]=p[i].b[j]-p[i].b[0];double z=(A[m]+B[m])/2;g+=G[m];y+=z;gg+=G[m]*G[m];gy+=G[m]*z;m++;}}}
 N=m;double s=(gy-g*y/N)/(gg-g*g/N),c=(y-s*g)/N,e=0;for(long i=0;i<m;i++)e+=(A[i]-s*G[i]-c)*(B[i]-s*G[i]-c);*slope=s;return e/N;
}
int main(int argc,char **argv){
 assert(argc==9);unsigned seed=atoi(argv[1]);long steps=atol(argv[2]);initTables();initBasis();init(seed);
 float peak=getenv("RATE")?atof(getenv("RATE")):1e-4f,hold=getenv("HOLD")?atof(getenv("HOLD")):1,level=getenv("LEVEL")?atof(getenv("LEVEL")):0;int loose=getenv("FREE")&&atoi(getenv("FREE"));int per=getenv("PER")?atoi(getenv("PER")):64,mark=getenv("MARK")?atoi(getenv("MARK")):10;float gap=getenv("SQUARES")?atof(getenv("SQUARES")):1,choose=getenv("CHOICE")?atof(getenv("CHOICE")):0,heat=(getenv("HEAT")?atof(getenv("HEAT")):20)*.001f,near=(getenv("NEAR")?atof(getenv("NEAR")):0)*.001f,scale=1,extra=getenv("HOLED")?atof(getenv("HOLED")):1,even=1;long every=getenv("EVERY")?atol(getenv("EVERY")):500;
 FILE *f=fopen(argv[3],"rb");assert(f&&fread(&s.net,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);memset(&s.m,0,sizeof s.m);memset(&s.v,0,sizeof s.v);build(&s.net,&online);
#if SEES
 if(getenv("NEWRATE"))seenRate=atof(getenv("NEWRATE")); // for the weights that SEES adds
#endif
 static Net old;static Table before;old=s.net;before=online;
 long n,nv;Position *p=0,*v=0;Leaf (*L)[LEAVES],(*Lv)[LEAVES];p=load(argv[5],argv[7],mark,&n,&L);v=load(argv[6],argv[8],10,&nv,&Lv);const char *save=getenv("SAVE");FILE *from=save?fopen(save,"rb"):0;for(int w=!!from;w<2;w++)for(long i=0;i<(w?nv:n);i++)for(int j=0;j<(w?v:p)[i].k;j++)(w?v:p)[i].was[j]=leafSum((w?Lv:L)[(w?v:p)[i].at+j],&old,&before);
 if(near){double sum=0,m=0;for(long i=0;i<n;i++)for(int j=1;j<p[i].k;j++,m++){float g=(p[i].own[j]-p[i].own[0])/near;sum+=exp(-g*g/2);}scale=m/sum;printf("near gaps count %.2f times\n",scale);}
 if(extra!=1){long h=0;for(long i=0;i<n;i++)h+=holed(p+i);even=n/(n+(extra-1)*h);printf("%ld positions with two holes count %.2f times, the others %.2f\n",h,extra*even,even);}
 double line,e=missed(v,nv,Lv,&s.net,&online,&line);
 printf("%ld positions, %ld to check\nstep 0 missed %.0f slope %.3f\n",n,nv,e,line);fflush(stdout);
 Pieces g={seed*7919u+18};long k=0;double fitted=0,held=0;long shown=0,done=0;
#define STATE(io,f) (io(&s,sizeof s,1,f)==1&&io(&done,sizeof done,1,f)==1&&io(&k,sizeof k,1,f)==1&&io(&g,sizeof g,1,f)==1&&io(&adamStep,sizeof adamStep,1,f)==1&&io(&fitted,sizeof fitted,1,f)==1&&io(&held,sizeof held,1,f)==1&&io(&shown,sizeof shown,1,f)==1&&io(p,sizeof*p,n,f)==(size_t)n)
 if(from){assert(STATE(fread,from)&&fgetc(from)==EOF);fclose(from);build(&s.net,&online);printf("going on from step %ld\n",done);fflush(stdout);}
 for(long step=done+1;step<=steps;step++){
  static Net grad;static Table dt;memset(&grad,0,sizeof grad);memset(&dt,0,sizeof dt);
  for(int i=0;i<per;i++){
   if(k==n)k=0;long m=k+(long)(uniform(&g)*(n-k));Position q=p[m];float shift=0;p[m]=p[k];p[k++]=q;
   static Cache c[Most][LEAVES];static Board b[Most][LEAVES];float e[Most],u[Most],soft[Most],mean=0,rise=0,worth=0,counts=extra==1?1:even*(holed(&q)?extra:1);
   for(int j=0;j<q.k;j++){Leaf *l=L[q.at+j];float now=0;for(int i=0;i<LEAVES;i++)if(l[i].left){b[j][i]=board(l[i].rows,l[i].left);now+=forward(b[j]+i,&s.net,&online,c[j]+i)/LEAVES;}
    now-=q.was[j];shift+=now/q.k;u[j]=q.own[j]+now;e[j]=u[j]-q.y[j];mean+=e[j]/q.k;}
   {float top=u[0],z=0;for(int j=1;j<q.k;j++)top=fmaxf(top,u[j]);for(int j=0;j<q.k;j++)z+=soft[j]=expf((u[j]-top)/heat);for(int j=0;j<q.k;j++)worth+=(soft[j]/=z)*q.y[j];}
   rise=loose?mean:shift;if(!loose)shift=0;
   float pull[Most];for(int j=0;j<q.k;j++)pull[j]=e[j]-mean;
   if(near){pull[0]=0;for(int j=1;j<q.k;j++){float g=(q.own[j]-q.own[0])/near;pull[j]=scale*expf(-g*g/2)*(e[j]-e[0])/2;pull[0]-=pull[j];}} // for one rival and weight 1, as without NEAR
   for(int j=0;j<q.k;j++){float d=e[j]-mean;fitted+=d*d/q.k;d=(gap*pull[j]-choose*soft[j]*(q.y[j]-worth)+level*rise)*counts/per/LEAVES;Leaf *l=L[q.at+j];for(int i=0;i<LEAVES;i++)if(l[i].left)back(c[j]+i,d,probability(&s.net,c[j]+i),&grad,&dt,b[j]+i);}
   if(hold>0){ // other landings, of a random piece on the board before: keep what the network said
    Board z=board(q.before,q.left+1),a[MAXC];int count=choices(&z,(int)(uniform(&g)*7),a);
    for(int j=0;j<Held&&count;j++){Board *x=a+(int)(uniform(&g)*count);if(x->finished)continue;x->horizon=q.left;Cache o,w;float d=forward(x,&s.net,&online,&w)-forward(x,&old,&before,&o)-shift;held+=d*d/Held;back(&w,hold*d/per/Held,probability(&s.net,&w),&grad,&dt,x);}
   }
  }
  kernelGradient(&grad,&dt);learningRate=peak*(step<200?step/200.f:1)*(.05f+.95f*.5f*(1+cosf((float)M_PI*step/steps)));update(&grad);shown+=per;
  if(save&&step%(getenv("SAVES")?atol(getenv("SAVES")):1000)==0&&step<steps){done=step;char name[600];snprintf(name,sizeof name,"%s.new",save);f=fopen(name,"wb");assert(f&&STATE(fwrite,f)&&!fclose(f)&&!rename(name,save));}
  if(step%every==0||step==steps){
   e=missed(v,nv,Lv,&s.net,&online,&line);printf("step %ld missed %.0f slope %.3f fit %.1f moved %.1f %.0fs\n",step,e,line,1000*sqrt(fitted/shown),1000*sqrt(held/shown),now());fflush(stdout);fitted=held=shown=0;
   char name[600];if(step<steps)snprintf(name,sizeof name,"%s.%ld",argv[4],step);else snprintf(name,sizeof name,"%s",argv[4]);f=fopen(name,"wb");assert(f&&fwrite(&s.net,sizeof(Net),1,f)==1);fclose(f);
  }
 }
}
