/* A network whose parts of the board can look at each other (SPATIAL=1, ATTENTION=n layers). It has the same calls as spatial.h.

   The board is 16 parts: six groups of rows, which overlap, and the ten columns. The first steps are spatial.h's: WIDTH filters 4 high by 3 wide, then
   ROWF numbers for each of the 18 windows of rows and COLF for each column. Three windows of rows together make a part. Every part becomes KNOWS
   numbers, plus its own constants for where it is. Then n times over:
     every part looks at all 16. In each of HEADS ways it asks a question, and takes what the others offer in proportion to e^(how well they answer).
     PAIRS: a constant for each pair of parts and each way of looking is added to how well they answer, so that a part can learn where to look too;
     every part then works on what it has by itself, through WORK hidden units.
   Both add to the part's numbers, and both read them scaled to a mean square of 1. The clock is added to every part after the first look, and it goes to
   the hidden layer as in spatial.h, with all the parts' numbers. HID hidden units, and the two outputs.

   forward() is written plainly, and gives the training pass what it needs. cached() is the same function for the slow copy, with AVX-512 (FAST=1). It keeps what
   each part is, asks and offers in the first look, which depend on six rows or three columns of the board alone. The rest is worked out for every board, all 16
   parts at once in a register. tests/attention.c */
#ifndef ROWF
#define ROWF 24
#endif
#ifndef COLF
#define COLF 16
#endif
#ifndef HID
#define HID 64
#endif
#ifndef LEAK
#define LEAK .05f
#endif
#ifndef HEADINIT
#define HEADINIT .1f
#endif
#ifndef KNOWS
#define KNOWS 32
#endif
#ifndef HEADS
#define HEADS 4
#endif
#ifndef WORK
#define WORK 64
#endif
#undef RESIDUAL
#define RESIDUAL 0
#if DEEP || SEES || DIAL || BUDGETS || TOLD || LINESLEFT || defined TWOCLOCKS || !COLF
#error "ATTENTION is without DEEP, SEES, DIAL, BUDGETS, TOLD, LINESLEFT and TWOCLOCKS, and needs COLF"
#endif
enum {H=WIDTH,Bits=12,Patterns=4096,R=ROWF,C=COLF,D=HID,Layers=ATTENTION,E=KNOWS,M=WORK,Groups=6,Parts=16,Way=E/HEADS,Spatial=Parts*E,F=Spatial+INPUTS};
_Static_assert(E%HEADS==0,"KNOWS must be a multiple of HEADS");
typedef struct {float ask[E][E],offer[E][E],give[E][E],take[E][E],pairs[HEADS][Parts][Parts],work[E+1][M],done[M][E];} Layer;
#define FIELDS struct {float kernel[Bits+1][H],rows[10*H+1][R],cols[18*H+1][C],rowIn[3*R][E],colIn[C][E],place[Parts][E],clock[INPUTS][E];Layer layer[Layers];\
  float dense[F][D],out[D+1],win[D+1];}
