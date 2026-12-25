/* Teaches the perfect-ten network the boards at the end of the search's look, from src/tenleaves.c. PLAN.md, "Teaching the perfect-ten network the boards where the search ends". After fitted/leaffit.c, which did it at 340 pieces.
     tenleaffit SEED STEPS IN.bin OUT.bin CHECKS LESSONS...     the first CHECKS files are only to check by. Built as src/endfit.c
   The search averages chances, so in the log of the chance a board counts by its share p of its landing's value, and a landing is off by the sum of p x its boards' errors.
   Loss of a landing: LEAF x sum of p x error^2 + GROUP x (the landing's error)^2 + GAP x (that less its position's mean)^2. Positions count by their weight. HOLD x the square of what other replies on the same boards move, less the mean move of the taught ones.
   RATE is the highest learning rate, PER positions a step. Every EVERY steps it prints the share of the correction learned, over boards, landings and gaps between rivals. SAVE=1 writes OUT.bin.STEP then too. */
#define main goalsMain
#include "../src/goals.c"
#undef main
#include "../src/tenleaves.h"
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
static float setting(const char*name,float other){char*v=getenv(name);return v?atof(v):other;}
static float low(float z){return z<-8?-8:z>10?10:z;}
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+1e-9*t.tv_nsec;}
static float asLog(float v){return low(logf(fmaxf(v,1e-9f)*1e-5f)+10);} // from 100,000 x the chance to the network's output
static Board boardAt(const Leaf*l){Board b={0};for(int y=0;y<20;y++)for(int x=0;x<10;x++)if(l->rows[y]>>(9-x)&1)flip(&b,y,x);b.horizon=l->left;return b;}
typedef struct{Landing**at;long n,room;}Set; // the first landing of each position
static void load(Set*s,const char*name){int f=open(name,O_RDONLY);struct stat t;assert(f>=0&&!fstat(f,&t)&&t.st_size%sizeof(Landing)==0);long n=t.st_size/sizeof(Landing);Landing*p=mmap(0,t.st_size,PROT_READ,MAP_SHARED,f,0);assert(p!=MAP_FAILED);close(f);
 for(long i=0;i<n;i+=p[i].many){if(s->n==s->room)s->at=realloc(s->at,(s->room=2*s->room+1024)*sizeof*s->at);s->at[s->n++]=p+i;}}
