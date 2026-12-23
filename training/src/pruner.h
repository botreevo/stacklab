#pragma once
#include <stddef.h>
// A pruning network: one pass over a board scores every landing of all seven pieces, so a search can
// value only the most promising replies. Trained by tools/pruner.py on the generator network's own values.
// Outputs: 19 distinct orientations x 10 left edges x (straight drop, or tucked under something).
// Needs board.h. Sizes are set at compile time and checked against the file.
#ifndef PRUNER_H
#define PRUNER_H 16
#define PRUNER_R 24
#define PRUNER_D 128
#endif
enum {LANDINGS=380,PH=PRUNER_H,PR=PRUNER_R,PD=PRUNER_D,PJ=18*PR+10*PH+3};
typedef struct {float conv[13][PH],rows[10*PH+1][PR],cols[18*PH+1][PH],d1[PJ+1][PD],d2[PD+1][PD],out[PD+1][LANDINGS];} Pruner;
enum {PrunerPad=15-offsetof(Pruner,d1)/4%16};
static struct {float pad[PrunerPad+1];Pruner net;} prunerBox __attribute__((aligned(64))); // so that d1 and d2's rows start on cache lines
#define pruner prunerBox.net
#define WN prunerTrunk_
#define WH PRUNER_H
#define WR PRUNER_R
#define WD PRUNER_D
#define WL 0.f
#include "window.h"
static int slotOf[28],leftOf[28];
static void indexLandings(void){
 int n=0;
 for(int s=0;s<28;s++){
  int first=s/4*4+FIRST[s];slotOf[s]=s==first?n++:slotOf[first];
  leftOf[s]=4;for(int j=0;j<4;j++)if(CELLS[s*8+2*j+1]<leftOf[s])leftOf[s]=CELLS[s*8+2*j+1];
 }
 if(n!=19)abort();
}
#if SWIFT
static void prunerSwift(void);
#endif
#if SWIFT>1
// SWIFT=2: the shares in 16 bits (small.h), and so are the residual layer's and the scores' weights. Its inputs are scaled to the largest each time.
#define SN pruner16_
#define SR PRUNER_R
#define SC PRUNER_H
#define SD PRUNER_D
#include "small.h"
static pruner16_Small pruner16 __attribute__((aligned(64)));
enum {Wide=384};
static int16_t residual16[PD/2][PD][2] __attribute__((aligned(64))),scores16[2][PD/2][Wide/2][2] __attribute__((aligned(64)));
static float residualBack[PD],scoresBack[2][Wide/2];
// Weights of m outputs, each output with a scale of its own that no sum of products can overflow. w[i*step+j*gap].
static void inSixteen(int m,const float *w,int step,int gap,int16_t *to,int wide,float *back){
 for(int j=0;j<m;j++){double sum=1e-30;for(int i=0;i<PD;i++)sum+=fabs(w[i*step+j*gap]);double scale=fmin(65000/sum,1e9);for(int i=0;i<PD;i++)scale=fmin(scale,32767/fmax(1e-30,fabs(w[i*step+j*gap])));
  back[j]=1/scale;for(int i=0;i<PD;i++)to[(i/2*wide+j)*2+i%2]=lrint(w[i*step+j*gap]*scale);}
}
static void prunerSixteen(void){
 static float row[10][4096][PR],col[18][4096][PH],dense[18*PR+10*PH][PD]; // small.h counts windows from the right and puts the upper row in the low bits
 for(int p=0;p<4096;p++){int q=(p&7)<<9|(p>>3&7)<<6|(p>>6&7)<<3|p>>9;for(int x=0;x<10;x++)memcpy(row[x][p],prunerTrunk_net.row[9-x][q],sizeof row[x][p]);for(int y=0;y<18;y++)memcpy(col[y][p],prunerTrunk_net.col[y][q],sizeof col[y][p]);}
 memcpy(dense,pruner.d1,sizeof(float)*18*PR*PD);for(int x=0;x<10;x++)memcpy(dense[18*PR+x*PH],pruner.d1[18*PR+(9-x)*PH],sizeof(float)*PH*PD);
 pruner16_setup(&pruner16,row[0][0],col[0][0],pruner.rows[10*PH],pruner.cols[18*PH],dense[0],0);
 inSixteen(PD,pruner.d2[0],PD,1,residual16[0][0],PD,residualBack);for(int k=0;k<2;k++)inSixteen(LANDINGS/2,pruner.out[0]+k,LANDINGS,2,scores16[k][0][0],Wide/2,scoresBack[k]);
}
// y = bias + x w, for x at or above zero
static inline __attribute__((always_inline)) void times16(int lines,const float *x,const int16_t *w,const float *back,const float *bias,float *y){
 __m512 top=_mm512_set1_ps(1e-9f);for(int i=0;i<PD;i+=16)top=_mm512_max_ps(top,_mm512_loadu_ps(x+i));
 float most=_mm512_reduce_max_ps(top);const __m512 up=_mm512_set1_ps(32767/most);int32_t pair[PD/2] __attribute__((aligned(64)));
 for(int i=0;i<PD;i+=32)_mm512_store_si512(pair+i/2,_mm512_inserti64x4(_mm512_castsi256_si512(_mm512_cvtepi32_epi16(_mm512_cvtps_epi32(_mm512_mul_ps(_mm512_loadu_ps(x+i),up)))),_mm512_cvtepi32_epi16(_mm512_cvtps_epi32(_mm512_mul_ps(_mm512_loadu_ps(x+i+16),up))),1));
 __m512i a[lines];
#pragma GCC unroll 12
 for(int j=0;j<lines;j++)a[j]=_mm512_setzero_si512();
 for(int i=0;i<PD/2;i++){
  if(!pair[i])continue; // many are: the leak is zero
  __m512i p=_mm512_set1_epi32(pair[i]);
#pragma GCC unroll 12
  for(int j=0;j<lines;j++)a[j]=_mm512_dpwssd_epi32(a[j],p,_mm512_load_si512(w+(i*lines+j)*32));
 }
 const __m512 down=_mm512_set1_ps(most/32767);
#pragma GCC unroll 12
 for(int j=0;j<lines;j++)_mm512_storeu_ps(y+16*j,_mm512_fmadd_ps(_mm512_mul_ps(_mm512_cvtepi32_ps(a[j]),down),_mm512_loadu_ps(back+16*j),_mm512_loadu_ps(bias+16*j)));
}
static void hidden16(const uint32_t *cols,const uint16_t *rows,int lines,float *g){
 int16_t s[PD] __attribute__((aligned(64)));float h[PD];float left[3]={lines/130.f,(lines<10?lines:10)/10.f,lines<=4};const float *w=pruner.d1[18*PR+10*PH],*bias=pruner.d1[PJ];const __m512 none=_mm512_setzero_ps();
 pruner16_sums(&pruner16,cols,rows,s);
 for(int j=0;j<PD;j+=16){
  __m512 a=_mm512_add_ps(_mm512_loadu_ps(bias+j),_mm512_loadu_ps(pruner16.middle+j));for(int k=0;k<3;k++)a=_mm512_fmadd_ps(_mm512_set1_ps(left[k]),_mm512_loadu_ps(w+k*PD+j),a);
  a=_mm512_fmadd_ps(_mm512_loadu_ps(pruner16.back+j),_mm512_cvtepi32_ps(_mm512_cvtepi16_epi32(_mm256_load_si256((const __m256i*)(s+j)))),a);_mm512_storeu_ps(h+j,_mm512_max_ps(a,none));
 }
 times16(PD/16,h,residual16[0][0],residualBack,pruner.d2[PD],g);
 for(int j=0;j<PD;j+=16)_mm512_storeu_ps(g+j,_mm512_add_ps(_mm512_max_ps(_mm512_loadu_ps(g+j),none),_mm512_loadu_ps(h+j)));
}
#endif
static int prunerLoad(const char *path){
 int size[3];FILE *f=fopen(path,"rb");indexLandings();
 if(!f||fread(size,4,3,f)!=3||size[0]!=PH||size[1]!=PR||size[2]!=PD||fread(&pruner,sizeof pruner,1,f)!=1)return 0;
 fclose(f);
 prunerTrunk_setup(pruner.conv[0],pruner.conv[12],pruner.rows[0],pruner.rows[10*PH],pruner.cols[0],pruner.cols[18*PH],
  pruner.d1[0],pruner.d1[PJ],pruner.d2[0],pruner.d2[PD]);
#if SWIFT
 prunerSwift();
#endif
 return 1;
}
static inline int landing(const int *h,int piece,int grid,int row,int col){
 int s=piece*4,tuck=0;while(GRIDS[s]!=grid)s++;
 for(int c=0;c<4;c++)tuck|=20-(row+CELLS[s*8+2*c])<=h[col+CELLS[s*8+2*c+1]];
 return (slotOf[s]*10+col+leftOf[s])*2+tuck;
}
// linesLeft is the value network's own input for this board. z gets a score for each landing, higher being better.
static void prunerPass(const uint32_t *cols,const uint16_t *rows,int linesLeft,float *restrict z){
 float g[PD];prunerTrunk_hidden(cols,rows,linesLeft,g);
 memcpy(z,pruner.out[PD],LANDINGS*sizeof *z);
 for(int i=0;i<PD;i+=4){
  const float *a=pruner.out[i],*b=pruner.out[i+1],*c=pruner.out[i+2],*d=pruner.out[i+3];
#pragma omp simd
  for(int j=0;j<LANDINGS;j++)z[j]+=(g[i]*a[j]+g[i+1]*b[j])+(g[i+2]*c[j]+g[i+3]*d[j]);
 }
}
#if SWIFT
/* The same scores for less: straight drops at once, tucks when a board first has one. Few boards do. z holds 192 scores of drops, 192 of
   tucks, the hidden layer, and whether the tucks are there. swiftSlot says where a landing's score is. The sums are taken in prunerPass's order. */
