#pragma once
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
static struct {float conv[13][PH],rows[10*PH+1][PR],cols[18*PH+1][PH],d1[PJ+1][PD],d2[PD+1][PD],out[PD+1][LANDINGS];} pruner;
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
 for(int k=0;k<2;k++)for(int j=0;j<LANDINGS/2;j++){((float*)swiftOut.bias[k])[j]=pruner.out[PD][2*j+k];for(int i=0;i<PD;i++)((float*)swiftOut.out[k][i])[j]=pruner.out[i][2*j+k];}
 for(int s=0;s<28;s++){int first=s/4*4;while(GRIDS[first]!=GRIDS[s])first++;slotAt[s]=slotOf[first]*10+leftOf[first];}
}
static __attribute__((noinline)) void prunerHalf(int k,const float *g,float *z){
 Sixteen y[Lines];memcpy(y,swiftOut.bias[k],sizeof y);
 for(int i=0;i<PD;i+=4){
  const Sixteen *a=swiftOut.out[k][i],*b=swiftOut.out[k][i+1],*c=swiftOut.out[k][i+2],*d=swiftOut.out[k][i+3];
#pragma GCC unroll 12
  for(int j=0;j<Lines;j++)y[j]+=(g[i]*a[j]+g[i+1]*b[j])+(g[i+2]*c[j]+g[i+3]*d[j]);
 }
 memcpy(z,y,sizeof y);
}
static void prunerDrops(const uint32_t *cols,const uint16_t *rows,int linesLeft,float *z){
 prunerTrunk_hidden(cols,rows,linesLeft,z+Hidden);z[Tucked]=0;prunerHalf(0,z+Hidden,z);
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
