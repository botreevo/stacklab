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
static int prunerLoad(const char *path){
 int size[3];FILE *f=fopen(path,"rb");indexLandings();
 if(!f||fread(size,4,3,f)!=3||size[0]!=PH||size[1]!=PR||size[2]!=PD||fread(&pruner,sizeof pruner,1,f)!=1)return 0;
 fclose(f);
 prunerTrunk_setup(pruner.conv[0],pruner.conv[12],pruner.rows[0],pruner.rows[10*PH],pruner.cols[0],pruner.cols[18*PH],
  pruner.d1[0],pruner.d1[PJ],pruner.d2[0],pruner.d2[PD]);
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
