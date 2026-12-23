// landings.h against board.h: the same landings in the same order, tucks as the pruner sees them, and the same boards after them.
#include "board.h"
static int cellDown[28][4],cellRight[28][4];
#include "landings.h"
#include <assert.h>
#include <time.h>
static long seen,tucked;
static void compare(const Board *b,int piece){
 int g[MAXC],r[MAXC],c[MAXC],h[10],G[MAXC],R[MAXC],C[MAXC];Skyline s;int n=placements(b,piece,g,r,c,h),one=placedOneAction;
 skylineOf(b,&s);int m=placementsFrom(&s,piece,G,R,C);assert(n==m&&one==placedOneAction);
 for(int i=0;i<n;i++){
  assert(g[i]==G[i]&&r[i]==R[i]&&c[i]==C[i]);int tuck=0,at=piece*4;while(GRIDS[at]!=g[i])at++;
  for(int k=0;k<4;k++)tuck|=20-(r[i]+CELLS[at*8+2*k])<=h[c[i]+CELLS[at*8+2*k+1]];
  assert(tuck==placedTuck[i]);tucked+=tuck;seen++;
  Board x=after(b,g[i],r[i],c[i]),y;memset(&y,0,sizeof y);afterSwift(b,g[i],r[i],c[i],&y);assert(!memcmp(&x,&y,sizeof x));
 }
}
int main(void){
 initTables();swiftTables();swiftTables();Pieces rng={7};static Board b[2000];static int p[2000];
 FILE *f=fopen("tests/boards.bin","rb");assert(f);for(int i=0;i<2000;i++){assert(fread(b+i,sizeof(Board),1,f)==1&&fread(p+i,sizeof(int),1,f)==1);}fclose(f);
 for(int i=0;i<2000;i++)for(int q=0;q<7;q++)compare(b+i,q);
 for(int i=0;i<40000;i++){ // random rubble, some rows nearly full, up to a height of 15
  Board x={0};int high=16*uniform(&rng);double fill=.3+.65*uniform(&rng);
  for(int y=20-high;y<20;y++){for(int j=0;j<10;j++)if(uniform(&rng)<fill)flip(&x,y,j);if(x.rows[y]==0x3FF)flip(&x,y,(int)(10*uniform(&rng)));}
  compare(&x,(int)(7*uniform(&rng)));
 }
 for(int game=0;game<300;game++){Board x={0};for(int i=0;i<200&&!x.finished;i++){int q=nextPiece(&rng);compare(&x,q);Board a[MAXC];int n=choices(&x,q,a);if(!n)break;x=a[(int)(n*uniform(&rng))];}}
 int g[MAXC],r[MAXC],c[MAXC],h[10];long sum[2]={0};clock_t t0=clock();
 for(int k=0;k<20;k++)for(int i=0;i<2000;i++)for(int q=0;q<7;q++){int n=placements(b+i,q,g,r,c,h);sum[0]+=n+r[n/2];}
 clock_t t1=clock();for(int k=0;k<20;k++)for(int i=0;i<2000;i++){Skyline s;skylineOf(b+i,&s);for(int q=0;q<7;q++){int n=placementsFrom(&s,q,g,r,c);sum[1]+=n+r[n/2];}}
 clock_t t2=clock();assert(sum[0]==sum[1]);
 printf("%ld landings the same, %ld of them tucks. All seven pieces: %.2f us as in board.h, %.2f us here\n",seen,tucked,(t1-t0)*1e6/CLOCKS_PER_SEC/40000,(t2-t1)*1e6/CLOCKS_PER_SEC/40000);
}
