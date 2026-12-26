/* Trains the pruning network (pruner.h) in C, from an existing one or from random weights: tools/pruner.py's recipe without PyTorch.
     prunetrain START OUT SEED STEPS RATE HOLES SECOND RECORDS...    START: a pruner, or - for random weights. RECORDS: prunedata's
   A batch is 1,024 boards. HOLES: the share of them with two or more covered holes, or 0 for the boards as they come. SECOND=0, or a power: a piece counts more the more
   the pruner is losing on it now, 1 + SECOND x (value lost by its best-scored landing / 100), at most 1 + 10 x SECOND.
   WITHIN=share in the environment: the value lost by the best of those kept at that share of the odds instead, which is what a search loses.
     prunetrain judge NET RECORDS > CSV    block,holes (0, 1 or 2 for more),mass,pieces,replies kept,best lost,value lost, as sums. A block is a tenth of a file: 10 in all
     prunetrain ten NET RECORDS > CSV      with WORTH=1: block,kind (0 no gap, 1 open, 2 roofed, 3 the replies whose best landing makes a roof),share,weight,kept,lost: at most 8 kept, lost in % of the chance after that piece, sums weighted by what's at stake
   UNIT in the environment is what a unit of the records' values is in points, 1 for prunedata's. KINDS=1: judge sorts boards by the records' pieces left, 0 to 2, in place of holes.
   Build: gcc -O3 -march=native -mprefer-vector-width=512 -ffast-math -fopenmp and the -D flags of prunescreen.
   Soft cross-entropy against softmax(-regret / T) over each piece's landings, T=40 in the environment. The rate falls in a straight line to 3%. OUT is an average that follows. */
