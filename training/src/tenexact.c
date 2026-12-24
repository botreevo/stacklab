/* Exact chances of a perfect ten with two Tetrises to make too, the game's ending in: tenexact MODEL < POSITIONS, each a line of 20 rows from the top, the pieces left with the one in hand, and that piece (0-6), or 7 for none.
   A landing a line: what it adds (column,row from 1 at the left and the bottom), its chance in percent. With one Tetris to make it's build/table10.bin's. The last line of each position says how many boards it took and the seconds.
   With two: every board is tried out, after one rule. If the four lowest rows are full but for one column, that's the only place the first Tetris can go, and no row above fills before the last piece:
   so above them, some column stays empty with every gap beside it a multiple of four cells, as with one to make. Boards of any other kind are just tried. */
#define TENPLAY_MAIN
#include "tenplay.c"
typedef struct{uint64_t a,b;float v;}Seen;static Seen*seen;static uint64_t seenMask,used;
static int fours(const uint16_t*r){ // four rows, r[0] the lowest
 int all=~(r[0]|r[1]|r[2]|r[3])&1023;
 for(;all;all&=all-1){int w=all&-all,e[4],good=1;for(int i=0;i<4;i++)e[i]=~r[i]&1023&~w;
  while(good&&(e[0]|e[1]|e[2]|e[3])){int s[4]={0},i=0;while(!e[i])i++;s[i]=e[i]&-e[i];for(;;){int same=1;for(i=0;i<4;i++){int t=(s[i]|s[i]<<1|s[i]>>1|(i?s[i-1]:0)|(i<3?s[i+1]:0))&e[i];same&=t==s[i];s[i]=t;}if(same)break;}int c=0;for(i=0;i<4;i++)c+=__builtin_popcount(s[i]),e[i]&=~s[i];if(c&3)good=0;}
  if(good)return 1;}
 return 0;}
static double chanceOf(const Board*b,int n){
 float v;if(tenKnown(b,n,&v))return v;
 int cells=4*n;for(int i=0;i<20;i++)cells+=__builtin_popcount(b->rows[i]);
 if(cells==80){int x=b->rows[19];if(__builtin_popcount(x)==9&&b->rows[18]==x&&b->rows[17]==x&&b->rows[16]==x){uint16_t r[4]={b->rows[15],b->rows[14],b->rows[13],b->rows[12]};if(!fours(r))return 0;}}
 uint64_t a=(uint64_t)n<<60,c=0;for(int i=0;i<6;i++)a|=(uint64_t)b->rows[19-i]<<10*i;for(int i=6;i<12;i++)c|=(uint64_t)b->rows[19-i]<<10*(i-6);
 uint64_t at=tenHash(a^tenHash(c+1))&seenMask;while(seen[at].a){if(seen[at].a==a&&seen[at].b==c)return seen[at].v;at=(at+1)&seenMask;}
 double s=0;for(int q=0;q<7;q++){Board l[MAXC];int m=choices(b,q,l);double top=0;for(int j=0;j<m;j++)if(!l[j].finished){double u=chanceOf(l+j,n-1);if(u>top)top=u;}s+=top;}
 at=tenHash(a^tenHash(c+1))&seenMask;while(seen[at].a)at=(at+1)&seenMask;seen[at]=(Seen){a,c,s/7};assert(++used<seenMask*3/4);return s/7;
}
int main(int argc,char**argv){
 assert(argc==2);char*f[]={0,0,argv[1]};setup(3,f);tenSetup();seenMask=(1ull<<26)-1;
 for(;;){Board b={0};int left,q;for(int i=0;i<20;i++){int r;if(scanf("%d",&r)!=1)return 0;b.rows[i]=r;}assert(scanf("%d%d",&left,&q)==2);
  Board start={0};for(int y=19;y>=0;y--)for(int x=0;x<10;x++)if(b.rows[y]>>(9-x)&1)flip(&start,y,x);
  free(seen);seen=calloc(seenMask+1,sizeof*seen);used=0;struct timespec s,t;clock_gettime(CLOCK_MONOTONIC,&s);
  if(q==7)printf("%.4f\n",100*12.25*chanceOf(&start,left));
  else{Board l[MAXC];int m=choices(&start,q,l);for(int j=0;j<m;j++){if(l[j].finished)continue;double v=100*12.25*chanceOf(l+j,left-1);if(l[j].tetrises)printf("a Tetris");else for(int y=19;y>=0;y--)for(int x=0;x<10;x++)if((l[j].rows[y]&~b.rows[y])>>(9-x)&1)printf("%d,%d ",x+1,20-y);printf(" %.4f\n",v);}}
  clock_gettime(CLOCK_MONOTONIC,&t);printf("%lu boards, %.2f s\n",used,t.tv_sec-s.tv_sec+1e-9*(t.tv_nsec-s.tv_nsec));fflush(stdout);}
}