typedef float Sixteen __attribute__((vector_size(64)));
enum {Lines=12,Half=16*Lines,Hidden=2*Half,Tucked=Hidden+PD,SwiftScores=Tucked+16};
static struct {Sixteen out[2][PD][Lines],bias[2][Lines];} swiftOut;static int slotAt[28];
static void prunerSwift(void){
 memset(&swiftOut,0,sizeof swiftOut);
#if SWIFT>1
 prunerSixteen();
#endif
 for(int k=0;k<2;k++)for(int j=0;j<LANDINGS/2;j++){((float*)swiftOut.bias[k])[j]=pruner.out[PD][2*j+k];for(int i=0;i<PD;i++)((float*)swiftOut.out[k][i])[j]=pruner.out[i][2*j+k];}
 for(int s=0;s<28;s++){int first=s/4*4;while(GRIDS[first]!=GRIDS[s])first++;slotAt[s]=slotOf[first]*10+leftOf[first];}
}
static __attribute__((noinline)) void prunerHalf(int k,const float *g,float *z){
#if SWIFT>1
 times16(Lines,g,scores16[k][0][0],scoresBack[k],(const float*)swiftOut.bias[k],z);return;
#endif
 Sixteen y[Lines];memcpy(y,swiftOut.bias[k],sizeof y);
 for(int i=0;i<PD;i+=4){
  const Sixteen *a=swiftOut.out[k][i],*b=swiftOut.out[k][i+1],*c=swiftOut.out[k][i+2],*d=swiftOut.out[k][i+3];
#pragma GCC unroll 12
  for(int j=0;j<Lines;j++)y[j]+=(g[i]*a[j]+g[i+1]*b[j])+(g[i+2]*c[j]+g[i+3]*d[j]);
 }
 memcpy(z,y,sizeof y);
}
static void prunerDrops(const uint32_t *cols,const uint16_t *rows,int linesLeft,float *z){
#if SWIFT>1
 hidden16(cols,rows,linesLeft,z+Hidden);
#else
 prunerTrunk_hidden(cols,rows,linesLeft,z+Hidden);
#endif
 z[Tucked]=0;prunerHalf(0,z+Hidden,z);
}
static void prunerTucks(float *z){if(!z[Tucked]){z[Tucked]=1;prunerHalf(1,z+Hidden,z+Half);}}
#endif
// Orders n landings' scores best first and returns how many to keep: at most `keep`, stopping early
// once their share of the softmax over legal landings reaches `mass`.
static int prunerKeep(const float *y,int n,int keep,float mass,int *order){
 float top=-INFINITY,sum=0,got=0,p[MAXC];
 for(int i=0;i<n;i++)if(y[i]>top)top=y[i];
 for(int i=0;i<n;i++)sum+=p[i]=expf(y[i]-top);
 int k=0;
 while(k<n&&k<keep&&(k==0||got<mass*sum)){
  int best=0;for(int i=1;i<n;i++)if(p[i]>p[best])best=i;
  order[k++]=best;got+=p[best];p[best]=-1;
 }
 return k;
}
