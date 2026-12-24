// DEEP=n puts n residual 3x3 convolutions between the 4x3 filters and the row and column layers of
// spatial.h: x += act(conv(x)), H channels throughout, zero padding. Included by spatial.h.
// One vector holds a cell's H channels.
_Static_assert(H>=4&&!(H&(H-1))&&C==H&&R%8==0,"DEEP needs a power-of-two WIDTH, COLF equal to it and ROWF a multiple of 8");
typedef float Vec __attribute__((vector_size(4*H),aligned(4)));
typedef Vec Padded[20][12]; // 18 by 10 cells inside a border of zeros
static void pad(int n,const Cells *x,Padded z){
 memset(z,0,(n+2)*sizeof z[0]);
 for(int y=0;y<n;y++)memcpy(z[y+1]+1,x[y],sizeof x[y]);
}
// Ten cells of z += n neighbouring cells of x times w, the ten together so that no step waits for the last.
static inline __attribute__((always_inline)) void sweep(int n,const Vec *restrict x,const float (*restrict w)[H],float *restrict z){
 Vec o[10];memcpy(o,z,sizeof o);
 for(int p=0;p<n;p++)for(int k=0;k<H;k++){
  Vec u;memcpy(&u,w[p*H+k],sizeof u);
#pragma GCC unroll 10
  for(int i=0;i<10;i++)o[i]+=x[i+p][k]*u;
 }
 memcpy(z,o,sizeof o);
}
static void convolve(const Padded x,const float (*w)[H],Cells *z){
 for(int y=0;y<18;y++)for(int q=0;q<3;q++)sweep(3,x[y+q],w+3*q*H,z[y]);
}
// z += a row of cells times the row layer, in four independent sums for the same reason.
static inline void rowSum(const float *restrict x,const float (*restrict w)[R],float *restrict z){
 typedef float V8 __attribute__((vector_size(32),aligned(4)));
 V8 a[4][R/8];memset(a,0,sizeof a);
 for(int i=0;i<10*H;i+=4)
#pragma GCC unroll 4
  for(int k=0;k<4;k++)
#pragma GCC unroll 8
   for(int j=0;j<R/8;j++)a[k][j]+=x[i+k]*((const V8*)w[i+k])[j];
 for(int j=0;j<R/8;j++)((V8*)z)[j]+=(a[0][j]+a[1][j])+(a[2][j]+a[3][j]);
}
static void deepen(const Net *net,Cells layers[DEEP+1][18]){
 for(int l=0;l<DEEP;l++){
  Padded x;pad(18,layers[l],x);Cells *z=layers[l+1];
  for(int y=0;y<18;y++)for(int i=0;i<10;i++)memcpy(z[y]+i*H,net->conv[l][9*H],4*H);
  convolve(x,net->conv[l],z);
  for(int y=0;y<18;y++){activate(10*H,z[y],z[y]);for(int i=0;i<10*H;i++)z[y][i]+=layers[l][y][i];}
 }
}
// Take d, the gradient at the last layer's cells, back to the first's, adding to the weights' gradients.
static float mirrored[DEEP][9*H][H]; // the online filters turned round, inputs and outputs swapped
static void mirror(const Net *net){
 for(int l=0;l<DEEP;l++)for(int p=0;p<9;p++)for(int k=0;k<H;k++)for(int j=0;j<H;j++)
  mirrored[l][(8-p)*H+j][k]=net->conv[l][p*H+k][j];
}
static void shallower(Cells layers[DEEP+1][18],Cells d[18],Net *g){
 for(int l=DEEP-1;l>=0;l--){
  Padded x,e;Cells inner[18];
  for(int y=0;y<18;y++)
#pragma omp simd
   for(int i=0;i<10*H;i++)inner[y][i]=d[y][i]*(layers[l+1][y][i]>layers[l][y][i]?1:.05f);
  pad(18,layers[l],x);pad(18,inner,e);
  for(int p=0;p<9;p++){
   Vec o[H];memcpy(o,g->conv[l][p*H],sizeof o);
   for(int y=0;y<18;y++)for(int i=0;i<10;i++){
    Vec a=x[y+p/3][i+p%3],b=e[y+1][i+1];
#pragma GCC unroll 16
    for(int k=0;k<H;k++)o[k]+=a[k]*b;
   }
   memcpy(g->conv[l][p*H],o,sizeof o);
  }
  for(int y=0;y<18;y++)for(int i=0;i<10*H;i++)g->conv[l][9*H][i%H]+=inner[y][i];
  convolve(e,mirrored[l],d);
 }
}
#if DELTA==2
// The target network's values, cached between boards by the rows they depend on. A row of cells after l
// convolutions depends on 4+2l board rows. With it are kept its shares of the next convolution's three
// rows or, after the last, of the hidden sums and of all ten column sums.
_Static_assert(DEEP<=4,"cache keys hold 128 bits");
enum {Ways=128};
#ifndef CACHES // one network at a time here
#define CACHES 1
#endif
static int cacheAt;
typedef unsigned __int128 Key;
typedef struct {Cells x,share[3];} Middle;
typedef struct {float hidden[D],cols[10*C];} Last;
static struct {
 Middle middle[DEEP][18][Ways];Last last[18][Ways];Key key[DEEP+1][18][Ways];const Table *table;
 Vec spread[Patterns][3][3]; // a first-layer cell's share of the nine cells around it, by its pattern
} cache __attribute__((aligned(64)));
static void tabulate(const Net *net,const Table *table){
 cache.table=table;memset(cache.key,0,sizeof cache.key);memset(cache.spread,0,sizeof cache.spread);
 for(int p=0;p<Patterns;p++)for(int q=0;q<9;q++){
  // Input column i+q%3 of a sweep feeds cell i, so the cell at i sends to cells i+1, i and i-1.
  Vec z={0};for(int k=0;k<H;k++){Vec u;memcpy(&u,net->conv[0][q*H+k],sizeof u);z+=table->t[p][k]*u;}
  cache.spread[p][q/3][2-q%3]=z;
 }
}
// Find row y after l convolutions. Returns whether it was there; if not, the caller fills it in.
static inline int find(const Board *b,int l,int y,int *w){
 Key key=1;for(int i=y-l;i<y+4+l;i++)key=key<<10|(i<0||i>19?0:b->rows[i]);
 *w=(int)(((uint64_t)key*0x9E3779B97F4A7C15ull^(uint64_t)(key>>64)*0xC2B2AE3D27D4EB4Full)>>40)%Ways;
 Key *k=&cache.key[l][y][*w];if(*k==key)return 1;
 *k=key;return 0;
}
static const Middle *middle(const Board *b,const Net *net,int l,int y);
static void cellRow(const Board *b,const Net *net,int l,int y,float *restrict x){
 if(!l){for(int i=0;i<10;i++)memcpy(x+i*H,cache.table->t[window(b,y,i)],4*H);return;}
 for(int i=0;i<10;i++)memcpy(x+i*H,net->conv[l-1][9*H],4*H);
 const float *skip=0;
 for(int q=0;q<3;q++){
  int r=y+q-1;if(r<0||r>17)continue;
  const Middle *m=middle(b,net,l-1,r);if(q==1)skip=m->x;
#pragma omp simd
  for(int i=0;i<10*H;i++)x[i]+=m->share[q][i];
 }
#pragma omp simd
 for(int i=0;i<10*H;i++)x[i]=skip[i]+(x[i]>0?x[i]:.05f*x[i]);
}
static const Middle *middle(const Board *b,const Net *net,int l,int y){
 int w;if(find(b,l,y,&w))return &cache.middle[l][y][w];
 Middle *m=&cache.middle[l][y][w];cellRow(b,net,l,y,m->x);
 if(!l){
  Vec o[3][12]={0}; // cells i-1, i and i+1 at i, i+1 and i+2
  for(int i=0;i<10;i++){
   const Vec (*t)[3]=cache.spread[window(b,y,i)];
#pragma GCC unroll 3
   for(int q=0;q<3;q++)
#pragma GCC unroll 3
    for(int j=0;j<3;j++)o[q][i+j]+=t[q][j];
  }
  for(int q=0;q<3;q++)memcpy(m->share[q],o[q]+1,sizeof(Cells));
  return m;
 }
 Vec x[12]={0};memcpy(x+1,m->x,sizeof m->x);memset(m->share,0,sizeof m->share);
 for(int q=0;q<3;q++)sweep(3,x,net->conv[l]+3*q*H,m->share[q]);
 return m;
}
static float cached(const Board *b,const Net *net,Cache *c){
 if(b->finished)return 0;
 float h[D]={0},cols[10*C];
 for(int i=0;i<10*C;i++)cols[i]=net->cols[18*H][i%C];
 mul(16,D,1,basis[b->horizon],(const float*)(net->dense+Spatial),h);
 for(int y=0;y<18;y++){
  int w;Last *p;
  if(find(b,DEEP,y,&w))p=&cache.last[y][w];
  else{
   p=&cache.last[y][w];memset(p,0,sizeof *p);
   float x[10*H],z[R];cellRow(b,net,DEEP,y,x);
   memcpy(z,net->rows[10*H],sizeof z);rowSum(x,net->rows,z);activate(R,z,z);
   mul(R,D,1,z,(const float*)(net->dense+y*R),p->hidden);
   sweep(1,(const Vec*)x,net->cols+y*H,p->cols);
  }
#pragma omp simd
  for(int j=0;j<D;j++)h[j]+=p->hidden[j];
#pragma omp simd
  for(int j=0;j<10*C;j++)cols[j]+=p->cols[j];
 }
 activate(10*C,cols,cols);mul(10*C,D,1,cols,(const float*)(net->dense+18*R),h);
 return finish(net,h,c);
}
#endif
