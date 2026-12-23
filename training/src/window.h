// The generator network's trunk, fast, for one or more networks: 4x3 filters over the walled board, a
// shared row layer, a shared column layer, a dense layer and a residual dense layer.
// A filter's output depends only on its 12-cell window, so its share of a row or column output is a
// table lookup. A row output then depends only on 4 board rows, and a column output on 3 board columns,
// so their shares of the dense layer are cached: boards in a search differ by one piece. Cached values
// depend only on the key, never on the order of evaluation. Not thread-safe.
// Define WN (prefix), WH, WR, WD (filters, row outputs, dense width) and WL (leak) before including.
#include <stdint.h>
#include <string.h>
#define WC2(a,b) a##b
#define WC1(a,b) WC2(a,b)
#define W_(x) WC1(WN,x)
#ifndef WAYS
#define WAYS 256
#endif
static struct {
 float row[10][4096][WR],col[18][4096][WH],rowBias[WR],colBias[WH];
 const float *dense,*denseBias,*residual,*residualBias;
 uint64_t rowKey[18][WAYS],colKey[10][WAYS];
 float rowPart[18][WAYS][WD],colPart[10][WAYS][WD];
} W_(net) __attribute__((aligned(64)));
static void W_(setup)(const float *conv,const float *convBias,const float *rows,const float *rowBias,const float *cols,const float *colBias,
  const float *dense,const float *denseBias,const float *residual,const float *residualBias){
 memset(&W_(net),0,sizeof W_(net));
 memcpy(W_(net).rowBias,rowBias,sizeof W_(net).rowBias);memcpy(W_(net).colBias,colBias,sizeof W_(net).colBias);
 W_(net).dense=dense;W_(net).denseBias=denseBias;W_(net).residual=residual;W_(net).residualBias=residualBias;
 for(int p=0;p<4096;p++)for(int k=0;k<WH;k++){
  float z=convBias[k];for(int i=0;i<12;i++)if(p>>(11-i)&1)z+=conv[i*WH+k];
  if(z<0)z*=WL;
  for(int x=0;x<10;x++)for(int j=0;j<WR;j++)W_(net).row[x][p][j]+=z*rows[(x*WH+k)*WR+j];
  for(int y=0;y<18;y++)for(int j=0;j<WH;j++)W_(net).col[y][p][j]+=z*cols[(y*WH+k)*WH+j];
 }
}
// z += x * w, n inputs to WD outputs
static inline __attribute__((always_inline)) void W_(add)(int n,const float *x,const float *w,float *restrict z){
 int i=0;
 for(;i+4<=n;i+=4){
  const float *a=w+i*WD,*b=a+WD,*c=b+WD,*d=c+WD;float p=x[i],q=x[i+1],r=x[i+2],s=x[i+3];
#pragma omp simd
  for(int j=0;j<WD;j++)z[j]+=(p*a[j]+q*b[j])+(r*c[j]+s*d[j]);
 }
 for(i=n&~3;i<n;i++){const float *a=w+i*WD;float p=x[i];
#pragma omp simd
  for(int j=0;j<WD;j++)z[j]+=p*a[j];
 }
}
static inline int W_(way)(uint64_t key){return (int)(key*0x9E3779B97F4A7C15ull>>40)%WAYS;}
static const float *W_(rowShare)(int y,const uint32_t *r){
 uint64_t key=1ull<<63|(uint64_t)r[y]<<36|(uint64_t)r[y+1]<<24|r[y+2]<<12|r[y+3];int w=W_(way)(key);
 float *z=W_(net).rowPart[y][w];if(W_(net).rowKey[y][w]==key)return z;
 float o[WR];memcpy(o,W_(net).rowBias,sizeof o);
 for(int x=0;x<10;x++){
  int s=9-x;const float *t=W_(net).row[x][(r[y]>>s&7)<<9|(r[y+1]>>s&7)<<6|(r[y+2]>>s&7)<<3|(r[y+3]>>s&7)];
#pragma omp simd
  for(int j=0;j<WR;j++)o[j]+=t[j];
 }
 for(int j=0;j<WR;j++)o[j]=o[j]>0?o[j]:o[j]*WL;
 memset(z,0,WD*sizeof *z);W_(add)(WR,o,W_(net).dense+y*WR*WD,z);W_(net).rowKey[y][w]=key;return z;
}
static const float *W_(colShare)(int x,const uint32_t *c,const uint32_t *r){
 uint64_t key=1ull<<63|(uint64_t)c[x]<<40|(uint64_t)c[x+1]<<20|c[x+2];int w=W_(way)(key);
 float *z=W_(net).colPart[x][w];if(W_(net).colKey[x][w]==key)return z;
 float o[WH];memcpy(o,W_(net).colBias,sizeof o);int s=9-x;
 for(int y=0;y<18;y++){
  const float *t=W_(net).col[y][(r[y]>>s&7)<<9|(r[y+1]>>s&7)<<6|(r[y+2]>>s&7)<<3|(r[y+3]>>s&7)];
#pragma omp simd
  for(int j=0;j<WH;j++)o[j]+=t[j];
 }
 for(int j=0;j<WH;j++)o[j]=o[j]>0?o[j]:o[j]*WL;
 memset(z,0,WD*sizeof *z);W_(add)(WH,o,W_(net).dense+(18*WR+x*WH)*WD,z);W_(net).colKey[x][w]=key;return z;
}
// The last hidden layer for a board with columns cols, rows rows and this lines-left input.
static void W_(hidden)(const uint32_t *cols,const uint16_t *rows,int lines,float *restrict g){
 uint32_t r[21],c[12];float h[WD];
 for(int i=0;i<20;i++)r[i]=rows[i]<<1|0x801;
 r[20]=0xfff;c[0]=c[11]=0xfffff;for(int j=0;j<10;j++)c[j+1]=cols[j];
 float left[3]={lines/130.f,(lines<10?lines:10)/10.f,lines<=4};
 memcpy(h,W_(net).denseBias,sizeof h);
#if SWIFT
 for(int y=0;y<18;y++){const char *t=(const char*)W_(net).rowPart[y][W_(way)(1ull<<63|(uint64_t)r[y]<<36|(uint64_t)r[y+1]<<24|r[y+2]<<12|r[y+3])];for(int j=0;j<WD*4;j+=64)__builtin_prefetch(t+j);}
 for(int x=0;x<10;x++){const char *t=(const char*)W_(net).colPart[x][W_(way)(1ull<<63|(uint64_t)c[x]<<40|(uint64_t)c[x+1]<<20|c[x+2])];for(int j=0;j<WD*4;j+=64)__builtin_prefetch(t+j);}
#endif
 for(int y=0;y<18;y++){const float *t=W_(rowShare)(y,r);
#pragma omp simd
  for(int j=0;j<WD;j++)h[j]+=t[j];}
 for(int x=0;x<10;x++){const float *t=W_(colShare)(x,c,r);
#pragma omp simd
  for(int j=0;j<WD;j++)h[j]+=t[j];}
 W_(add)(3,left,W_(net).dense+(18*WR+10*WH)*WD,h);
 for(int j=0;j<WD;j++)h[j]=h[j]>0?h[j]:h[j]*WL;
 memcpy(g,W_(net).residualBias,sizeof h);W_(add)(WD,h,W_(net).residual,g);
 for(int j=0;j<WD;j++)g[j]=(g[j]>0?g[j]:g[j]*WL)+h[j];
}
#undef WN
#undef WH
#undef WR
#undef WD
#undef WL
