// Row-and-column shape (SPATIAL=1), after the generator network in turbostack-gen.
// WIDTH valid 4x3 filters keep their position. Each of the 18 window rows projects to ROWF
// features and each of the 10 columns to COLF, sharing weights within an axis. Then HID hidden
// units, a HID residual layer, and the two heads. The last row of a matrix holds its biases.
// COLF=0 leaves the columns out.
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
#ifndef RESIDUAL // RESIDUAL=0 leaves out the residual layer: its weights are saved as zeros, which plays the same with the layer built in
#define RESIDUAL 1
#endif
#ifndef HEADINIT
#define HEADINIT .1f
#endif
#ifndef SEES // SEES=1 or 2 adds a second reading of the board: see sees.h
#define SEES 0
#endif
#if SEES
#include "sees.h"
#endif
enum { H=WIDTH, Bits=12, Patterns=4096, R=ROWF, C=COLF, D=HID, Spatial=18*R+10*C, F=Spatial+INPUTS+Extra, Columns=C?10:0 };
typedef struct {
 float kernel[Bits+1][H],conv[DEEP][9*H+1][H],rows[10*H+1][R],cols[18*H+1][C],dense[F][D],residual[D+1][D],out[D+1],win[D+1];
#if SEES
 float seen[Seen+1][UNITS],shown[UNITS][D];
#endif
} Net;
typedef float Cells[10*H]; // a row of filter outputs
typedef struct {float x[F],h[D],branch[D],sum[D];
#if DEEP
 Cells layers[DEEP+1][18];
#endif
#if SEES
 float seen[UNITS];
#endif
} Cache;
typedef struct {float t[Patterns][H];} Table;
static struct {Net net,target,m,v;} s;
static Table online,slow;
// The clock inputs' scale. A network trained at one CAP can continue at a larger one with CLOCK=<old CAP>:
// its values up to the old CAP are unchanged, and longer clocks start as extrapolations.
#ifndef CLOCK
#define CLOCK CAP
#endif
static float basis[CLOCKS+1+DIAL+CLOCKED][INPUTS];
#ifdef TWOCLOCKS // one program with networks of two clocks: those named with x: before the path (src/eval.c) have CLOCK=TWOCLOCKS. DELTA=2 only
static float otherBasis[CLOCKS+1][INPUTS];static int otherClock[64];
#define CLOCKROW(b) (otherClock[cacheAt]?otherBasis:basis)[(b)->horizon]
#else
#define CLOCKROW(b) basis[(b)->horizon]
#endif
static float logit(const Net *net,const Cache *c){
 float z=net->win[D];
#if SWIFT>1
#pragma omp simd reduction(+:z)
#endif
 for(int j=0;j<D;j++)z+=net->win[j]*c->sum[j];
 return z;
}
static float act(float x){return x>0?x:LEAK*x;}
static float deriv(float x){return x>0?1:LEAK;}
// Transposes of the online weights, for the backward pass.
static struct {float rows[R][10*H],cols[C][18*H],dense[D][F],residual[D][D];} transposed;
#if DELTA==2
static void tabulate(const Net *net,const Table *table);
#endif
#if DEEP
static void mirror(const Net *net);
#endif
static void build(const Net *net,Table *table){
 if(net==&s.net){
#if DEEP
  mirror(net);
#endif
  for(int i=0;i<10*H;i++)for(int j=0;j<R;j++)transposed.rows[j][i]=net->rows[i][j];
  for(int i=0;i<18*H;i++)for(int j=0;j<C;j++)transposed.cols[j][i]=net->cols[i][j];
  for(int i=0;i<F;i++)for(int j=0;j<D;j++)transposed.dense[j][i]=net->dense[i][j];
  for(int i=0;i<D;i++)for(int j=0;j<D;j++)transposed.residual[j][i]=net->residual[i][j];
 }
 memcpy(table->t[0],net->kernel[Bits],sizeof table->t[0]);
 for(int p=1;p<Patterns;p++){
  const float *a=table->t[p&(p-1)],*k=net->kernel[__builtin_ctz(p)];
#pragma omp simd
  for(int j=0;j<H;j++)table->t[p][j]=a[j]+k[j];
 }
 for(int p=0;p<Patterns;p++)for(int j=0;j<H;j++)table->t[p][j]=act(table->t[p][j]);
#if DELTA==2
 if(net==&s.target)tabulate(net,table);
#endif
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
static inline void activate(int n,const float *restrict a,float *restrict z){
#pragma omp simd
 for(int i=0;i<n;i++)z[i]=a[i]>0?a[i]:LEAK*a[i];
}
#if SEES
static void addSeen(const Board *b,const Net *net,Cache *c,float *h){
 float v[Seen],z[UNITS];sees(b,v);memcpy(z,net->seen[Seen],sizeof z);mul(Seen,UNITS,1,v,(const float*)(net->seen+0),z);
 activate(UNITS,z,c->seen);mul(UNITS,D,1,c->seen,(const float*)(net->shown+0),h);
}
#else
#define addSeen(b,net,c,h) ((void)0)
#endif
// Sums before activation, kept so that a nearby board can be valued by its differences.
typedef struct {Board b;float rows[18*R],cols[10*C],h[D];} Base;
#ifndef DROPOUT // DROPOUT=p in the build: while it learns, each of the D sums before the outputs is left out with chance p, and the others count 1/(1-p) as much. Which ones is drawn anew for every board and update. Play and targets use the whole network
#define DROPOUT 0
#endif
static long dropAt; // one more with every batch
static inline const float *dropped(const Board *b){ // the same for the same board and update, whichever core asks
 static __thread float m[D];uint64_t z=dropAt*0x9E3779B97F4A7C15ull;for(int y=0;y<20;y++)z=(z^b->rows[y])*0xBF58476D1CE4E5B9ull,z^=z>>29;
 for(int j=0;j<D;j++){z+=0x9E3779B97F4A7C15ull;uint64_t u=z;u=(u^u>>30)*0xBF58476D1CE4E5B9ull;u=(u^u>>27)*0x94D049BB133111EBull;u^=u>>31;m[j]=(u>>11)*0x1p-53<(double)(DROPOUT)?0:1/(1-(double)(DROPOUT));}return m;
}
static float finish(const Net *net,const float *h,Cache *c){
 activate(D,h,c->h);
#if RESIDUAL
 memcpy(c->branch,net->residual[D],sizeof c->branch);
 mul(D,D,1,c->h,(const float*)(net->residual+0),c->branch);
 activate(D,c->branch,c->branch);
#else
 memset(c->branch,0,sizeof c->branch);
#endif
 float v=net->out[D];
#pragma omp simd reduction(+:v)
 for(int j=0;j<D;j++){c->sum[j]=c->h[j]+c->branch[j];v+=c->sum[j]*net->out[j];}
 return v;
}
#if DEEP
static void gather(Cells *layer,float cells[18][10*H],float columns[10][18*H]){
 memcpy(cells,layer,18*sizeof(Cells));
 for(int x=0;x<10;x++)for(int y=0;y<18;y++)memcpy(columns[x]+y*H,layer[y]+x*H,H*sizeof(float));
}
#endif
static void look(const Board *b,const Table *table,float cells[18][10*H],float columns[10][18*H]){
 for(int y=0;y<18;y++)for(int x=0;x<10;x++){
  const float *a=table->t[window(b,y,x)];
  memcpy(cells[y]+x*H,a,H*sizeof(float));if(C)memcpy(columns[x]+y*H,a,H*sizeof(float));
 }
}
#if DEEP
static void deepen(const Net *net,Cells layers[DEEP+1][18]);
static void shallower(Cells layers[DEEP+1][18],Cells d[18],Net *g);
#endif
static void prepare(const Board *b,const Net *net,const Table *table,Base *z,Cache *c){
 float cells[18][10*H],columns[10][18*H];look(b,table,cells,columns);
#if DEEP
 memcpy(c->layers[0],cells,sizeof cells);deepen(net,c->layers);gather(c->layers[DEEP],cells,columns);
#endif
 z->b=*b;
 for(int y=0;y<18;y++){
  memcpy(z->rows+y*R,net->rows[10*H],sizeof net->rows[0]);
  mul(10*H,R,1,cells[y],(const float*)(net->rows+0),z->rows+y*R);
 }
 for(int x=0;x<Columns;x++){
  memcpy(z->cols+x*C,net->cols[18*H],sizeof net->cols[0]);
  mul(18*H,C,1,columns[x],(const float*)(net->cols+0),z->cols+x*C);
 }
 activate(18*R,z->rows,c->x);activate(10*C,z->cols,c->x+18*R);
 SETTINGS(b,c->x+Spatial);
 memset(z->h,0,sizeof z->h);
 mul(F,D,1,c->x,(const float*)(net->dense+0),z->h);
 addSeen(b,net,c,z->h);
}
static float forward(const Board *b,const Net *net,const Table *table,Cache *c){
 if(b->finished)return 0;
 Base z;prepare(b,net,table,&z,c);
 float v=finish(net,z.h,c);
 if(DROPOUT>0&&net==&s.net){const float *m=dropped(b);v=net->out[D];for(int j=0;j<D;j++){c->sum[j]*=m[j];v+=c->sum[j]*net->out[j];}}
 return v;
}
#if !DEEP
// Value b, which has the base's horizon, by the windows in which it differs from the base.
static float nearby(const Base *z,const Board *b,const Net *net,const Table *table){
 if(b->finished)return 0;
 float cols[10*C],h[D];int used=0;
 memcpy(cols,z->cols,sizeof cols);memcpy(h,z->h,sizeof h);
 for(int y=0;y<18;y++){
  int differ=0;
  for(int i=y;i<y+4&&i<20;i++)differ|=b->rows[i]^z->b.rows[i];
  if(!differ)continue;
  float r[R],u[R],v[R];memcpy(r,z->rows+y*R,sizeof r);
  for(int x=0;x<10;x++){
   int p=window(&z->b,y,x),q=window(b,y,x);if(p==q)continue;
   float d[H];const float *s0=table->t[p],*s1=table->t[q];
   for(int k=0;k<H;k++)d[k]=s1[k]-s0[k];
   mul(H,R,1,d,(const float*)(net->rows+x*H),r);if(C)mul(H,C,1,d,(const float*)(net->cols+y*H),cols+x*C);
   used|=1<<x;
  }
  activate(R,r,v);activate(R,z->rows+y*R,u);
  for(int i=0;i<R;i++)v[i]-=u[i];
  mul(R,D,1,v,(const float*)(net->dense+y*R),h);
 }
 for(int x=0;x<Columns;x++)if(used>>x&1){
  float u[C],v[C];activate(C,cols+x*C,v);activate(C,z->cols+x*C,u);
  for(int i=0;i<C;i++)v[i]-=u[i];
  mul(C,D,1,v,(const float*)(net->dense+18*R+x*C),h);
 }
 Cache c;return finish(net,h,&c);
}
#endif
#if DEEP
#include "deep.h"
#elif DELTA==2
// The target network's values, from tables and caches rebuilt whenever it changes. A window's share of
// a row or column sum is a lookup. A row's share of the hidden sums depends on 4 board rows, and a
// column's on 3 board columns, so both are cached: candidate boards differ by one piece. An entry
// depends only on its key, so values do not depend on the order of evaluation.
#ifndef WAYS // cached entries per row or column. Values do not depend on it.
#define WAYS (SWIFT?2048:256)
#endif
enum {Ways=WAYS};
#ifndef CACHES // networks cached at once, for averages in eval.c. cacheAt picks one.
#define CACHES 1
#endif
static int cacheAt;
static struct {
 float row[10][Patterns][R],col[18][Patterns][C];
} caches[CACHES] __attribute__((aligned(64)));
static struct {
 float rowPart[18][Ways][D],colPart[10][Ways][D];
 uint64_t rowKey[18][Ways],colKey[10][Ways];
} shares[CACHES][THREADS] __attribute__((aligned(64)));
#define cache caches[cacheAt]
#define share shares[cacheAt][me]
#if SWIFT && FAST && !CLOCKED && !BUDGETS && !TOLD && HID%16==0
#define SWIFTVALUE SWIFT
#define KEEPCLOCK (!DIAL&&THREADS==1) // a dial's inputs change with the price
static int tabled; // how many times a cache was filled
#if KEEPCLOCK
static char clockKnown[CACHES][CLOCKS+1]; // see cached
#endif
static struct {float dense[F][D],residual[D][D];} level[CACHES] __attribute__((aligned(64))); // copies of the weights whose rows start on cache lines
#define DENSE level[cacheAt].dense
#else
#define SWIFTVALUE 0
#define DENSE net->dense
#endif
#if SWIFTVALUE>1
#if !COLF || THREADS>1
#error "SWIFT=2 is for one thread and networks with columns"
#endif
#define SN value_
#define SR R
#define SC C
#define SD D
#include "small.h"
static value_Small small[CACHES] __attribute__((aligned(64)));
#endif
static void tabulate(const Net *net,const Table *table){
#if SWIFTVALUE
 tabled++;memcpy(level[cacheAt].dense,net->dense,sizeof net->dense);
#if KEEPCLOCK
 memset(clockKnown[cacheAt],0,sizeof clockKnown[0]);
#endif
#if RESIDUAL
 memcpy(level[cacheAt].residual,net->residual,sizeof level->residual);
#endif
#endif
 for(int i=0;i<THREADS;i++){memset(shares[cacheAt][i].rowKey,0,sizeof share.rowKey);memset(shares[cacheAt][i].colKey,0,sizeof share.colKey);}
 for(int x=0;x<10;x++)for(int p=0;p<Patterns;p++){
  float z[R]={0};mul(H,R,1,table->t[p],(const float*)(net->rows+x*H),z);memcpy(cache.row[x][p],z,sizeof z);
 }
 if(C)for(int y=0;y<18;y++)for(int p=0;p<Patterns;p++){
  float z[C];memset(z,0,sizeof z);mul(H,C,1,table->t[p],(const float*)(net->cols+y*H),z);memcpy(cache.col[y][p],z,sizeof z);
 }
#if SWIFTVALUE>1
 value_setup(small+cacheAt,cache.row[0][0],cache.col[0][0],net->rows[10*H],net->cols[18*H],net->dense[0],LEAK);
#endif
}
#ifndef FAST // FAST=1 computes the shares with AVX-512: the same function, rounded differently
#define FAST 0
#endif
#if FAST
#include <immintrin.h>
_Static_assert(R%2==0&&C%2==0,"FAST needs even ROWF and COLF");
// The sum of n table rows of m floats, then activated.
static inline __attribute__((always_inline)) void total(int m,const float *bias,int n,const float *const *t,float *out){
 for(int j=0;j<m;j+=16){
  __mmask16 k=m-j<16?(1<<(m-j))-1:0xffff;__m512 a=_mm512_maskz_loadu_ps(k,bias+j),b=_mm512_setzero_ps();
  for(int i=0;i+1<n;i+=2){a=_mm512_add_ps(a,_mm512_maskz_loadu_ps(k,t[i]+j));b=_mm512_add_ps(b,_mm512_maskz_loadu_ps(k,t[i+1]+j));}
  a=_mm512_add_ps(a,b);
  a=_mm512_mask_mul_ps(a,_mm512_cmp_ps_mask(a,_mm512_setzero_ps(),_CMP_LE_OQ),a,_mm512_set1_ps(LEAK));
  _mm512_mask_storeu_ps(out+j,k,a);
 }
}
// h = x w for an n by D matrix, with two sums per output so that they overlap in the pipeline.
static inline __attribute__((always_inline)) void product(int n,const float *x,const float *w,float *h){
 enum {V=(D+15)/16};const __mmask16 last=D%16?(1<<D%16)-1:0xffff; // the last sixteen may be part full
#define Lane(j) ((j)==V-1?last:0xffff)
 __m512 a[V],b[V];for(int j=0;j<V;j++)a[j]=b[j]=_mm512_setzero_ps();
 for(int i=0;i<n;i+=2){
  __m512 u=_mm512_set1_ps(x[i]),v=_mm512_set1_ps(x[i+1]);
#pragma GCC unroll 8
  for(int j=0;j<V;j++){a[j]=_mm512_fmadd_ps(u,_mm512_maskz_loadu_ps(Lane(j),w+i*D+j*16),a[j]);b[j]=_mm512_fmadd_ps(v,_mm512_maskz_loadu_ps(Lane(j),w+i*D+D+j*16),b[j]);}
 }
 for(int j=0;j<V;j++)_mm512_mask_storeu_ps(h+j*16,Lane(j),_mm512_add_ps(a[j],b[j]));
#undef Lane
}
#endif
static inline int way(uint64_t key){return (int)(key*0x9E3779B97F4A7C15ull>>40)%Ways;}
static const float *rowShare(const Board *b,const Net *net,int y){
 uint64_t key=1ull<<63|(uint64_t)row(b,y)<<36|(uint64_t)row(b,y+1)<<24|row(b,y+2)<<12|row(b,y+3);
 int w=way(key);float *part=share.rowPart[y][w];if(share.rowKey[y][w]==key)return part;
#if FAST
 const float *t[10];float z[R];for(int x=0;x<10;x++)t[x]=cache.row[x][window(b,y,x)];
 total(R,net->rows[10*H],10,t,z);product(R,z,(const float*)(DENSE+y*R),part);share.rowKey[y][w]=key;return part;
#else
 float z[R],h[D]={0};memcpy(z,net->rows[10*H],sizeof z);
 for(int x=0;x<10;x++){const float *t=cache.row[x][window(b,y,x)];
#pragma omp simd
  for(int j=0;j<R;j++)z[j]+=t[j];}
 activate(R,z,z);mul(R,D,1,z,(const float*)(net->dense+y*R),h);
 memcpy(part,h,sizeof h);share.rowKey[y][w]=key;return part;
#endif
}
// Window x covers board columns 8-x to 10-x, a wall where that is off the board.
static const float *colShare(const Board *b,const Net *net,int x){
 uint64_t key=1ull<<63|(uint64_t)(x<9?b->cols[8-x]:0xfffff)<<40|(uint64_t)b->cols[9-x]<<20|(x?b->cols[10-x]:0xfffff);
 int w=way(key);float *part=share.colPart[x][w];if(share.colKey[x][w]==key)return part;
#if FAST
 const float *t[18];float z[C];for(int y=0;y<18;y++)t[y]=cache.col[y][window(b,y,x)];
 total(C,net->cols[18*H],18,t,z);product(C,z,(const float*)(DENSE+18*R+x*C),part);share.colKey[x][w]=key;return part;
#else
 float z[C],h[D]={0};memcpy(z,net->cols[18*H],sizeof z);
 for(int y=0;y<18;y++){const float *t=cache.col[y][window(b,y,x)];
#pragma omp simd
  for(int j=0;j<C;j++)z[j]+=t[j];}
 activate(C,z,z);mul(C,D,1,z,(const float*)(net->dense+18*R+x*C),h);
 memcpy(part,h,sizeof h);share.colKey[x][w]=key;return part;
#endif
}
#if SWIFTVALUE
// finish, with the sums in registers.
static inline float finishSwift(const Net *net,const __m512 *a,Cache *c){
 enum {V=D/16};const __m512 none=_mm512_setzero_ps(),leak=_mm512_set1_ps(LEAK);
#define ACTIVE(v) ({__m512 v_=(v);_mm512_mask_mul_ps(v_,_mm512_cmp_ps_mask(v_,none,_CMP_NGT_UQ),v_,leak);})
 for(int j=0;j<V;j++)_mm512_storeu_ps(c->h+16*j,ACTIVE(a[j]));
#if RESIDUAL
 __m512 z[V];for(int j=0;j<V;j++)z[j]=_mm512_loadu_ps(net->residual[D]+16*j);
 for(int i=0;i<D;i+=8){
  const float *w=level[cacheAt].residual[i];__m512 x[8];
#pragma GCC unroll 8
  for(int k=0;k<8;k++)x[k]=_mm512_set1_ps(c->h[i+k]);
#pragma GCC unroll 8
  for(int j=0;j<V;j++){
   __m512 e=_mm512_fmadd_ps(x[0],_mm512_load_ps(w+16*j),_mm512_mul_ps(x[1],_mm512_load_ps(w+D+16*j))); // as the compiler fuses mul's
#pragma GCC unroll 8
   for(int k=2;k<8;k++)e=_mm512_fmadd_ps(x[k],_mm512_load_ps(w+k*D+16*j),e);
   z[j]=_mm512_add_ps(z[j],e);
  }
 }
 for(int j=0;j<V;j++)_mm512_storeu_ps(c->branch+16*j,ACTIVE(z[j]));
#else
 memset(c->branch,0,sizeof c->branch);
#endif
#undef ACTIVE
 float v=net->out[D];
#pragma omp simd reduction(+:v)
 for(int j=0;j<D;j++){c->sum[j]=c->h[j]+c->branch[j];v+=c->sum[j]*net->out[j];}
 return v;
}
// The same sums in the same order, but every share is asked for before the first is needed, and the totals stay in registers.
#if KEEPCLOCK
static float clockShare[CACHES][CLOCKS+1][D];
#endif
static float cached(const Board *b,const Net *net,Cache *c){
 if(b->finished)return 0;
#if SWIFTVALUE==1
 uint64_t key[28];const float *part[28];uint32_t r[21];const int n=18+Columns;
 for(int y=0;y<21;y++)r[y]=row(b,y);
 for(int y=0;y<18;y++){key[y]=1ull<<63|(uint64_t)r[y]<<36|(uint64_t)r[y+1]<<24|r[y+2]<<12|r[y+3];int w=way(key[y]);part[y]=share.rowPart[y][w];key[y]^=share.rowKey[y][w];}
 for(int x=0;x<Columns;x++){uint64_t k=1ull<<63|(uint64_t)(x<9?b->cols[8-x]:0xfffff)<<40|(uint64_t)b->cols[9-x]<<20|(x?b->cols[10-x]:0xfffff);int w=way(k);part[18+x]=share.colPart[x][w];key[18+x]=k^share.colKey[x][w];}
 for(int i=0;i<n;i++)for(int j=0;j<D;j+=16)_mm_prefetch((const char*)(part[i]+j),_MM_HINT_T0);
 for(int i=0;i<n;i++)if(key[i]){if(i<18)rowShare(b,net,i);else colShare(b,net,i-18);}
#endif
#if KEEPCLOCK
 float *clock=clockShare[cacheAt][b->horizon];
 if(!clockKnown[cacheAt][b->horizon]){clockKnown[cacheAt][b->horizon]=1;memset(clock,0,sizeof clockShare[0][0]);mul(INPUTS,D,1,CLOCKROW(b),(const float*)(net->dense+Spatial),clock);}
#else
 static PERTHREAD struct {int fill,at;float x[INPUTS],sum[D];} last; // the last one is often the next one's
 if(last.fill!=tabled||last.at!=cacheAt||memcmp(last.x,CLOCKROW(b),sizeof last.x)){
  last.fill=tabled;last.at=cacheAt;memcpy(last.x,CLOCKROW(b),sizeof last.x);memset(last.sum,0,sizeof last.sum);
  mul(INPUTS,D,1,last.x,(const float*)(net->dense+Spatial),last.sum);
 }
 const float *clock=last.sum;
#endif
 __m512 a[D/16];
#if SWIFTVALUE>1
 value_Small *s=small+cacheAt;int16_t h[D] __attribute__((aligned(64)));value_sums(s,b->cols,b->rows,h);
 for(int j=0;j<D/16;j++)a[j]=_mm512_fmadd_ps(_mm512_loadu_ps(s->back+16*j),_mm512_cvtepi32_ps(_mm512_cvtepi16_epi32(_mm256_load_si256((const __m256i*)(h+16*j)))),_mm512_add_ps(_mm512_loadu_ps(clock+16*j),_mm512_loadu_ps(s->middle+16*j)));
#else
 for(int j=0;j<D/16;j++)a[j]=_mm512_loadu_ps(clock+16*j);
 for(int i=0;i<n;i++)
#pragma GCC unroll 8
  for(int j=0;j<D/16;j++)a[j]=_mm512_add_ps(a[j],_mm512_loadu_ps(part[i]+16*j));
#endif
 return finishSwift(net,a,c);
}
#else
static float cached(const Board *b,const Net *net,Cache *c){
 if(b->finished)return 0;
 float h[D]={0};mul(INPUTS,D,1,CLOCKROW(b),(const float*)(net->dense+Spatial),h);
#if BUDGETS
 if(b->budget)mul(Lean,D,1,leaning[b->budget],(const float*)(net->dense+Spatial+INPUTS),h);
#elif TOLD
 if(b->last)for(int j=0;j<D;j++)h[j]+=net->dense[Spatial+INPUTS+b->last-1][j];
#endif
 for(int y=0;y<18;y++){const float *t=rowShare(b,net,y);
#pragma omp simd
  for(int j=0;j<D;j++)h[j]+=t[j];}
 for(int x=0;x<Columns;x++){const float *t=colShare(b,net,x);
#pragma omp simd
  for(int j=0;j<D;j++)h[j]+=t[j];}
 addSeen(b,net,c,h);
 return finish(net,h,c);
}
#endif
#endif
// Gradients below the outputs. dh is the loss's gradient for c->sum, and is left as that for the hidden layer's input.
static int topOnly; // src/shared.c: 1 stops at the first hidden layer's weights, as what is below it is frozen
static void backSum(Cache *c,float *dh,Net *g,Table *dt,const Board *b){
 float db[D],dx[F]={0};
#if RESIDUAL
 for(int j=0;j<D;j++){
  db[j]=dh[j]*deriv(c->branch[j]);
  g->residual[D][j]+=db[j];
 }
 mul(D,D,1,db,(const float*)(transposed.residual+0),dh);
#endif
 for(int j=0;j<D;j++)dh[j]*=deriv(c->h[j]);
#if SEES
 float v[Seen],dz[UNITS];sees(b,v);
 for(int i=0;i<UNITS;i++){
  float a=0;
#pragma omp simd reduction(+:a)
  for(int j=0;j<D;j++)a+=dh[j]*s.net.shown[i][j];
  dz[i]=a*deriv(c->seen[i]);mul(1,D,1,c->seen+i,dh,g->shown[i]);
 }
 for(int i=0;i<Seen;i++)if(v[i])mul(1,UNITS,1,v+i,dz,g->seen[i]);
 for(int i=0;i<UNITS;i++)g->seen[Seen][i]+=dz[i];
#endif
#if RESIDUAL
 for(int i=0;i<D;i++)mul(1,D,1,c->h+i,db,g->residual[i]);
#endif
 for(int i=0;i<F;i++)mul(1,D,1,c->x+i,dh,g->dense[i]);
 if(topOnly)return;
 mul(D,F,1,dh,(const float*)(transposed.dense+0),dx);
 for(int i=0;i<Spatial;i++)dx[i]*=c->x[i]>0?1:LEAK;
 for(int i=0;i<18*R;i++)g->rows[10*H][i%R]+=dx[i];
 for(int x=0;x<Columns;x++)for(int i=0;i<C;i++)g->cols[18*H][i]+=dx[18*R+x*C+i];
 float cells[18][10*H],columns[10][18*H];look(b,&online,cells,columns);
#if DEEP
 gather(c->layers[DEEP],cells,columns);
#endif
 for(int i=0;i<10*H;i++)mul(18,R,10*H,(const float*)cells+i,dx,g->rows[i]);
 if(C)for(int i=0;i<18*H;i++)mul(10,C,18*H,(const float*)columns+i,dx+18*R,g->cols[i]);
 memset(cells,0,sizeof cells);memset(columns,0,sizeof columns);
 for(int y=0;y<18;y++)mul(R,10*H,1,dx+y*R,(const float*)(transposed.rows+0),cells[y]);
 for(int x=0;x<Columns;x++)mul(C,18*H,1,dx+18*R+x*C,(const float*)(transposed.cols+0),columns[x]);
#if DEEP
 for(int y=0;y<18;y++)for(int x=0;x<10;x++)for(int k=0;k<H;k++){cells[y][x*H+k]+=columns[x][y*H+k];columns[x][y*H+k]=0;}
 shallower(c->layers,cells,g);
#endif
 for(int y=0;y<18;y++)for(int x=0;x<10;x++){
  float *w=dt->t[window(b,y,x)];
#pragma omp simd
  for(int k=0;k<H;k++)w[k]+=cells[y][x*H+k]+columns[x][y*H+k];
 }
}
#ifndef SPREAD // see zen.c
#define SPREAD 0
#endif
#ifndef OUTCOMES // see outcomes.h
#define OUTCOMES 0
#endif
#if OUTCOMES
static __thread float pull[D];
#elif SPREAD
static float pull[D]; // the spread's gradient at the last hidden sums, added to the next backBoth's
#endif
// Gradients for errors e in the value and d in the second output.
static void backBoth(Cache *c,float e,float d,Net *g,Table *dt,const Board *b){
 float dh[D];
 g->out[D]+=e;g->win[D]+=d;
 for(int j=0;j<D;j++){
  g->out[j]+=e*c->sum[j];g->win[j]+=d*c->sum[j];
  dh[j]=e*s.net.out[j]+d*s.net.win[j];
#if SPREAD || OUTCOMES
  dh[j]+=pull[j];
#endif
 }
 if(DROPOUT>0){const float *m=dropped(b);for(int j=0;j<D;j++)dh[j]*=m[j];}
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
// Uniform with fan-in scaling. Biases start at zero. The points head must not: a flat
// value picks the same landing every time and every board tops out.
static void initNet(Net *net,Pieces *rng){
#define INIT(field,n,m) for(int i=0;i<(n);i++)for(int j=0;j<(m);j++)net->field[i][j]=sqrtf(6.f/(n))*(uniform(rng)-.5f)
 INIT(kernel,Bits,H);for(int l=0;l<DEEP;l++)INIT(conv[l],9*H,H);INIT(rows,10*H,R);INIT(cols,18*H,C);INIT(dense,F-1,D);INIT(residual,D,D);
#if SEES
 INIT(seen,Seen,UNITS);INIT(shown,UNITS,D);
#endif
 for(int j=0;j<D;j++)net->out[j]=HEADINIT*(uniform(rng)-.5f);
#undef INIT
}
