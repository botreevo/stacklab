/* Teaches the perfect-ten network the boards at the end of the search's look, from src/tenleaves.c. PLAN.md, "Teaching the perfect-ten network the boards where the search ends". After fitted/leaffit.c, which did it at 340 pieces.
     tenleaffit SEED STEPS IN.bin OUT.bin CHECKS LESSONS...     the first CHECKS files are only to check by. Built as src/endfit.c
   The search averages chances, so in the log of the chance a board counts by its share p of its landing's value, and a landing is off by the sum of p x its boards' errors.
   Loss of a landing: LEAF x sum of p x error^2 + GROUP x (the landing's error)^2 + GAP x (that less its position's mean)^2. Positions count by their weight. HOLD x the square of what other replies on the same boards move, less the mean move of the taught ones.
   PLAYS=1: each file has a .plays beside it, and playouts take the labels' place. The gaps between rivals' searched values, as shares of the position's mean by IN.bin, move to the playouts': GAP x (a landing's value less its playouts', less that of its position's mean)^2.
   They enter linearly, so their noise is averaged. LEAF then holds the taught boards near their old values and GROUP the position's mean. The gaps printed are the share learned of what the playouts would correct, their own noise taken out by their halves, and apart for positions with a landing marked in its first leaf's unused (the right-hand column, src/tenleaves.c).
   COLUMNS (1): the weight in learning of positions with a landing marked. 0 leaves them out.
   CUT (.2): one landing's pull is cut there.
   KEEP=file: everything it needs to go on is written there at every reading, and a stopped fit goes on from it.
   HALF=1: learns from the first half of each landing's playouts only. CLOSE=.5: learns from that share of the positions, those whose rivals the search puts closest together, as a share of their mean.
   DUMP=file, with PLAYS: at the end four float64 a kept-out position: its weighted squared gaps to the playouts by the network, by IN.bin (or OLD), the playouts' own noise in them, and 1 for a marked one.
   OLD=file: values in the lessons are that network's, when IN.bin is another one to start from.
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
static int marked(const Landing*l){int any=0;for(int i=0;i<l->many;i++)any|=l[i].leaf[0].unused;return any;}
static float asLog(float v){return low(logf(fmaxf(v,1e-9f)*1e-5f)+10);} // from 100,000 x the chance to the network's output
static Board boardAt(const Leaf*l){Board b={0};for(int y=0;y<20;y++)for(int x=0;x<10;x++)if(l->rows[y]>>(9-x)&1)flip(&b,y,x);b.horizon=l->left;return b;}
typedef struct{Landing**at;float(**plays)[2];long n,room;}Set; // the first landing of each position
static void load(Set*s,const char*name){int f=open(name,O_RDONLY);struct stat t;assert(f>=0&&!fstat(f,&t)&&t.st_size%sizeof(Landing)==0);long n=t.st_size/sizeof(Landing);Landing*p=mmap(0,t.st_size,PROT_READ,MAP_SHARED,f,0);assert(p!=MAP_FAILED);close(f);float(*y)[2]=0;if(getenv("PLAYS")){char w[600];snprintf(w,600,"%s.plays",name);f=open(w,O_RDONLY);assert(f>=0&&!fstat(f,&t)&&t.st_size==8*n);y=mmap(0,8*n,PROT_READ,MAP_SHARED,f,0);assert(y!=MAP_FAILED);close(f);}
 for(long i=0;i<n;i+=p[i].many){if(s->n==s->room){s->at=realloc(s->at,(s->room=2*s->room+1024)*sizeof*s->at);s->plays=realloc(s->plays,s->room*sizeof*s->plays);}s->plays[s->n]=y?y+i:0;s->at[s->n++]=p+i;}}
#define FLOOR .1f // with PLAYS, how much a board worth nothing is still held
static void sharesOf(const Landing*l,float*p){double sum=0;for(int j=0;j<49;j++)sum+=p[j]=l->leaf[j].left>0?l->leaf[j].own+l->leaf[j].label:2*l->leaf[j].own;for(int j=0;j<49;j++)p[j]=sum>0?p[j]/sum:0;}
static int rising(const void*a,const void*b){float x=*(const float*)a,y=*(const float*)b;return (x>y)-(x<y);}
static double scale(const Landing*l){double v=0;for(int i=0;i<l->many;i++)for(int j=0;j<49;j++)v+=l[i].leaf[j].own/49;return v/l->many;} // a position's mean value
static void write_(const char*name){FILE*f=fopen(name,"wb");assert(f&&fwrite(&s.net,sizeof(Net),1,f)==1&&!fclose(f));}
int main(int argc,char**argv){
 assert(argc>6);unsigned seed=atoi(argv[1]);long steps=atol(argv[2]);int checks=atoi(argv[5]);initTables();initBasis();
 float peak=setting("RATE",1e-4f),leafWeight=setting("LEAF",1),group=setting("GROUP",1),gapWeight=setting("GAP",20),hold=setting("HOLD",.03f),cut=setting("CUT",.2f);int per=setting("PER",8),every=setting("EVERY",5000);
 FILE*f=fopen(argv[3],"rb");assert(f&&fread(&s.net,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.net,&online);static Net old;static Table before;old=s.net;before=online;int plays=getenv("PLAYS")!=0;if(getenv("OLD")){f=fopen(getenv("OLD"),"rb");assert(f&&fread(&old,sizeof(Net),1,f)==1);fclose(f);build(&old,&before);}
 Set learn={0},check={0};for(int i=6;i<argc;i++)load(i-6<checks?&check:&learn,argv[i]);double weights=0,off=0;float columns=setting("COLUMNS",1);if(columns==0){long n=0;for(long i=0;i<learn.n;i++)if(!marked(learn.at[i])){learn.at[n]=learn.at[i];learn.plays[n++]=learn.plays[i];}learn.n=n;}
 if(getenv("CLOSE")){float*apart=malloc(4*learn.n),*q=malloc(4*learn.n);for(long i=0;i<learn.n;i++){Landing*l=learn.at[i];double lo=1e30,hi=0;for(int z=0;z<l->many;z++){double v=0;for(int j=0;j<49;j++)v+=l[z].leaf[j].own/49;lo=fmin(lo,v);hi=fmax(hi,v);}apart[i]=q[i]=(hi-lo)/scale(l);}
  qsort(q,learn.n,4,rising);float most=q[(long)(learn.n*atof(getenv("CLOSE")))-1];long n=0;for(long i=0;i<learn.n;i++)if(apart[i]<=most){learn.at[n]=learn.at[i];learn.plays[n++]=learn.plays[i];}learn.n=n;printf("closest: apart by %.3g of the mean at most\n",most);}
 int half=getenv("HALF")!=0;FILE*dump=getenv("DUMP")?fopen(getenv("DUMP"),"wb"):0;
 for(long i=0;i<learn.n;i++)weights+=learn.at[i]->weight*(marked(learn.at[i])?columns:1)/learn.n;
 for(long i=0;i<check.n&&i<200;i++)for(int j=0;j<49;j++){Leaf*l=check.at[i]->leaf+j;if(l->left>0){Cache c;Board b=boardAt(l);off=fmax(off,fabs(low(forward(&b,&old,&before,&c))-asLog(l->own)));}}
 printf("%ld positions, %ld to check; own values agree to %.2g\n",learn.n,check.n,off);assert(off<1e-3);
 Pieces g={seed*7919u+18};long k=0;double fit=0;long seen=0;int*order=malloc(learn.n*sizeof*order);for(long i=0;i<learn.n;i++)order[i]=i;double begun=now();
 long from=0;char*keep=getenv("KEEP");if(keep&&(f=fopen(keep,"rb"))){assert(fread(&from,8,1,f)==1&&fread(&k,8,1,f)==1&&fread(&g,sizeof g,1,f)==1&&fread(&s,sizeof s,1,f)==1&&fread(order,sizeof*order,learn.n,f)==(size_t)learn.n&&fgetc(f)==EOF);fclose(f);build(&s.net,&online);printf("goes on from step %ld\n",from);}
 for(long step=from;step<=steps;step++){
  if(step%every==0||step==steps){
   double e=0,z=0,ez=0,zz=0,eg=0,zg=0,drift=0;
   if(plays)for(int kind=0;kind<2;kind++){double was=0,is=0,noise=0,var=0,level=0,sw=0;for(long v=0;v<check.n;v++){Landing*l=check.at[v];int m=l->many;if((marked(l)!=0)!=kind)continue;double w=l->weight,S=scale(l),V[5],O[5],a=0,b=0,h=0;float(*y)[2]=check.plays[v];
     for(int i=0;i<m;i++){V[i]=O[i]=0;for(int j=0;j<49;j++){Leaf*x=l[i].leaf+j;O[i]+=x->own/49;if(x->left<=0||x->own<=0){V[i]+=x->own/49;continue;}Cache c;Board q=boardAt(x);V[i]+=x->own/49*exp(low(forward(&q,&s.net,&online,&c))-asLog(x->own));}double t=(y[i][0]+y[i][1])/2;V[i]=(V[i]-t)/S;O[i]=(O[i]-t)/S;a+=V[i]/m;b+=O[i]/m;h+=(y[i][0]-y[i][1])/2/S/m;}
     double d=0,D[4]={0,0,0,kind};for(int i=0;i<m;i++){D[0]+=w*pow(V[i]-a,2);D[1]+=w*pow(O[i]-b,2);D[2]+=w*pow((y[i][0]-y[i][1])/2/S-h,2);is+=w*pow(V[i]-a,2);was+=w*pow(O[i]-b,2);noise+=w*pow((y[i][0]-y[i][1])/2/S-h,2);d+=pow(V[i]-a,2)-pow(O[i]-b,2);}if(dump&&step==steps)fwrite(D,8,4,dump);var+=w*w*d*d;level+=w*(a-b);sw+=w;}
    if(sw>0)printf("step %ld%s gaps %.1f%% +- %.1f, level %+.2f%%, fit %.4f %.0fs\n",step,kind?" right-hand column":"",100*(was-is)/(was-noise),100*sqrt(var)/(was-noise),100*level/sw,seen?sqrt(fit/seen):0,now()-begun);
   }else{for(long v=0;v<check.n;v++){Landing*l=check.at[v];double w=l->weight,r[5],t[5],mr=0,mt=0;int m=l->many;
    for(int i=0;i<m;i++){float p[49];sharesOf(l+i,p);r[i]=t[i]=0;for(int j=0;j<49;j++){Leaf*x=l[i].leaf+j;if(x->left<=0||p[j]<=0)continue;Cache c;Board b=boardAt(x);double want=asLog(x->label)-asLog(x->own),d=low(forward(&b,&s.net,&online,&c))-asLog(x->label);e+=w*p[j]*d*d;z+=w*p[j]*want*want;r[i]+=p[j]*d;t[i]+=p[j]*want;}
     ez+=w*r[i]*r[i];zz+=w*t[i]*t[i];drift+=w*(r[i]+t[i])/m;mr+=r[i]/m;mt+=t[i]/m;}
    for(int i=0;i<m;i++)eg+=w*pow(r[i]-mr,2),zg+=w*pow(t[i]-mt,2);}
   printf("step %ld boards %.1f%% landings %.1f%% gaps %.1f%% fit %.4f %.0fs\n",step,100*(1-e/z),100*(1-ez/zz),100*(1-eg/zg),seen?sqrt(fit/seen):0,now()-begun);}fflush(stdout);fit=seen=0;
   if(step&&step<steps&&getenv("SAVE")){char name[600];snprintf(name,600,"%s.%ld",argv[4],step);write_(name);}
   if(keep&&step>from&&step<steps){char name[600];snprintf(name,600,"%s.t",keep);f=fopen(name,"wb");assert(f&&fwrite(&step,8,1,f)==1&&fwrite(&k,8,1,f)==1&&fwrite(&g,sizeof g,1,f)==1&&fwrite(&s,sizeof s,1,f)==1&&fwrite(order,sizeof*order,learn.n,f)==(size_t)learn.n&&!fclose(f)&&!rename(name,keep));}
   if(step==steps)break;}
  static Net grad;static Table dt;memset(&grad,0,sizeof grad);memset(&dt,0,sizeof dt);
  for(int i=0;i<per;i++){if(k==learn.n)k=0;long at=k+(long)(uniform(&g)*(learn.n-k));int id=order[at];order[at]=order[k];order[k++]=id;
   Landing*l=learn.at[id];int m=l->many;static Cache c[5][49];static Board b[5][49];float d[5][49],p[5][49],r[5]={0},shift[5]={0},all=0,w=l->weight*(marked(l)?columns:1)/weights/per/m;
   for(int q=0;q<m;q++){sharesOf(l+q,p[q]);for(int j=0;j<49;j++){Leaf*x=l[q].leaf+j;if(x->left<=0||p[q][j]<=0){p[q][j]=0;continue;}b[q][j]=boardAt(x);float v=low(forward(b[q]+j,&s.net,&online,c[q]+j));d[q][j]=v-asLog(x->label);r[q]+=p[q][j]*d[q][j];shift[q]+=p[q][j]*(v-asLog(x->own));}all+=r[q]/m;}
   float gap[5],part[5][49],mean=0;if(plays){double S=scale(l),V,to=0;float(*y)[2]=learn.plays[id];for(int q=0;q<m;q++){V=0;for(int j=0;j<49;j++){Leaf*x=l[q].leaf+j;double u=x->own/49/S;if(p[q][j]>0)u*=expf(d[q][j]);part[q][j]=u;V+=u;}gap[q]=V-(half?y[q][0]:(y[q][0]+y[q][1])/2)/S;to+=gap[q]/m;}mean=all;for(int q=0;q<m;q++)gap[q]-=to;}
   for(int q=0;q<m;q++){if(plays)gap[q]=fmaxf(-cut,fminf(cut,gap[q]));fit+=pow(plays?gap[q]:r[q]-all,2);seen++;
    for(int j=0;j<49;j++)if(p[q][j]>0){float e=d[q][j];e=e>1?1:e<-1?-1:e;backBoth(c[q]+j,plays?w*((p[q][j]+FLOOR/49)*leafWeight*e+p[q][j]*group*mean+gapWeight*gap[q]*part[q][j]):w*p[q][j]*(leafWeight*e+group*r[q]+gapWeight*(r[q]-all)),0,&grad,&dt,b[q]+j);}
    if(hold>0)for(int h=0;h<4;h++){int j=(int)(uniform(&g)*49);if(p[q][j]<=0)continue;Board a[MAXC];int count=choices(b[q]+j,(int)(uniform(&g)*7),a);if(!count)continue;Board*x=a+(int)(uniform(&g)*count);
     if(x->finished||(x->linesCleared>b[q][j].linesCleared&&x->tetrises==b[q][j].tetrises))continue;x->horizon=l[q].leaf[j].left-1;Cache o,n;float was=forward(x,&old,&before,&o);if(was<=-8)continue;float e=low(forward(x,&s.net,&online,&n))-low(was)-shift[q];e=e>1?1:e<-1?-1:e;backBoth(&n,w*hold*e/4,0,&grad,&dt,x);}}}
  kernelGradient(&grad,&dt);learningRate=peak*(step<200?(step+1)/200.f:1)*(.05f+.95f*.5f*(1+cosf((float)M_PI*step/steps)));update(&grad);}
 if(dump)fclose(dump);write_(argv[4]);
}