#include "board.h"
#include <omp.h>
#include "pruner.h"
#ifndef WORTH // WORTH=1: records of src/tenprunedata.c, where a piece counts for what its best landing is worth, and "prunetrain ten"
#define WORTH 0
#endif
#if WORTH
typedef struct {uint16_t rows[20],lines,left;_Float16 g[LANDINGS],worth[7],count;uint16_t kind,roofs;} Rec;
#else
typedef struct {uint16_t rows[20],lines,left;_Float16 g[LANDINGS];} Rec;
#endif
enum {Params=sizeof(Pruner)/4,Batch=1024};
static Pruner net,ema,m1,m2;static Pruner *part;
static const int first[8]={0,40,60,140,220,260,300,380};
static int covered(const Rec *d){int n=0;uint16_t above=0;for(int y=0;y<20;y++){n+=__builtin_popcount(above&~d->rows[y]&1023);above|=d->rows[y];}return n;}
#define SIMD _Pragma("omp simd")
static void down(int in,int out,const float *x,const float *w,float *y){memcpy(y,w+in*out,out*sizeof *y);for(int i=0;i<in;i++){float v=x[i];if(v){const float *a=w+i*out;SIMD for(int j=0;j<out;j++)y[j]+=v*a[j];}}}
static void up(int in,int out,const float *x,const float *w,float *g,const float *dy,float *dx){ // weights' gradient, and dx if wanted
 for(int i=0;i<in;i++){const float *a=w+i*out;float *b=g+i*out,v=x[i],s=0;if(v)SIMD for(int j=0;j<out;j++)b[j]+=v*dy[j];if(dx){_Pragma("omp simd reduction(+:s)") for(int j=0;j<out;j++)s+=a[j]*dy[j];dx[i]+=s;}}
 SIMD for(int j=0;j<out;j++)g[in*out+j]+=dy[j];
}
typedef struct {float a[18][10][PH],r[18][PR],c[10][PH],j[PJ],h[PD],e[PD],s[PD],z[LANDINGS];uint16_t w[18][10];float byCol[10][18][PH];} Pass;
static void run(const Pruner *n,const Rec *d,Pass *t){
 for(int y=0;y<18;y++)for(int x=0;x<10;x++){unsigned p=0;for(int i=0;i<4;i++){unsigned row=y+i<20?1u<<11|d->rows[y+i]<<1|1:4095;p|=(row>>(9-x)&7)<<(9-3*i);}t->w[y][x]=p;
  float *v=t->a[y][x];memcpy(v,n->conv[12],sizeof n->conv[12]);for(int k=0;k<12;k++)if(p>>(11-k)&1)SIMD for(int f=0;f<PH;f++)v[f]+=n->conv[k][f];SIMD for(int f=0;f<PH;f++)v[f]=v[f]>0?v[f]:0;memcpy(t->byCol[x][y],v,sizeof t->byCol[x][y]);}
 for(int y=0;y<18;y++){down(10*PH,PR,t->a[y][0],n->rows[0],t->r[y]);for(int k=0;k<PR;k++)t->j[y*PR+k]=t->r[y][k]=fmaxf(t->r[y][k],0);}
 for(int x=0;x<10;x++){down(18*PH,PH,t->byCol[x][0],n->cols[0],t->c[x]);for(int k=0;k<PH;k++)t->j[18*PR+x*PH+k]=t->c[x][k]=fmaxf(t->c[x][k],0);}
 float *q=t->j+18*PR+10*PH;q[0]=d->lines/130.f;q[1]=(d->lines<10?d->lines:10)/10.f;q[2]=d->lines<=4;
 down(PJ,PD,t->j,n->d1[0],t->h);for(int k=0;k<PD;k++)t->h[k]=fmaxf(t->h[k],0);
 down(PD,PD,t->h,n->d2[0],t->e);for(int k=0;k<PD;k++)t->e[k]=fmaxf(t->e[k],0),t->s[k]=t->h[k]+t->e[k];
 down(PD,LANDINGS,t->s,n->out[0],t->z);
}
static void back(const Pruner *n,Pass *t,const float *dz,Pruner *g){
 float ds[PD]={0},dh[PD],dj[PJ]={0},da[18][10][PH]={0},db[10][18][PH]={0};up(PD,LANDINGS,t->s,n->out[0],g->out[0],dz,ds);memcpy(dh,ds,sizeof dh);
 for(int k=0;k<PD;k++)if(t->e[k]<=0)ds[k]=0;up(PD,PD,t->h,n->d2[0],g->d2[0],ds,dh);
 for(int k=0;k<PD;k++)if(t->h[k]<=0)dh[k]=0;up(PJ,PD,t->j,n->d1[0],g->d1[0],dh,dj);for(int k=0;k<PJ;k++)if(t->j[k]<=0)dj[k]=0;
 for(int y=0;y<18;y++)up(10*PH,PR,t->a[y][0],n->rows[0],g->rows[0],dj+y*PR,da[y][0]);
 for(int x=0;x<10;x++)up(18*PH,PH,t->byCol[x][0],n->cols[0],g->cols[0],dj+18*PR+x*PH,db[x][0]);
 for(int y=0;y<18;y++)for(int x=0;x<10;x++){float v[PH];for(int f=0;f<PH;f++)v[f]=t->a[y][x][f]>0?da[y][x][f]+db[x][y][f]:0;for(int k=0;k<12;k++)if(t->w[y][x]>>(11-k)&1)SIMD for(int f=0;f<PH;f++)g->conv[k][f]+=v[f];SIMD for(int f=0;f<PH;f++)g->conv[12][f]+=v[f];}
}
static float temperature=40,second,within,unit=1;
static double slope(const Rec *d,const float *z,float *dz){ // the loss, and its slope by score
 double loss=0;memset(dz,0,LANDINGS*sizeof *dz);
 for(int p=0;p<7;p++){int a=first[p],b=first[p+1],best=-1;float top=-INFINITY,sp=0,sq=0,P[80],Q[80];
  for(int i=a;i<b;i++)if(d->g[i]>=0&&z[i]>top)top=z[i],best=i;if(best<0)continue;
  for(int i=a;i<b;i++){int ok=d->g[i]>=0;P[i-a]=ok?expf(z[i]-top):0;Q[i-a]=ok?expf(-(float)d->g[i]*unit/temperature):0;sp+=P[i-a];sq+=Q[i-a];}
  float lost=d->g[best]*unit;
  if(within){ // the least lost among the best-scored that hold this share of the odds
   float got=0;char used[80]={0};for(;got<within*sp;){int m=-1;for(int i=a;i<b;i++)if(d->g[i]>=0&&!used[i-a]&&(m<0||z[i]>z[m]))m=i;if(m<0)break;used[m-a]=1;got+=P[m-a];lost=fminf(lost,d->g[m]*unit);}}
  float w=1+second*fminf(lost/100,10);
#if WORTH
  w*=d->worth[p];
#endif
  for(int i=a;i<b;i++)if(d->g[i]>=0){float x=P[i-a]/sp,y=Q[i-a]/sq;dz[i]=w*(x-y)/7;if(y>0)loss-=y*log(fmaxf(x,1e-30f))/7;}
 }
 return loss;
}
static void load(const char *f,Pruner *n){int size[3];FILE *h=fopen(f,"rb");if(!h||fread(size,4,3,h)!=3||size[0]!=PH||size[1]!=PR||size[2]!=PD||fread(n,sizeof *n,1,h)!=1)exit(1);fclose(h);}
static void store(const char *f,const Pruner *n){int size[3]={PH,PR,PD};FILE *h=fopen(f,"wb");if(!h||fwrite(size,4,3,h)!=3||fwrite(n,sizeof *n,1,h)!=1||fclose(h))exit(1);}
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
int main(int c,char **v){
 if(getenv("UNIT"))unit=atof(getenv("UNIT"));
 if(c==4&&!strcmp(v[1],"check")){load(v[2],&net);FILE *f=fopen(v[3],"rb");Rec d;static Pass t;if(!f||fread(&d,sizeof d,1,f)!=1)return 1; // the scores of the first record, and the slope against small steps
  run(&net,&d,&t);for(int i=0;i<LANDINGS;i++)printf("%.5f\n",t.z[i]);static Pruner g;float dz[LANDINGS];slope(&d,t.z,dz);back(&net,&t,dz,&g);
  for(int k=0;k<12;k++){long i=(k*7919L*31+k%3*50)%Params;if(k<4)i=k*37;float keep=((float*)&net)[i],e=2e-3f;double l[2];for(int s=0;s<2;s++){((float*)&net)[i]=keep+(s?e:-e);run(&net,&d,&t);float x[LANDINGS];l[s]=slope(&d,t.z,x);}((float*)&net)[i]=keep;fprintf(stderr,"weight %ld: %.6f by steps, %.6f here\n",i,(l[1]-l[0])/(2*e),((float*)&g)[i]);}
  return 0;}
#if WORTH
 if(c==4&&!strcmp(v[1],"ten")){
  initTables();if(!prunerLoad(v[2]))return 1;int f=open(v[3],O_RDONLY);struct stat st;if(f<0||fstat(f,&st))return 1;long n=st.st_size/sizeof(Rec);const Rec *d=mmap(0,st.st_size,PROT_READ,MAP_SHARED,f,0);if(d==MAP_FAILED)return 1;
  enum {M=60};static double sum[20][4][M][3]; // shares .5 to .9999
#pragma omp parallel for reduction(+:sum) schedule(static)
  for(long i=0;i<n;i++){
   uint32_t col[10]={0};for(int j=0;j<10;j++)for(int y=0;y<20;y++)col[j]|=(uint32_t)(d[i].rows[y]>>(9-j)&1)<<(19-y);float z[LANDINGS];prunerPass(col,d[i].rows,d[i].lines,z);
   for(int p=0;p<7;p++){float y[80],e[80];int k=0,o[80];for(int q=first[p];q<first[p+1];q++)if(d[i].g[q]>=0)y[k]=z[q],e[k++]=d[i].g[q];if(!k)continue;
    float w=d[i].count,top=y[0],all=0,got=0,x=100;for(int j=1;j<k;j++)top=fmaxf(top,y[j]);for(int j=0;j<k;j++)all+=expf(y[j]-top);k=prunerKeep(y,k,8,2,o);int kept=0;
    for(int m=0;m<M;m++){float mass=1-.5f*powf(.865f,m);while(kept<k&&(!kept||got<mass*all)){got+=expf(y[o[kept]]-top);x=fminf(x,e[o[kept]]);kept++;}
     for(int h=0;h<2;h++)if(!h||d[i].roofs>>p&1){double *t=sum[i*20/n][h?3:d[i].kind][m];t[0]+=w;t[1]+=w*kept;t[2]+=w*x*(h?1:(float)d[i].worth[p]);}}}
  }
  puts("block,kind,share,weight,kept,lost");for(int b=0;b<20;b++)for(int h=0;h<4;h++)for(int m=0;m<M;m++)printf("%d,%d,%.5f,%.6g,%.6g,%.6g\n",b,h,1-.5*pow(.865,m),sum[b][h][m][0],sum[b][h][m][1],sum[b][h][m][2]);
  return 0;}
#endif
 if(c==4&&!strcmp(v[1],"judge")){
  initTables();if(!prunerLoad(v[2]))return 1;int kinds=getenv("KINDS")!=0;int f=open(v[3],O_RDONLY);struct stat st;if(f<0||fstat(f,&st))return 1;long n=st.st_size/sizeof(Rec);const Rec *d=mmap(0,st.st_size,PROT_READ,MAP_SHARED,f,0);if(d==MAP_FAILED)return 1;
  enum {M=41};static double sum[10][3][M][4]; // masses .5 to .9999, even steps in the logarithm of what's left out
#pragma omp parallel for reduction(+:sum) schedule(static)
  for(long i=0;i<n;i++){
   uint32_t col[10]={0};for(int j=0;j<10;j++)for(int y=0;y<20;y++)col[j]|=(uint32_t)(d[i].rows[y]>>(9-j)&1)<<(19-y);float z[LANDINGS];prunerPass(col,d[i].rows,d[i].lines,z);int h=kinds?d[i].left:covered(d+i);h=h>2?2:h;
   for(int p=0;p<7;p++){float y[80],e[80];int k=0,o[80];for(int q=first[p];q<first[p+1];q++)if(d[i].g[q]>=0)y[k]=z[q],e[k++]=d[i].g[q]*unit;if(!k)continue;
    prunerKeep(y,k,k,2,o);float top=y[o[0]],all=0,got=0,x=INFINITY;for(int j=0;j<k;j++)all+=expf(y[j]-top);int kept=0;
    for(int m=0;m<M;m++){float mass=1-.5f*powf(.8f,m);while(kept<k&&(!kept||got<mass*all)){got+=expf(y[o[kept]]-top);x=fminf(x,e[o[kept]]);kept++;}double *t=sum[i*10/n][h][m];t[0]++;t[1]+=kept;t[2]+=x>0;t[3]+=x;}}
  }
  puts("block,holes,share,pieces,replies kept,best lost,value lost");
  for(int b=0;b<10;b++)for(int h=0;h<3;h++)for(int m=0;m<M;m++)printf("%d,%d,%.5f,%.0f,%.0f,%.0f,%.1f\n",b,h,1-.5*pow(.8,m),sum[b][h][m][0],sum[b][h][m][1],sum[b][h][m][2],sum[b][h][m][3]);
  return 0;}
 if(c<9)return 1;int seed=atoi(v[3]);long steps=atol(v[4]);float peak=atof(v[5]),share=atof(v[6]);second=atof(v[7]);if(getenv("T"))temperature=atof(getenv("T"));if(getenv("WITHIN"))within=atof(getenv("WITHIN"));
 Pieces r={seed*7919u+3};
 if(strcmp(v[1],"-"))load(v[1],&net);else{float *w=(float*)&net;struct {int in,out;}l[]={{12,PH},{10*PH,PR},{18*PH,PH},{PJ,PD},{PD,PD},{PD,LANDINGS}};for(int k=0;k<6;k++){float a=1/sqrtf(l[k].in);for(int i=0;i<(l[k].in+1)*l[k].out;i++)*w++=a*(2*uniform(&r)-1);}} // PyTorch's own start
 ema=net;int files=c-8;Rec **z=malloc(files*sizeof *z);long total=0,*n=malloc(files*sizeof *n);
 for(int i=0;i<files;i++){int f=open(v[8+i],O_RDONLY);struct stat s;if(f<0||fstat(f,&s))return 1;n[i]=s.st_size/sizeof(Rec);z[i]=mmap(0,n[i]*sizeof(Rec),PROT_READ,MAP_SHARED,f,0);if(z[i]==MAP_FAILED)return 1;total+=n[i];}
 const Rec **with=malloc(total*sizeof *with),**all=malloc(total*sizeof *all),**without=malloc(total*sizeof *without);long a=0,b=0,k=0;
 for(int i=0;i<files;i++)for(long j=0;j<n[i];j++){const Rec *d=z[i]+j;all[k++]=d;if(share){if(covered(d)>=2)with[a++]=d;else without[b++]=d;}}
 int threads=omp_get_max_threads();part=calloc(threads,sizeof *part);double sum=0,began=omp_get_wtime();fprintf(stderr,"%ld boards, %ld with two holes or more, %d weights\n",total,a,Params);
 for(long t=1;t<=steps;t++){
  const Rec *pick[Batch];for(int i=0;i<Batch;i++)pick[i]=!share?all[(long)(uniform(&r)*total)]:uniform(&r)<share?with[(long)(uniform(&r)*a)]:without[(long)(uniform(&r)*b)];
  double l=0;memset(part,0,threads*sizeof *part);
#pragma omp parallel for reduction(+:l) schedule(static)
  for(int i=0;i<Batch;i++){static __thread Pass p;float dz[LANDINGS];run(&net,pick[i],&p);l+=slope(pick[i],p.z,dz);back(&net,&p,dz,part+omp_get_thread_num());}
  sum+=l/Batch;float rate=peak*(1-.97f*t/steps),c1=1-powf(.9f,t),c2=1-powf(.999f,t),f=1-fminf(.999f,t/(t+10.f));float *W=(float*)&net,*E=(float*)&ema,*A=(float*)&m1,*B=(float*)&m2;
#pragma omp parallel for simd schedule(static)
  for(int i=0;i<Params;i++){float g=0;for(int q=0;q<threads;q++)g+=((float*)(part+q))[i];g/=Batch;A[i]+=.1f*(g-A[i]);B[i]+=.001f*(g*g-B[i]);W[i]-=rate*A[i]/c1/(sqrtf(B[i]/c2)+1e-8f);E[i]+=f*(W[i]-E[i]);}
  if(t%1000==0||t==steps){printf("step %ld loss %.4f %.0fs\n",t,sum/(t%1000?t%1000:1000),omp_get_wtime()-began);fflush(stdout);sum=0;store(v[2],&ema);}
 }
}
