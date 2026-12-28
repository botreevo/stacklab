/* The exact chance of a perfect ten, by the best play, on boards that may have holes:   tenopen MODEL LIMIT < LINES     A line: pieces to come, then twenty rows from the top. As src/tenspots.c takes them.
   A line each: pieces to come, Tetrises to make, chance x 12.25 in percent (-1: more than LIMIT million boards to try), boards tried. Every landing is tried, those that slide or drop into an opened hole too. Build as src/tenexact.c, up to three Tetrises to make. */
#define TENPLAY_MAIN
#include "tenplay.c"
int main(int argc,char**argv){assert(argc==3);char*f[]={0,0,argv[1]};setup(3,f);tenSetup();countUpTo(26,(uint64_t)(atof(argv[2])*1e6));int n;
 while(scanf("%d",&n)==1){Board b={0};int cells=4*n;for(int y=0;y<20;y++){int r;assert(scanf("%d",&r)==1);for(int x=0;x<10;x++)if(r>>(9-x)&1)flip(&b,y,x),cells++;}
  if(used||over)countAfresh();double v=cells%40||cells>120?-2:tally(&b,n);printf("%d,%d,%.6g,%lu\n",n,cells/40,over?-1:v<0?v:100*12.25*v,used);fflush(stdout);}
 return 0;}
