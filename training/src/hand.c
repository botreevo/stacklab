/* A player written by hand for Tetrises. Greedy, no lookahead, no network: it keeps a well on the right.
   usage: hand FIRST_BLOCK LAST_BLOCK rules        fixed rules, compared strictly in order
          hand FIRST_BLOCK LAST_BLOCK weights      the weights set by hand below
          hand FIRST_BLOCK LAST_BLOCK FILE         weights from a file, in the order of the features
          hand FIRST_BLOCK LAST_BLOCK -            one player per line of standard input: prints its average Tetrises
   Plays the same races as race.c and prints the same columns. */
#include "board.h"
#include <assert.h>
#include <time.h>
#ifndef RACE_H
#define RACE_H 340
#endif
#if TETRIS_ONLY
#error "hand.c counts Tetrises itself"
#endif
enum {
 Tetris,    // 1 if the move makes one
 Burned,    // lines cleared any other way
 BurnedHigh,// the same lines, times how far the stack stood above 8 rows
 Holes,     // empty cells with something above them, without the well
 HoleRows,  // rows with such a hole
 Cover,     // full cells above the highest hole of each column
 InWell,    // full cells in the right column
 WellShut,  // 1 if any of them hangs over an empty cell
 WellHoles, // those empty cells
 Ready,     // rows full except for the well
 RowTurns,  // changes between full and empty along the rows, without the well
 ColTurns,  // the same up the columns
 Pits,      // columns lower than both neighbours: 1+2+..+depth each
 DeepPits,  // depth of those beyond 2, which only an I fills
 Steps,     // differences in height between neighbours
 Height,    // average height of the nine columns
 High,      // square of how far the highest column is above 8 rows
 Landing,   // height of the piece's middle
 Homeless,  // how many of the six pieces other than I have nowhere to lie flat, without the well
 Slope,     // left three columns above right three of the nine, on average
 Features
};
static const double BY_HAND[Features]={40,-8,4,-8,-12,-1,-4,-20,0,1,-3,-6,-2,-3,-.5,0,-1,-1,0,0}; // the best of the sets tried by hand

