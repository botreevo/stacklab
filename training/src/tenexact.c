/* Exact chances of a perfect ten with two Tetrises to make too, the game's ending in: tenexact MODEL < POSITIONS, each a line of 20 rows from the top, the pieces left with the one in hand, and that piece (0-6), or 7 for none.
   A landing a line: what it adds (column,row from 1 at the left and the bottom), its chance in percent. With one Tetris to make it's build/table10.bin's. The last line of each position says how many boards it took and the seconds.
   With two: every board is tried out, after one rule. If the four lowest rows are full but for one column, that's the only place the first Tetris can go, and no row above fills before the last piece:
   so above them, some column stays empty with every gap beside it a multiple of four cells, as with one to make. Boards of any other kind are just tried. */
#define TENPLAY_MAIN
#include "tenplay.c"
int main(int argc,char**argv){
 assert(argc==2);char*f[]={0,0,argv[1]};setup(3,f);tenSetup();countUpTo(26,50000000);
 for(;;){Board b={0};int left,q;for(int i=0;i<20;i++){int r;if(scanf("%d",&r)!=1)return 0;b.rows[i]=r;}assert(scanf("%d%d",&left,&q)==2);
  Board start={0};for(int y=19;y>=0;y--)for(int x=0;x<10;x++)if(b.rows[y]>>(9-x)&1)flip(&start,y,x);
  countAfresh();struct timespec s,t;clock_gettime(CLOCK_MONOTONIC,&s);
  if(q==7)printf("%.4f\n",100*12.25*tally(&start,left));
  else{Board l[MAXC];int m=choices(&start,q,l);for(int j=0;j<m;j++){if(l[j].finished)continue;double v=100*12.25*tally(l+j,left-1);if(l[j].tetrises)printf("a Tetris");else for(int y=19;y>=0;y--)for(int x=0;x<10;x++)if((l[j].rows[y]&~b.rows[y])>>(9-x)&1)printf("%d,%d ",x+1,20-y);printf(" %.4f\n",v);}}
  clock_gettime(CLOCK_MONOTONIC,&t);printf("%lu boards, %.2f s\n",used,t.tv_sec-s.tv_sec+1e-9*(t.tv_nsec-s.tv_nsec));assert(!over);fflush(stdout);}
}