static void sharesOf(const Landing*l,float*p){double sum=0;for(int j=0;j<49;j++)sum+=p[j]=l->leaf[j].left>0?l->leaf[j].own+l->leaf[j].label:2*l->leaf[j].own;for(int j=0;j<49;j++)p[j]=sum>0?p[j]/sum:0;}
static void write_(const char*name){FILE*f=fopen(name,"wb");assert(f&&fwrite(&s.net,sizeof(Net),1,f)==1&&!fclose(f));}
int main(int argc,char**argv){
 assert(argc>6);unsigned seed=atoi(argv[1]);long steps=atol(argv[2]);int checks=atoi(argv[5]);initTables();initBasis();
 float peak=setting("RATE",1e-4f),leafWeight=setting("LEAF",1),group=setting("GROUP",1),gapWeight=setting("GAP",20),hold=setting("HOLD",.03f);int per=setting("PER",8),every=setting("EVERY",5000);
 FILE*f=fopen(argv[3],"rb");assert(f&&fread(&s.net,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.net,&online);static Net old;static Table before;old=s.net;before=online;
 Set learn={0},check={0};for(int i=6;i<argc;i++)load(i-6<checks?&check:&learn,argv[i]);double weights=0,off=0;for(long i=0;i<learn.n;i++)weights+=learn.at[i]->weight/learn.n;
 for(long i=0;i<check.n&&i<200;i++)for(int j=0;j<49;j++){Leaf*l=check.at[i]->leaf+j;if(l->left>0){Cache c;Board b=boardAt(l);off=fmax(off,fabs(low(forward(&b,&s.net,&online,&c))-asLog(l->own)));}}
 printf("%ld positions, %ld to check; own values agree to %.2g\n",learn.n,check.n,off);assert(off<1e-3);
 Pieces g={seed*7919u+18};long k=0;double fit=0;long seen=0;int*order=malloc(learn.n*sizeof*order);for(long i=0;i<learn.n;i++)order[i]=i;double begun=now();
 for(long step=0;step<=steps;step++){
  if(step%every==0||step==steps){
   double e=0,z=0,ez=0,zz=0,eg=0,zg=0,drift=0;
   for(long v=0;v<check.n;v++){Landing*l=check.at[v];double w=l->weight,r[5],t[5],mr=0,mt=0;int m=l->many;
    for(int i=0;i<m;i++){float p[49];sharesOf(l+i,p);r[i]=t[i]=0;for(int j=0;j<49;j++){Leaf*x=l[i].leaf+j;if(x->left<=0||p[j]<=0)continue;Cache c;Board b=boardAt(x);double want=asLog(x->label)-asLog(x->own),d=low(forward(&b,&s.net,&online,&c))-asLog(x->label);e+=w*p[j]*d*d;z+=w*p[j]*want*want;r[i]+=p[j]*d;t[i]+=p[j]*want;}
     ez+=w*r[i]*r[i];zz+=w*t[i]*t[i];drift+=w*(r[i]+t[i])/m;mr+=r[i]/m;mt+=t[i]/m;}
    for(int i=0;i<m;i++)eg+=w*pow(r[i]-mr,2),zg+=w*pow(t[i]-mt,2);}
   printf("step %ld boards %.1f%% landings %.1f%% gaps %.1f%% fit %.4f %.0fs\n",step,100*(1-e/z),100*(1-ez/zz),100*(1-eg/zg),seen?sqrt(fit/seen):0,now()-begun);fflush(stdout);fit=seen=0;
   if(step&&step<steps&&getenv("SAVE")){char name[600];snprintf(name,600,"%s.%ld",argv[4],step);write_(name);}
   if(step==steps)break;}
  static Net grad;static Table dt;memset(&grad,0,sizeof grad);memset(&dt,0,sizeof dt);
  for(int i=0;i<per;i++){if(k==learn.n)k=0;long at=k+(long)(uniform(&g)*(learn.n-k));int id=order[at];order[at]=order[k];order[k++]=id;
   Landing*l=learn.at[id];int m=l->many;static Cache c[5][49];static Board b[5][49];float d[5][49],p[5][49],r[5]={0},shift[5]={0},all=0,w=l->weight/weights/per/m;
   for(int q=0;q<m;q++){sharesOf(l+q,p[q]);for(int j=0;j<49;j++){Leaf*x=l[q].leaf+j;if(x->left<=0||p[q][j]<=0){p[q][j]=0;continue;}b[q][j]=boardAt(x);float v=low(forward(b[q]+j,&s.net,&online,c[q]+j));d[q][j]=v-asLog(x->label);r[q]+=p[q][j]*d[q][j];shift[q]+=p[q][j]*(v-asLog(x->own));}all+=r[q]/m;}
   for(int q=0;q<m;q++){fit+=pow(r[q]-all,2);seen++;
    for(int j=0;j<49;j++)if(p[q][j]>0){float e=d[q][j];e=e>1?1:e<-1?-1:e;backBoth(c[q]+j,w*p[q][j]*(leafWeight*e+group*r[q]+gapWeight*(r[q]-all)),0,&grad,&dt,b[q]+j);}
    if(hold>0)for(int h=0;h<4;h++){int j=(int)(uniform(&g)*49);if(p[q][j]<=0)continue;Board a[MAXC];int count=choices(b[q]+j,(int)(uniform(&g)*7),a);if(!count)continue;Board*x=a+(int)(uniform(&g)*count);
     if(x->finished||(x->linesCleared>b[q][j].linesCleared&&x->tetrises==b[q][j].tetrises))continue;x->horizon=l[q].leaf[j].left-1;Cache o,n;float was=forward(x,&old,&before,&o);if(was<=-8)continue;float e=low(forward(x,&s.net,&online,&n))-low(was)-shift[q];e=e>1?1:e<-1?-1:e;backBoth(&n,w*hold*e/4,0,&grad,&dt,x);}}}
  kernelGradient(&grad,&dt);learningRate=peak*(step<200?(step+1)/200.f:1)*(.05f+.95f*.5f*(1+cosf((float)M_PI*step/steps)));update(&grad);}
 write_(argv[4]);
}