static void judge(const Board *was,const Board *b,int grid,int row,double *f){
 int h[10],lines=b->linesCleared-was->linesCleared,tall=maxHeight(was),top=0,sum=0,first=4,last=0;
 for(int i=0;i<Features;i++)f[i]=0;
 f[Tetris]=lines==4;f[Burned]=lines<4?lines:0;f[BurnedHigh]=f[Burned]*(tall>8?tall-8:0);
 unsigned holes=0;
 for(int j=0;j<10;j++){
  unsigned c=b->cols[j],gaps;h[j]=bitLength(c);if(h[j]>top)top=h[j];
  gaps=((1u<<h[j])-1)&~c;
  if(j==9){f[WellHoles]=__builtin_popcount(gaps);f[WellShut]=gaps!=0;break;}
  holes|=gaps;if(gaps){f[Holes]+=__builtin_popcount(gaps);f[Cover]+=__builtin_popcount(c>>bitLength(gaps));}
  f[ColTurns]+=__builtin_popcount(c^(c<<1|1));sum+=h[j]; // the floor counts as full
 }
 f[HoleRows]=__builtin_popcount(holes);f[InWell]=__builtin_popcount(b->cols[9]);
 for(int i=20-top;i<20;i++){
  int r=b->rows[i]|1,w=r|0x400; // walls on both sides, the well's place taken by one
  f[RowTurns]+=__builtin_popcount((w^w>>1)&0x3ff);f[Ready]+=b->rows[i]==0x3fe;
 }
 for(int j=0;j<9;j++){
  int left=j?h[j-1]:99,right=j<8?h[j+1]:99,d=(left<right?left:right)-h[j];
  if(d>0){f[Pits]+=d*(d+1)/2;if(d>2)f[DeepPits]+=d-2;}
  if(j<8)f[Steps]+=abs(h[j]-h[j+1]);
 }
 int home=0;enum {O=1,S=2,Z=4,J=8,L=16,T=32};
 for(int j=0;j<8;j++){
  int d=h[j+1]-h[j],e=j<7?h[j+2]-h[j+1]:99;
  if(d==0)home|=O|J|L;if(d==-1)home|=S|T;if(d==1)home|=Z|T;if(d==2)home|=J;if(d==-2)home|=L;
  if(d==0&&e==0)home|=T;if(d==0&&e==1)home|=S;if(d==-1&&e==0)home|=Z;if(d==1&&e==0)home|=L;if(d==0&&e==-1)home|=J;
 }
 f[Homeless]=6-__builtin_popcount(home);f[Slope]=(h[0]+h[1]+h[2]-h[6]-h[7]-h[8])/3.;
 f[Height]=sum/9.;if(top>8)f[High]=(top-8)*(top-8);
 for(int i=0;i<4;i++)if(grid>>(12-4*i)&15){if(i<first)first=i;last=i;}
 f[Landing]=20-row-(first+last)/2.;
}
// The rules, most important first. Below 0 means the first board is worse.
static double compare(const double *a,const double *b){
 double d;
 if((d=a[Tetris]-b[Tetris]))return d;             // take every Tetris
 int danger=a[High]>=9||b[High]>=9;               // 11 rows or more
 if(danger&&(d=b[High]-a[High]))return d;         // when high, get lower
 if((d=b[Holes]-a[Holes]))return d;               // make no holes, and open old ones
 if((d=b[WellShut]-a[WellShut]))return d;         // keep the well open
 if((d=b[InWell]-a[InWell]))return d;             // and empty
 if((d=b[Burned]-a[Burned]))return d;             // waste no lines
 if((d=b[DeepPits]-a[DeepPits]))return d;         // leave nothing else that needs an I
 if((d=(b[Pits]+b[Steps])-(a[Pits]+a[Steps])))return d; // stay smooth
 return b[Landing]-a[Landing];                    // and low
}
static Board move(const Board *b,int piece,const double *w){
 int g[MAXC],r[MAXC],c[MAXC],h[10],n=placements(b,piece,g,r,c,h),have=0;
 double top=-INFINITY,leader[Features];Board best=*b;best.finished=1;
 for(int k=0;k<n;k++){
  Board a=after(b,g[k],r[k],c[k]);if(a.finished){if(!have)best=a;continue;}
  double f[Features],v=0;judge(b,&a,g[k],r[k],f);
  if(w){for(int i=0;i<Features;i++)v+=w[i]*f[i];if(have&&v<=top)continue;top=v;}
  else{if(have&&compare(f,leader)<=0)continue;memcpy(leader,f,sizeof f);}
  best=a;have=1;
 }
 return best;
}
static Board race(int block,int i,const double *w,int *pieces){
 Pieces p={47319980+block*256+i};Board b={0};int h=0;
 for(;h<RACE_H&&!b.finished;h++)b=move(&b,nextPiece(&p),w);
 *pieces=h;return b;
}
static int readWeights(FILE *in,double *w){for(int i=0;i<Features;i++)if(fscanf(in,"%lf",w+i)!=1)return 0;return 1;}
int main(int argc,char **argv){
 if(argc!=4){fprintf(stderr,"usage: %s first last rules|weights|FILE|-\n",argv[0]);return 2;}
 initTables();int first=atoi(argv[1]),last=atoi(argv[2]),n;double mine[Features];const double *w=mine;
 if(!strcmp(argv[3],"-")){
  while(readWeights(stdin,mine)){
   long t=0;for(int j=first;j<=last;j++)for(int i=0;i<256;i++)t+=race(j,i,mine,&n).tetrises;
   printf("%.5f\n",t/256./(last-first+1));fflush(stdout);
  }
  return 0;
 }
 if(!strcmp(argv[3],"rules"))w=0;else if(!strcmp(argv[3],"weights"))w=BY_HAND;
 else{FILE *in=fopen(argv[3],"r");assert(in&&readWeights(in,mine));fclose(in);}
 long moves=0;clock_t start=clock();
 puts("block,race,points,topped,tetrises,lines,pieces");
 for(int j=first;j<=last;j++)for(int i=0;i<256;i++){
  Board b=race(j,i,w,&n);moves+=n;
  printf("%d,%d,%d,%d,%d,%d,%d\n",j,i,b.score,b.finished,b.tetrises,b.linesCleared,n);
 }
 fprintf(stderr,"%.2f us/move, %ld moves\n",1e6*(clock()-start)/CLOCKS_PER_SEC/moves,moves);
}
