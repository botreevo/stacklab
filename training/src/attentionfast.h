// cached() for attention.h with AVX-512. A register holds one number of all 16 parts, except where it says otherwise.
#include <immintrin.h>
_Static_assert(R%8==0&&C%8==0&&E%16==0&&M%8==0&&D%16==0,"FAST needs ROWF, COLF and WORK in eights, and KNOWS and HID in sixteens");
#ifndef WAYS // boards' parts kept, for each part. Values do not depend on it.
#define WAYS 256
#endif
enum {Ways=WAYS};
static struct {float row[10][Patterns][R],col[18][Patterns][C];} caches[CACHES] __attribute__((aligned(64)));
typedef struct {float is[E],ask[E],offer[E],give[E];} Known; // a part before the first look. The last three are worked out as one
static struct {Known part[Parts][Ways];uint64_t key[Parts][Ways];} shares[CACHES][THREADS] __attribute__((aligned(64)));
static struct {
 float dense[F][D],first[E][3*E],clockIn[CLOCKS+1][E],clockSum[CLOCKS+1][D];
 struct {float ask[E][E],offer[E][E],give[E][E],take[E][E],work[E][M],done[M][E],pairs[HEADS][Parts][Parts];} layer[Layers]; // pairs: the answerer first
} level512[CACHES] __attribute__((aligned(64)));
static void tabulate(const Net *net,const Table *table){
 typeof(level512[0]) *z=level512+cacheAt;
 for(int i=0;i<THREADS;i++)memset(shares[cacheAt][i].key,0,sizeof shares[0][0].key);
 for(int x=0;x<10;x++)for(int p=0;p<Patterns;p++){float *a=caches[cacheAt].row[x][p];memset(a,0,R*sizeof *a);mul(H,R,1,table->t[p],(const float*)(net->rows+x*H),a);}
 for(int y=0;y<18;y++)for(int p=0;p<Patterns;p++){float *a=caches[cacheAt].col[y][p];memset(a,0,C*sizeof *a);mul(H,C,1,table->t[p],(const float*)(net->cols+y*H),a);}
 memcpy(z->dense,net->dense,sizeof z->dense);memset(z->clockIn,0,sizeof z->clockIn);memset(z->clockSum,0,sizeof z->clockSum);
 for(int n=0;n<=CLOCKS;n++){mul(INPUTS,E,1,basis[n],(const float*)net->clock,z->clockIn[n]);mul(INPUTS,D,1,basis[n],(const float*)(net->dense+Spatial),z->clockSum[n]);}
 for(int l=0;l<Layers;l++){
  const Layer *a=net->layer+l;const float down=1/sqrtf(Way);for(int i=0;i<E;i++)for(int j=0;j<E;j++)z->layer[l].ask[i][j]=a->ask[i][j]*down;
  if(!l)for(int i=0;i<E;i++){memcpy(z->first[i],z->layer[0].ask[i],E*sizeof(float));memcpy(z->first[i]+E,a->offer[i],E*sizeof(float));memcpy(z->first[i]+2*E,a->give[i],E*sizeof(float));}
  memcpy(z->layer[l].offer,a->offer,sizeof a->offer);memcpy(z->layer[l].give,a->give,sizeof a->give);memcpy(z->layer[l].take,a->take,sizeof a->take);
  memcpy(z->layer[l].work,a->work,sizeof z->layer[l].work);memcpy(z->layer[l].done,a->done,sizeof a->done);
  for(int w=0;w<HEADS;w++)TURN(z->layer[l].pairs[w],a->pairs[w],Parts,Parts);
 }
}
#define INLINE static inline __attribute__((always_inline))
INLINE __m512 active(__m512 v){return _mm512_mask_mul_ps(v,_mm512_cmp_ps_mask(v,_mm512_setzero_ps(),_CMP_LE_OQ),v,_mm512_set1_ps(LEAK));}
// e^x for x of 0 or less: 2^n times a polynomial in what is left, which is at most half of ln 2. Within 3 in ten million.
INLINE __m512 power(__m512 x){
 __m512 n=_mm512_roundscale_ps(_mm512_mul_ps(x,_mm512_set1_ps(1.44269504f)),_MM_FROUND_TO_NEAREST_INT|_MM_FROUND_NO_EXC);
 __m512 r=_mm512_fnmadd_ps(n,_mm512_set1_ps(.693359375f),x);r=_mm512_fnmadd_ps(n,_mm512_set1_ps(-2.12194440e-4f),r);
 __m512 p=_mm512_set1_ps(1/120.f);
 p=_mm512_fmadd_ps(p,r,_mm512_set1_ps(1/24.f));p=_mm512_fmadd_ps(p,r,_mm512_set1_ps(1/6.f));p=_mm512_fmadd_ps(p,r,_mm512_set1_ps(.5f));
 p=_mm512_fmadd_ps(p,r,_mm512_set1_ps(1));p=_mm512_fmadd_ps(p,r,_mm512_set1_ps(1));return _mm512_scalef_ps(p,n);
}
// Where numbers lie along registers: out = from + x w, n by m, with m in sixteens and n in fours. Four sums, so that they overlap in the pipeline.
INLINE void along(int n,int m,const float *x,int stride,const float *w,const float *from,float *out){
 for(int at=0;at<m;at+=m%96?64:96){ // at most 24 registers of sums
  const int V=(m-at<(m%96?64:96)?m-at:m%96?64:96)/16;__m512 a[4][6];
#pragma GCC unroll 6
  for(int j=0;j<V;j++){a[0][j]=from?_mm512_loadu_ps(from+at+16*j):_mm512_setzero_ps();a[1][j]=a[2][j]=a[3][j]=_mm512_setzero_ps();}
  for(int i=0;i<n;i+=4){
#pragma GCC unroll 4
   for(int k=0;k<4;k++){
    const __m512 u=_mm512_set1_ps(x[(i+k)*stride]);
#pragma GCC unroll 6
    for(int j=0;j<V;j++)a[k][j]=_mm512_fmadd_ps(u,_mm512_loadu_ps(w+(i+k)*m+at+16*j),a[k][j]);
   }
  }
#pragma GCC unroll 6
  for(int j=0;j<V;j++)_mm512_storeu_ps(out+at+16*j,_mm512_add_ps(_mm512_add_ps(a[0][j],a[1][j]),_mm512_add_ps(a[2][j],a[3][j])));
 }
}
INLINE void table(int m,const float *bias,int n,const float *const *t,float *out){ // the sum of n table rows, then activated
 for(int j=0;j<m;j+=16){
  __mmask16 k=m-j<16?(1<<(m-j))-1:0xffff;__m512 a=_mm512_maskz_loadu_ps(k,bias+j),b=_mm512_setzero_ps();
  for(int i=0;i+1<n;i+=2){a=_mm512_add_ps(a,_mm512_maskz_loadu_ps(k,t[i]+j));b=_mm512_add_ps(b,_mm512_maskz_loadu_ps(k,t[i+1]+j));}
  _mm512_mask_storeu_ps(out+j,k,active(_mm512_add_ps(a,b)));
 }
}
static void __attribute__((noinline)) learnPart(const Board *b,const Net *net,int p,Known *z){
 float f[3*R+C],n[E];
 if(p<Groups){
  uint32_t w[6];for(int y=0;y<6;y++)w[y]=row(b,3*p+y);
  for(int o=0;o<3;o++){const float *t[10];for(int x=0;x<10;x++)t[x]=caches[cacheAt].row[x][(w[o]>>x&7)|(w[o+1]>>x&7)<<3|(w[o+2]>>x&7)<<6|(w[o+3]>>x&7)<<9];table(R,net->rows[10*H],10,t,f+o*R);}
  along(3*R,E,f,1,(const float*)net->rowIn,net->place[p],z->is);
 }else{
  const float *t[18];uint32_t w=0;for(int y=0;y<3;y++)w=w>>3|(row(b,y)>>(p-Groups)&7)<<9;
  for(int y=0;y<18;y++){w=w>>3|(row(b,y+3)>>(p-Groups)&7)<<9;t[y]=caches[cacheAt].col[y][w];}table(C,net->cols[18*H],18,t,f);
  along(C,E,f,1,(const float*)net->colIn,net->place[p],z->is);
 }
 __m512 sum=_mm512_setzero_ps();for(int i=0;i<E;i+=16){__m512 v=_mm512_loadu_ps(z->is+i);sum=_mm512_fmadd_ps(v,v,sum);}
 float scale=1/sqrtf(_mm512_reduce_add_ps(sum)/E+TINY);for(int i=0;i<E;i++)n[i]=z->is[i]*scale;
 along(E,3*E,n,1,level512[cacheAt].first[0],0,z->ask);
}
// Sixteen rows of sixteen, turned: from a number for each part to a register for each number.
INLINE void turn16(const float *const *in,int at,__m512 *out){
 __m512 a[16],b[16];
#pragma GCC unroll 16
 for(int i=0;i<8;i++){ // 256 bits of row i beside 256 of row i+8: half the shuffles are loads
  a[i]=_mm512_insertf32x8(_mm512_castps256_ps512(_mm256_load_ps(in[i]+at)),_mm256_load_ps(in[i+8]+at),1);
  a[i+8]=_mm512_insertf32x8(_mm512_castps256_ps512(_mm256_load_ps(in[i]+at+8)),_mm256_load_ps(in[i+8]+at+8),1);
 }
#pragma GCC unroll 2
 for(int h=0;h<16;h+=8){
#pragma GCC unroll 4
  for(int i=0;i<8;i+=2){b[h+i]=_mm512_unpacklo_ps(a[h+i],a[h+i+1]);b[h+i+1]=_mm512_unpackhi_ps(a[h+i],a[h+i+1]);}
  __m512 c[8];
#pragma GCC unroll 2
  for(int i=0;i<8;i+=4){
   c[i]=_mm512_shuffle_ps(b[h+i],b[h+i+2],0x44);c[i+1]=_mm512_shuffle_ps(b[h+i],b[h+i+2],0xee);
   c[i+2]=_mm512_shuffle_ps(b[h+i+1],b[h+i+3],0x44);c[i+3]=_mm512_shuffle_ps(b[h+i+1],b[h+i+3],0xee);
  }
  const __m512i low=_mm512_setr_epi32(0,1,2,3,16,17,18,19,8,9,10,11,24,25,26,27),high=_mm512_setr_epi32(4,5,6,7,20,21,22,23,12,13,14,15,28,29,30,31);
#pragma GCC unroll 4
  for(int i=0;i<4;i++){out[h+i]=_mm512_permutex2var_ps(c[i],low,c[i+4]);out[h+i+4]=_mm512_permutex2var_ps(c[i],high,c[i+4]);}
 }
}
// z += x w for all parts, n by m, eight outputs at a time.
INLINE void every(int n,int m,const __m512 *x,const float *w,__m512 *z){
 for(int j=0;j<m;j+=8){
  __m512 a[8];
#pragma GCC unroll 8
  for(int k=0;k<8;k++)a[k]=z[j+k];
  for(int i=0;i<n;i++){
   const __m512 v=x[i];const float *u=w+i*m+j;
#pragma GCC unroll 8
   for(int k=0;k<8;k++)a[k]=_mm512_fmadd_ps(v,_mm512_set1_ps(u[k]),a[k]);
  }
#pragma GCC unroll 8
  for(int k=0;k<8;k++)z[j+k]=a[k];
 }
}
INLINE __m512 scaling(const __m512 *x){
 __m512 a=_mm512_setzero_ps(),b=a;for(int i=0;i<E;i+=2){a=_mm512_fmadd_ps(x[i],x[i],a);b=_mm512_fmadd_ps(x[i+1],x[i+1],b);}
 return _mm512_div_ps(_mm512_set1_ps(1),_mm512_sqrt_ps(_mm512_fmadd_ps(_mm512_add_ps(a,b),_mm512_set1_ps(1.f/E),_mm512_set1_ps(TINY))));
}
// What each part takes from the others. Number i of the part q that answers is offer[q*part+i*number], and so for give.
INLINE void looking(const __m512 *ask,const float *offer,const float *give,int part,int number,const float pairs[HEADS][Parts][Parts],__m512 *got){
 for(int w=0;w<HEADS;w++){
  __m512 u[Parts],most=_mm512_set1_ps(-INFINITY),all=_mm512_setzero_ps();
  for(int q=0;q<Parts;q+=8){
   __m512 a[8];
#pragma GCC unroll 8
   for(int k=0;k<8;k++)a[k]=_mm512_load_ps(pairs[w][q+k]);
   for(int i=w*Way;i<(w+1)*Way;i++){
    const __m512 v=ask[i];const float *o=offer+q*part+i*number;
#pragma GCC unroll 8
    for(int k=0;k<8;k++)a[k]=_mm512_fmadd_ps(v,_mm512_set1_ps(o[k*part]),a[k]);
   }
#pragma GCC unroll 8
   for(int k=0;k<8;k++){u[q+k]=a[k];most=_mm512_max_ps(most,a[k]);}
  }
#pragma GCC unroll 16
  for(int q=0;q<Parts;q++){u[q]=power(_mm512_sub_ps(u[q],most));all=_mm512_add_ps(all,u[q]);}
  all=_mm512_div_ps(_mm512_set1_ps(1),all);
  for(int i=w*Way;i<(w+1)*Way;i+=Way%8?4:8){
   enum {K=Way%8?4:8};__m512 a[K];
#pragma GCC unroll 8
   for(int k=0;k<K;k++)a[k]=_mm512_setzero_ps();
   for(int q=0;q<Parts;q++){
    const __m512 v=u[q];const float *o=give+q*part+i*number;
#pragma GCC unroll 8
    for(int k=0;k<K;k++)a[k]=_mm512_fmadd_ps(v,_mm512_set1_ps(o[k*number]),a[k]);
   }
#pragma GCC unroll 8
   for(int k=0;k<K;k++)got[i+k]=_mm512_mul_ps(a[k],all);
  }
 }
}
_Static_assert(Way%4==0,"FAST needs KNOWS/HEADS in fours");
static float cached(const Board *b,const Net *net,Cache *c){
 if(b->finished)return 0;
 typeof(level512[0]) *z=level512+cacheAt;typeof(shares[0][0]) *t=shares[cacheAt]+me;
 const float *is[Parts],*ask[Parts];float offer[Parts][E] __attribute__((aligned(64))),give[Parts][E] __attribute__((aligned(64)));
 for(int p=0;p<Parts;p++){
  uint64_t key=1ull<<63;
  if(p<Groups){for(int y=3*p;y<3*p+6&&y<20;y++)key^=(uint64_t)b->rows[y]<<10*(y-3*p);}
  else{int x=p-Groups;key|=(uint64_t)(x<9?b->cols[8-x]:0xfffff)<<40|(uint64_t)b->cols[9-x]<<20|(x?b->cols[10-x]:0xfffff);}
  int w=(int)(key*0x9E3779B97F4A7C15ull>>40)%Ways;Known *k=t->part[p]+w;if(t->key[p][w]!=key){learnPart(b,net,p,k);t->key[p][w]=key;}
  is[p]=k->is;ask[p]=k->ask;for(int i=0;i<E;i+=16){_mm512_store_ps(offer[p]+i,_mm512_load_ps(k->offer+i));_mm512_store_ps(give[p]+i,_mm512_load_ps(k->give+i));}
 }
 __m512 e[E],n[E],o[E],f[E],v[E],got[E],m[M];for(int i=0;i<E;i+=16){turn16(is,i,e+i);turn16(ask,i,n+i);}
 for(int l=0;l<Layers;l++){
  typeof(z->layer[0]) *a=z->layer+l;
  if(!l)looking(n,offer[0],give[0],E,1,a->pairs,got);
  else{
   __m512 r=scaling(e);for(int i=0;i<E;i++){n[i]=_mm512_mul_ps(e[i],r);o[i]=f[i]=v[i]=_mm512_setzero_ps();}
   every(E,E,n,a->ask[0],o);every(E,E,n,a->offer[0],f);every(E,E,n,a->give[0],v);looking(o,(const float*)f,(const float*)v,1,Parts,a->pairs,got);
  }
  if(!l)for(int i=0;i<E;i++)e[i]=_mm512_add_ps(e[i],_mm512_set1_ps(z->clockIn[b->horizon][i]));
  every(E,E,got,a->take[0],e);
  __m512 r=scaling(e);for(int i=0;i<E;i++)n[i]=_mm512_mul_ps(e[i],r);
  for(int i=0;i<M;i++)m[i]=_mm512_set1_ps(net->layer[l].work[E][i]);
  every(E,M,n,a->work[0],m);for(int i=0;i<M;i++)m[i]=active(m[i]);
  every(M,E,m,a->done[0],e);
 }
 // The hidden layer: its numbers lie along registers.
 float sums[D] __attribute__((aligned(64))),x[Spatial] __attribute__((aligned(64)));
 for(int i=0;i<E;i+=16){const float *in[16];for(int k=0;k<16;k++)in[k]=(const float*)(e+i+k);__m512 out[16];turn16(in,0,out);for(int p=0;p<Parts;p++)_mm512_store_ps(x+p*E+i,out[p]);}
 along(Spatial,D,x,1,z->dense[0],z->clockSum[b->horizon],sums);
 return finish(net,sums,c);
}
