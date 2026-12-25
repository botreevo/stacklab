/* The sums of a row-and-column network's hidden layer in 16-bit numbers (SWIFT=2). Define SN (prefix), SR, SC and SD (row, column and
   hidden outputs) before including. Like the tables of spatial.h and window.h, with a board's shares of the hidden sums cached by the
   rows or columns they depend on, but half the size, and a new share takes half the multiplications.
   Every feature and hidden sum has a scale of its own, set so that the largest seen on SMALLBOARDS boards of rough play is 1/SMALLROOM of
   what fits. Each share is less its average over those boards, which goes back in at the end, so the sums stay near the middle. Sums stop at the ends rather than wrap round.
   A window's pattern has the upper row in the low bits, and window x covers the bits x to x+2 of a walled row: see `window` in spatial.h. */
#include <immintrin.h>
#define SC2(a,b) a##b
#define SC1(a,b) SC2(a,b)
#define S_(x) SC1(SN,x)
#ifndef SMALLWAYS
#define SMALLWAYS 2048
#endif
#ifndef SMALLROOM
#define SMALLROOM 2.5
#endif
#ifndef SMALLBOARDS
#define SMALLBOARDS 3000
#endif
_Static_assert(SR%2==0&&SC%2==0&&SR<=64&&SC<=64&&SD%32==0,"small.h needs even rows and columns up to 64, and a hidden layer in thirty-twos");
typedef struct {
 int16_t row[10][4096][SR],col[18][4096][SC];
 int16_t rowDense[18][SR/2][SD][2],colDense[10][SC/2][SD][2];
 int32_t rowShift[SD],colShift[SD],start[28][SD];int16_t rowBias[64],colBias[64];
 int16_t rowPart[18][SMALLWAYS][SD],colPart[10][SMALLWAYS][SD];
 uint64_t rowKey[18][SMALLWAYS],colKey[10][SMALLWAYS];
 float scale[SD],back[SD],middle[SD];int16_t leak;
} S_(Small);
static int16_t S_(near)(double x){return x>32767?32767:x<-32767?-32767:(int16_t)lrint(x);}
static void S_(axis)(int places,int windows,int m,const float *table,const float *bias,const float *dense,const float *scale,const double *most,const double (*average)[SD],int16_t *t16,int16_t *b16,int16_t *w16,int32_t *shift){
 double unit[64];
 for(int j=0;j<m;j++){unit[j]=32767/(SMALLROOM)/fmax(most[j],1e-9);b16[j]=S_(near)(bias[j]*unit[j]);for(long i=0;i<windows*4096l;i++)t16[i*m+j]=S_(near)(table[i*m+j]*unit[j]);}
 for(int d=0;d<SD;d++){ // a share is shifted right by a number of bits of each output's own, so that no sum of products can overflow
  double top=1e-30,sum=1e-30;
  for(int y=0;y<places;y++){double s=0;for(int j=0;j<m;j++){double w=fabs(dense[(y*m+j)*SD+d])*scale[d]/unit[j];s+=w;top=fmax(top,w);}sum=fmax(sum,s);}
  int bits=floor(fmin(log2(32767/top),log2(65000/sum)));
  double off=1e-30;for(int y=0;y<places;y++)off=fmax(off,fabs(average[y][d])*scale[d]); // what start takes off must fit too: with next to no weights here, 30 bits would clip it
  bits=fmin(bits,floor(log2(1e9/off)));bits=bits<1?1:bits>30?30:bits;shift[d]=bits;
  for(int y=0;y<places;y++)for(int j=0;j<m;j++)w16[(y*(m/2)+j/2)*SD*2+d*2+j%2]=S_(near)(ldexp(dense[(y*m+j)*SD+d]*scale[d]/unit[j],bits));
 }
}
// The largest sums, feature by feature, that turn up in rough play: the flattest landing with the fewest holes, or now and then any.
static void S_(largest)(const float *row,const float *col,const float *rowBias,const float *colBias,const float *dense,float leak,double *rowMost,double *colMost,double *most,double average[28][SD]){
 Pieces rng={20261223};Board b={0};double *all=calloc((SMALLBOARDS)*(long)SD,sizeof *all),low[SD],high[SD];int kept=0;for(int d=0;d<SD;d++){low[d]=1e30;high[d]=-1e30;}
 for(int n=0;n<(SMALLBOARDS);n++){
  Board a[MAXC];int k=choices(&b,nextPiece(&rng),a),best=0;double least=INFINITY;if(!k||b.finished){memset(&b,0,sizeof b);continue;}
  for(int i=0;i<k;i++){double u=0;for(int x=0;x<10;x++){int high=bitLength(a[i].cols[x]);u+=high*high+12*(high-__builtin_popcount(a[i].cols[x]));}if(u<least){least=u;best=i;}}
  b=a[uniform(&rng)<.1?(int)(k*uniform(&rng)):best];
  uint32_t r[21];double *h=all+SD*(long)kept++;for(int y=0;y<20;y++)r[y]=2049|b.rows[y]<<1;r[20]=4095;
  for(int axis=0;axis<2;axis++){
   int m=axis?SC:SR;const float *w=dense+(axis?18*SR*SD:0);
   for(int at=0;at<(axis?10:18);at++)for(int j=0;j<m;j++){
    double z=(axis?colBias:rowBias)[j];
    for(int i=0;i<(axis?18:10);i++){int y=axis?i:at,x=axis?at:i,p=(r[y]>>x&7)|(r[y+1]>>x&7)<<3|(r[y+2]>>x&7)<<6|(r[y+3]>>x&7)<<9;z+=(axis?col:row)[(i*4096l+p)*m+j];}
    double *top=(axis?colMost:rowMost)+j;*top=fmax(*top,fabs(z));if(z<0)z*=leak;for(int d=0;d<SD;d++){double v=z*w[(at*m+j)*SD+d];h[d]+=v;average[(axis?18:0)+at][d]+=v;}
   }
  }
  for(int d=0;d<SD;d++){low[d]=fmin(low[d],h[d]);high[d]=fmax(high[d],h[d]);}
 }
 for(int d=0;d<SD;d++){ // what's taken off adds up to the middle of the range
  double sum=0;for(int i=0;i<28;i++)sum+=average[i][d]/=kept;
  for(int i=0;i<28;i++)average[i][d]+=((low[d]+high[d])/2-sum)/28;
  most[d]=(high[d]-low[d])/2;
 }
 free(all);
}
// row[10][4096][SR] and col[18][4096][SC]: a window's share of a row or column sum. dense: 18 rows' features, then 10 columns', by SD.
static void S_(setup)(S_(Small) *s,const float *row,const float *col,const float *rowBias,const float *colBias,const float *dense,float leak){
 memset(s,0,sizeof *s);s->leak=lrint(leak*32768);double most[SD]={0},rowMost[SR]={0},colMost[SC]={0};static double average[28][SD];memset(average,0,sizeof average);
 S_(largest)(row,col,rowBias,colBias,dense,leak,rowMost,colMost,most,average);
 for(int d=0;d<SD;d++){s->scale[d]=32767/(SMALLROOM)/fmax(most[d],1e-9);s->back[d]=1/s->scale[d];}
 S_(axis)(18,10,SR,row,rowBias,dense,s->scale,rowMost,(const double(*)[SD])average,s->row[0][0],s->rowBias,s->rowDense[0][0][0],s->rowShift);
 S_(axis)(10,18,SC,col,colBias,dense+18*SR*SD,s->scale,colMost,(const double(*)[SD])(average+18),s->col[0][0],s->colBias,s->colDense[0][0][0],s->colShift);
 for(int d=0;d<SD;d++)for(int i=0;i<28;i++){int bits=(i<18?s->rowShift:s->colShift)[d];s->start[i][d]=(1<<(bits-1))-(int32_t)lrint(fmax(-1e9,fmin(1e9,ldexp(average[i][d]*s->scale[d],bits))));s->middle[d]+=average[i][d];}
}
static inline int S_(way)(uint64_t key){return (int)(key*0x9E3779B97F4A7C15ull>>40)%SMALLWAYS;}
static inline __attribute__((always_inline)) void S_(fresh)(int m,int n,const int16_t *const *t,const int16_t *bias,int16_t leak,const int16_t *w,const int32_t *shift,const int32_t *start,int16_t *out){
 int32_t pair[32] __attribute__((aligned(64)));
#pragma GCC unroll 2
 for(int at=0;at<m;at+=32){
  const __mmask32 k=m-at<32?(1u<<(m-at))-1:0xffffffffu;__m512i z=_mm512_maskz_loadu_epi16(k,bias+at);
  for(int i=0;i<n;i++)z=_mm512_adds_epi16(z,_mm512_maskz_loadu_epi16(k,t[i]+at));
  z=leak?_mm512_mask_mulhrs_epi16(z,_mm512_movepi16_mask(z),z,_mm512_set1_epi16(leak)):_mm512_max_epi16(z,_mm512_setzero_si512());
  _mm512_store_si512(pair+at/2,z);
 }
 enum {V=SD/16};__m512i a[V];
#pragma GCC unroll 8
 for(int j=0;j<V;j++)a[j]=_mm512_loadu_si512(start+j*16);
 for(int i=0;i<m/2;i++){
  __m512i x=_mm512_set1_epi32(pair[i]);
#pragma GCC unroll 8
  for(int j=0;j<V;j++)a[j]=_mm512_dpwssd_epi32(a[j],x,_mm512_loadu_si512(w+(i*V+j)*32));
 }
 const __m512i order=_mm512_setr_epi64(0,2,4,6,1,3,5,7);
#pragma GCC unroll 8
 for(int j=0;j<V;j++)a[j]=_mm512_srav_epi32(a[j],_mm512_loadu_si512(shift+j*16));
#pragma GCC unroll 4
 for(int j=0;j<V;j+=2)_mm512_storeu_si512(out+j*16,_mm512_permutexvar_epi64(order,_mm512_packs_epi32(a[j],a[j+1])));
}
// The sum of a board's 28 shares. In ordinary numbers it's h x back + middle, with the clock's share and the bias still to add.
static inline void S_(sums)(S_(Small) *s,const uint32_t *cols,const uint16_t *rows,int16_t *h){
 uint64_t key[28];int16_t *part[28];uint32_t r[21];enum {V=SD/32};
 for(int y=0;y<20;y++)r[y]=2049|rows[y]<<1;
 r[20]=4095;
 for(int y=0;y<18;y++){uint64_t k=1ull<<63|(uint64_t)r[y]<<36|(uint64_t)r[y+1]<<24|r[y+2]<<12|r[y+3];int w=S_(way)(k);part[y]=s->rowPart[y][w];key[y]=k^s->rowKey[y][w];if(key[y])s->rowKey[y][w]=k;}
 for(int x=0;x<10;x++){uint64_t k=1ull<<63|(uint64_t)(x<9?cols[8-x]:0xfffff)<<40|(uint64_t)cols[9-x]<<20|(x?cols[10-x]:0xfffff);int w=S_(way)(k);part[18+x]=s->colPart[x][w];key[18+x]=k^s->colKey[x][w];if(key[18+x])s->colKey[x][w]=k;}
 for(int i=0;i<28;i++)if(!key[i])for(int j=0;j<V;j++)_mm_prefetch((const char*)(part[i]+32*j),_MM_HINT_T0);
#define AT(y,x) ((r[y]>>(x)&7)|(r[(y)+1]>>(x)&7)<<3|(r[(y)+2]>>(x)&7)<<6|(r[(y)+3]>>(x)&7)<<9)
 for(int y=0;y<18;y++)if(key[y]){const int16_t *t[10];for(int x=0;x<10;x++)t[x]=s->row[x][AT(y,x)];S_(fresh)(SR,10,t,s->rowBias,s->leak,s->rowDense[y][0][0],s->rowShift,s->start[y],part[y]);}
 for(int x=0;x<10;x++)if(key[18+x]){const int16_t *t[18];for(int y=0;y<18;y++)t[y]=s->col[y][AT(y,x)];S_(fresh)(SC,18,t,s->colBias,s->leak,s->colDense[x][0][0],s->colShift,s->start[18+x],part[18+x]);}
#undef AT
 __m512i a[V];
#pragma GCC unroll 4
 for(int j=0;j<V;j++)a[j]=_mm512_setzero_si512();
 for(int i=0;i<28;i++)
#pragma GCC unroll 4
  for(int j=0;j<V;j++)a[j]=_mm512_adds_epi16(a[j],_mm512_loadu_si512(part[i]+32*j));
#pragma GCC unroll 4
 for(int j=0;j<V;j++)_mm512_storeu_si512(h+32*j,a[j]);
}
#undef SN
#undef SR
#undef SC
#undef SD
#undef S_
#undef SC1
#undef SC2