enum {Weights=sizeof(FIELDS)/sizeof(float)};
typedef union {FIELDS;float all[Weights];} Net;
#undef FIELDS
typedef float Every[Parts][E];
typedef struct {float x[F],h[D],sum[D],first[18*R+10*C];
 struct {Every in,read,ask,offer,give,got,mid,again;float scale[Parts],scale2[Parts],look[HEADS][Parts][Parts],work[Parts][M];} layer[Layers];
} Cache; // cached() fills in h and sum alone
typedef struct {float t[Patterns][H];} Table;
static struct {Net net,target,m,v;} s;
static Table online,slow;
#ifndef CLOCK // see spatial.h
#define CLOCK CAP
#endif
static float basis[CLOCKS+1][INPUTS];
static float logit(const Net *net,const Cache *c){
 float z=net->win[D];
#pragma omp simd reduction(+:z)
 for(int j=0;j<D;j++)z+=net->win[j]*c->sum[j];
 return z;
}
static float act(float x){return x>0?x:LEAK*x;}
static float deriv(float x){return x>0?1:LEAK;}
// Transposes of the online weights, for the backward pass.
static struct {float rows[R][10*H],cols[C][18*H],rowIn[E][3*R],colIn[E][C],dense[D][F];struct {float ask[E][E],offer[E][E],give[E][E],take[E][E],work[M][E],done[E][M];} layer[Layers];} transposed;
#define TURN(to,from,n,m) for(int i=0;i<(n);i++)for(int j=0;j<(m);j++)(to)[j][i]=(from)[i][j]
static void tabulate(const Net *net,const Table *table);
static void build(const Net *net,Table *table){
 if(net==&s.net){
  TURN(transposed.rows,net->rows,10*H,R);TURN(transposed.cols,net->cols,18*H,C);TURN(transposed.rowIn,net->rowIn,3*R,E);TURN(transposed.colIn,net->colIn,C,E);TURN(transposed.dense,net->dense,F,D);
  for(int l=0;l<Layers;l++){const Layer *a=net->layer+l;
   TURN(transposed.layer[l].ask,a->ask,E,E);TURN(transposed.layer[l].offer,a->offer,E,E);TURN(transposed.layer[l].give,a->give,E,E);TURN(transposed.layer[l].take,a->take,E,E);
   TURN(transposed.layer[l].work,a->work,E,M);TURN(transposed.layer[l].done,a->done,M,E);}
 }
 memcpy(table->t[0],net->kernel[Bits],sizeof table->t[0]);
 for(int p=1;p<Patterns;p++){
  const float *a=table->t[p&(p-1)],*k=net->kernel[__builtin_ctz(p)];
#pragma omp simd
  for(int j=0;j<H;j++)table->t[p][j]=a[j]+k[j];
 }
 for(int p=0;p<Patterns;p++)for(int j=0;j<H;j++)table->t[p][j]=act(table->t[p][j]);
 if(net==&s.target)tabulate(net,table);
}
static inline int row(const Board *b,int y){return y==20?4095:2049|b->rows[y]<<1;}
static inline int window(const Board *b,int y,int x){
 return (row(b,y)>>x&7)|(row(b,y+1)>>x&7)<<3|(row(b,y+2)>>x&7)<<6|(row(b,y+3)>>x&7)<<9;
}
// z += x w for an n by m matrix, eight rows at a time so that z stays in registers.
static inline __attribute__((always_inline)) void mul(int n,int m,int stride,const float *restrict x,const float *restrict w,float *restrict z){
 int i=0;
 for(;i+8<=n;i+=8){
  const float *u=w+i*m,a=x[i*stride],b=x[(i+1)*stride],c=x[(i+2)*stride],d=x[(i+3)*stride],
   e=x[(i+4)*stride],f=x[(i+5)*stride],g=x[(i+6)*stride],h=x[(i+7)*stride];
#pragma omp simd
  for(int j=0;j<m;j++)z[j]+=a*u[j]+b*u[m+j]+c*u[2*m+j]+d*u[3*m+j]+e*u[4*m+j]+f*u[5*m+j]+g*u[6*m+j]+h*u[7*m+j];
 }
 for(int left=n%8;left>0;left--,i++)
#pragma omp simd
  for(int j=0;j<m;j++)z[j]+=x[i*stride]*w[i*m+j];
}
static inline void activate(int n,const float *a,float *z){ // z may be a
#pragma omp simd
 for(int i=0;i<n;i++)z[i]=a[i]>0?a[i]:LEAK*a[i];
}
// Every part times a matrix, z += x w, and that matrix's gradient, g += x' d.
#define THROUGH(n,m,x,w,z) for(int p_=0;p_<Parts;p_++)mul(n,m,1,(x)[p_],(const float*)(w),(z)[p_])
#define GRADIENT(n,m,x,d,g) for(int i_=0;i_<(n);i_++)mul(Parts,m,sizeof((x)[0])/sizeof(float),(const float*)(x)+i_,(const float*)(d),(g)[i_])
#define TINY 1e-5f
static inline void level(const Every in,Every z,float *scale){
 for(int p=0;p<Parts;p++){
  float a=0;
#pragma omp simd reduction(+:a)
  for(int i=0;i<E;i++)a+=in[p][i]*in[p][i];
  scale[p]=1/sqrtf(a/E+TINY);for(int i=0;i<E;i++)z[p][i]=in[p][i]*scale[p];
 }
}
// d, the gradient for level's output, becomes that for its input, and is added to `to`.
static inline void unlevel(const Every z,const float *scale,const Every d,Every to){
 for(int p=0;p<Parts;p++){
  float a=0;
#pragma omp simd reduction(+:a)
  for(int i=0;i<E;i++)a+=z[p][i]*d[p][i];
  for(int i=0;i<E;i++)to[p][i]+=scale[p]*(d[p][i]-z[p][i]*a/E);
 }
}
static void lookUp(const Board *b,const Table *table,float cells[18][10*H],float columns[10][18*H]){
 for(int y=0;y<18;y++)for(int x=0;x<10;x++){
  const float *a=table->t[window(b,y,x)];memcpy(cells[y]+x*H,a,H*sizeof(float));memcpy(columns[x]+y*H,a,H*sizeof(float));
 }
}
static float finish(const Net *net,const float *h,Cache *c){
 activate(D,h,c->h);memcpy(c->sum,c->h,sizeof c->sum);float v=net->out[D];
#pragma omp simd reduction(+:v)
 for(int j=0;j<D;j++)v+=c->sum[j]*net->out[j];
 return v;
}
typedef struct {Board b;float h[D];} Base;
static void prepare(const Board *b,const Net *net,const Table *table,Base *z,Cache *c){
 float cells[18][10*H],columns[10][18*H],clock[E]={0};lookUp(b,table,cells,columns);Every e;memcpy(e,net->place,sizeof e);
 for(int y=0;y<18;y++){float *r=c->first+y*R;memcpy(r,net->rows[10*H],sizeof net->rows[0]);mul(10*H,R,1,cells[y],(const float*)net->rows,r);activate(R,r,r);}
 for(int x=0;x<10;x++){float *r=c->first+18*R+x*C;memcpy(r,net->cols[18*H],sizeof net->cols[0]);mul(18*H,C,1,columns[x],(const float*)net->cols,r);activate(C,r,r);}
 for(int g=0;g<Groups;g++)mul(3*R,E,1,c->first+g*3*R,(const float*)net->rowIn,e[g]);
 for(int x=0;x<10;x++)mul(C,E,1,c->first+18*R+x*C,(const float*)net->colIn,e[Groups+x]);
 const float *told=basis[b->horizon];mul(INPUTS,E,1,told,(const float*)net->clock,clock);
 for(int l=0;l<Layers;l++){
  const Layer *a=net->layer+l;typeof(c->layer[0]) *k=c->layer+l;
  level(e,k->read,k->scale);
  memset(k->ask,0,sizeof k->ask);memset(k->offer,0,sizeof k->offer);memset(k->give,0,sizeof k->give);memset(k->got,0,sizeof k->got);
  THROUGH(E,E,k->read,a->ask,k->ask);THROUGH(E,E,k->read,a->offer,k->offer);THROUGH(E,E,k->read,a->give,k->give);
  const float down=1/sqrtf(Way);
  for(int w=0;w<HEADS;w++)for(int p=0;p<Parts;p++){
   float u[Parts],most=-INFINITY,all=0;
   for(int q=0;q<Parts;q++){
    float t=0;
#pragma omp simd reduction(+:t)
    for(int i=w*Way;i<(w+1)*Way;i++)t+=k->ask[p][i]*k->offer[q][i];
    u[q]=t*down+a->pairs[w][p][q];if(u[q]>most)most=u[q];
   }
   for(int q=0;q<Parts;q++)all+=u[q]=expf(u[q]-most);
   for(int q=0;q<Parts;q++){
    float t=k->look[w][p][q]=u[q]/all;
#pragma omp simd
    for(int i=w*Way;i<(w+1)*Way;i++)k->got[p][i]+=t*k->give[q][i];
   }
  }
  THROUGH(E,E,k->got,a->take,e);
  if(!l)for(int p=0;p<Parts;p++)for(int i=0;i<E;i++)e[p][i]+=clock[i];
  level(e,k->again,k->scale2);
  for(int p=0;p<Parts;p++){memcpy(k->work[p],a->work[E],sizeof a->work[E]);mul(E,M,1,k->again[p],(const float*)a->work,k->work[p]);activate(M,k->work[p],k->work[p]);}
  THROUGH(M,E,k->work,a->done,e);
 }
 memcpy(c->x,e,sizeof e);memcpy(c->x+Spatial,told,INPUTS*sizeof(float));
 z->b=*b;memset(z->h,0,sizeof z->h);mul(F,D,1,c->x,(const float*)net->dense,z->h);
}
static float forward(const Board *b,const Net *net,const Table *table,Cache *c){
 if(b->finished)return 0;
 Base z;prepare(b,net,table,&z,c);return finish(net,z.h,c);
}
static float nearby(const Base *z,const Board *b,const Net *net,const Table *table){(void)z;Cache c;return forward(b,net,table,&c);} // nothing is saved by the difference
#ifndef CACHES // see spatial.h
#define CACHES 1
#endif
static int cacheAt;
#ifndef FAST
#define FAST 0
#endif
#if !FAST
static const Table *tables[CACHES];
static void tabulate(const Net *net,const Table *table){(void)net;tables[cacheAt]=table;}
static float cached(const Board *b,const Net *net,Cache *c){return forward(b,net,tables[cacheAt],c);}
#else
#include "attentionfast.h"
#endif
// Gradients below the outputs, as in spatial.h.
static int topOnly;
static void backSum(Cache *c,float *dh,Net *g,Table *dt,const Board *b){
 float dx[F]={0},clock[E]={0};Every de;
 for(int j=0;j<D;j++)dh[j]*=deriv(c->h[j]);
 for(int i=0;i<F;i++)mul(1,D,1,c->x+i,dh,g->dense[i]);
 if(topOnly)return;
 mul(D,F,1,dh,(const float*)transposed.dense,dx);memcpy(de,dx,sizeof de);
 for(int l=Layers-1;l>=0;l--){
  Layer *a=g->layer+l;typeof(c->layer[0]) *k=c->layer+l;typeof(transposed.layer[0]) *t=transposed.layer+l;
  float dw[Parts][M]={0};GRADIENT(M,E,k->work,de,a->done);THROUGH(E,M,de,t->done,dw);
  for(int p=0;p<Parts;p++){
#pragma omp simd
   for(int i=0;i<M;i++){dw[p][i]*=k->work[p][i]>0?1:LEAK;a->work[E][i]+=dw[p][i];}
  }
  GRADIENT(E,M,k->again,dw,a->work);Every d={0};THROUGH(M,E,dw,t->work,d);unlevel(k->again,k->scale2,d,de);
  if(!l)for(int p=0;p<Parts;p++)for(int i=0;i<E;i++)clock[i]+=de[p][i];
  Every dg={0},da={0},ds={0},dv={0};GRADIENT(E,E,k->got,de,a->take);THROUGH(E,E,de,t->take,dg);
  const float down=1/sqrtf(Way);
  for(int w=0;w<HEADS;w++)for(int p=0;p<Parts;p++){
   float u[Parts],mean=0;const float *o=k->look[w][p];
   for(int q=0;q<Parts;q++){
    float r=0;
#pragma omp simd reduction(+:r)
    for(int i=w*Way;i<(w+1)*Way;i++)r+=dg[p][i]*k->give[q][i];
    u[q]=r;mean+=o[q]*r;
   }
   for(int q=0;q<Parts;q++){
    float r=o[q]*(u[q]-mean);a->pairs[w][p][q]+=r;r*=down;
#pragma omp simd
    for(int i=w*Way;i<(w+1)*Way;i++){dv[q][i]+=o[q]*dg[p][i];da[p][i]+=r*k->offer[q][i];ds[q][i]+=r*k->ask[p][i];}
   }
  }
  GRADIENT(E,E,k->read,da,a->ask);GRADIENT(E,E,k->read,ds,a->offer);GRADIENT(E,E,k->read,dv,a->give);
  memset(d,0,sizeof d);THROUGH(E,E,da,t->ask,d);THROUGH(E,E,ds,t->offer,d);THROUGH(E,E,dv,t->give,d);unlevel(k->read,k->scale,d,de);
 }
 for(int i=0;i<INPUTS;i++)mul(1,E,1,basis[b->horizon]+i,clock,g->clock[i]);
 for(int p=0;p<Parts;p++)for(int i=0;i<E;i++)g->place[p][i]+=de[p][i];
 float df[18*R+10*C]={0};
 for(int i=0;i<3*R;i++)mul(Groups,E,3*R,c->first+i,de[0],g->rowIn[i]);
 for(int i=0;i<C;i++)mul(10,E,C,c->first+18*R+i,de[Groups],g->colIn[i]);
 for(int p=0;p<Groups;p++)mul(E,3*R,1,de[p],(const float*)transposed.rowIn,df+p*3*R);
 for(int x=0;x<10;x++)mul(E,C,1,de[Groups+x],(const float*)transposed.colIn,df+18*R+x*C);
 // From here on it is spatial.h's.
 for(int i=0;i<18*R+10*C;i++)df[i]*=c->first[i]>0?1:LEAK;
 for(int i=0;i<18*R;i++)g->rows[10*H][i%R]+=df[i];
 for(int i=0;i<10*C;i++)g->cols[18*H][i%C]+=df[18*R+i];
 float cells[18][10*H],columns[10][18*H];lookUp(b,&online,cells,columns);
 for(int i=0;i<10*H;i++)mul(18,R,10*H,(const float*)cells+i,df,g->rows[i]);
 for(int i=0;i<18*H;i++)mul(10,C,18*H,(const float*)columns+i,df+18*R,g->cols[i]);
 memset(cells,0,sizeof cells);memset(columns,0,sizeof columns);
 for(int y=0;y<18;y++)mul(R,10*H,1,df+y*R,(const float*)transposed.rows,cells[y]);
 for(int x=0;x<10;x++)mul(C,18*H,1,df+18*R+x*C,(const float*)transposed.cols,columns[x]);
 for(int y=0;y<18;y++)for(int x=0;x<10;x++){
  float *w=dt->t[window(b,y,x)];
#pragma omp simd
  for(int k=0;k<H;k++)w[k]+=cells[y][x*H+k]+columns[x][y*H+k];
 }
}
#ifndef SPREAD
#define SPREAD 0
#endif
#if SPREAD
#error "ATTENTION is without SPREAD"
#endif
// Gradients for errors e in the value and d in the second output.
static void backBoth(Cache *c,float e,float d,Net *g,Table *dt,const Board *b){
 float dh[D];g->out[D]+=e;g->win[D]+=d;
 for(int j=0;j<D;j++){g->out[j]+=e*c->sum[j];g->win[j]+=d*c->sum[j];dh[j]=e*s.net.out[j]+d*s.net.win[j];}
 backSum(c,dh,g,dt,b);
}
static void back(Cache *c,float e,float label,Net *g,Table *dt,const Board *b){
 backBoth(c,e,SURVIVAL*(1.f/(1.f+expf(-logit(&s.net,c)))-label),g,dt,b);
}
// Gradient by pattern to gradient by filter weight: fold one input bit at a time.
static void kernelGradient(Net *g,const Table *dt){
 static float d[Patterns][H];
 for(int p=0;p<Patterns;p++)
#pragma omp simd
  for(int j=0;j<H;j++)d[p][j]=dt->t[p][j]*(online.t[p][j]>0?1:LEAK);
 for(int p=Patterns-1;p>0;p--){
  int i=31-__builtin_clz(p);
#pragma omp simd
  for(int j=0;j<H;j++){g->kernel[i][j]+=d[p][j];d[p^1<<i][j]+=d[p][j];}
 }
 for(int j=0;j<H;j++)g->kernel[Bits][j]+=d[0][j];
}
// As in spatial.h. What a layer adds starts small, so that the parts begin as what they are. The pairs' constants begin at 0: everyone looks everywhere.
static void initNet(Net *net,Pieces *rng){
#define INIT(field,n,m,scale) for(int i=0;i<(n);i++)for(int j=0;j<(m);j++)net->field[i][j]=(scale)*sqrtf(6.f/(n))*(uniform(rng)-.5f)
 INIT(kernel,Bits,H,1);INIT(rows,10*H,R,1);INIT(cols,18*H,C,1);INIT(rowIn,3*R,E,1);INIT(colIn,C,E,1);INIT(clock,INPUTS-1,E,1);
 for(int p=0;p<Parts;p++)for(int i=0;i<E;i++)net->place[p][i]=uniform(rng)-.5f;
 for(int l=0;l<Layers;l++){
  INIT(layer[l].ask,E,E,1.4f);INIT(layer[l].offer,E,E,1.4f);INIT(layer[l].give,E,E,1);INIT(layer[l].take,E,E,.5f);INIT(layer[l].work,E,M,1);INIT(layer[l].done,M,E,.5f);
 }
 INIT(dense,F-1,D,1);for(int j=0;j<D;j++)net->out[j]=HEADINIT*(uniform(rng)-.5f);
#undef INIT
}
