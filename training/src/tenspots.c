/* Boards for src/tentime.c's FROM:   tenspots MODEL FIRST OUT < LINES     A line: pieces to come, then twenty rows from the top as numbers, the leftmost cell worth 512. Built as src/tentime.c.
   BANK=1: OUT is a bank for src/tentime.c's scores and judge instead, with a piece drawn evenly for each.
   Each is turned so that its lower edge column is on the right, where the player keeps its empty one; level, the way round MODEL gives more. pos is FIRST and up: with EACH=1 and SEED every board has pieces of its own. */
#define TENPLAY_MAIN
#include "tenplay.c"
int main(int argc,char**argv){
 assert(argc==4);char*mine[3]={argv[0],argv[0],argv[1]};setup(3,mine);struct{int32_t pos,landing,n;Board b;}s;memset(&s,0,sizeof s);s.pos=atoi(argv[2]);FILE*o=fopen(argv[3],"wb");assert(o);int n,k=0;
 while(scanf("%d",&n)==1){Board b={0};int cells=4*n;for(int y=0;y<20;y++){int r;assert(scanf("%d",&r)==1);b.rows[y]=r;for(int x=0;x<10;x++)if(r>>(9-x)&1)b.cols[x]|=1u<<(19-y),cells++;}
  assert(cells%40==0&&cells<=400);b.tetrises=10-cells/40;Board f=flipped(b);int l=0,r=0;for(int y=19;y>=0;y--){if(b.rows[y]>>9&1)l=20-y;if(b.rows[y]&1)r=20-y;}
  s.b=l<r||(l==r&&value(f,n)>value(b,n))?f:b;s.n=n;if(getenv("BANK")){struct{int h,p;float v,take;Board b;}t={n,(int)(mix64(s.pos+0xba9cull)%7),1,1,s.b};assert(fwrite(&t,sizeof t,1,o)==1);}else assert(fwrite(&s,sizeof s,1,o)==1);s.pos++;k++;}
 fprintf(stderr,"%d boards\n",k);return fclose(o);}
