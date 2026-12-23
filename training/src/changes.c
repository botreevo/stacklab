// changes races NET SEED FIRST LAST : every move of those races, a line each: seed,race,left,piece,board before,board after,over
// changes choose NET < MOVES        : NET's choice at the same boards, only where it differs: the line, then its board after, over
// changes values NET < CHANGES      : the lines again with the values, two pieces ahead, of the two landings by NET at the end
// changes play NET K WITHIN < CHANGES : each of the two landings played on K times with the same pieces, luck out as in headroom.c.
//   The line, then for 0, 3, 10 and WITHIN pieces and each half of the playouts the mean of the first landing less the second, points;
//   then how many of the K end topped out within WITHIN, from each landing
// Where do two networks choose differently, and is it better? tools/changes.py adds it up. Build as headroom.c, any MEMO; ADAPT and PRICE are the player.
#define main race_main
#include "race.c"
#undef main
#if !PRUNER || !ADAPTIVE
#error "build with -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3"
#endif
static float pieceValues(const Board *b,int left,float *f){ // as in headroom.c
 float z[Scores],*scores=0,sum=0;if(b->finished||left<=0){memset(f,0,7*sizeof*f);return 0;}
 if(pruneReplies)prunePass(b,left,scores=z);
 for(int q=0;q<7;q++){Board a[MAXC];float u[MAXC];int o[1];f[q]=ranked(b,q,left-1,a,u,o,1,scores,0)?u[o[0]]:0;sum+=f[q];}
 return sum/7;
}
static Board fromRows(const char *r,int over){Board b={0};for(int y=0;y<20;y++){char h[4]={r[3*y],r[3*y+1],r[3*y+2]};int w=strtoul(h,0,16);for(int x=0;x<10;x++)if(w>>(9-x)&1)flip(&b,y,x);}b.finished=over;return b;}
static void show(const Board *b){for(int y=0;y<20;y++)printf("%03x",b->rows[y]);}
static int cells(const Board *b){int n=0;for(int j=0;j<10;j++)n+=__builtin_popcount(b->cols[j]);return n;}
int main(int argc,char **argv){
 assert(argc>=3);loadNetwork(argv[2]);pruneSetup();adaptiveSetup();
 if(!strcmp(argv[1],"races")){
  assert(argc==6);uint32_t seed=atoi(argv[3]);
  for(int race=atoi(argv[4]);race<=atoi(argv[5]);race++){
   Pieces p={(uint32_t)mix64(((uint64_t)seed<<32)+race+0x51ull)};Board b={0};
   for(int h=RACE_H;h>0&&!b.finished;h--){
    int piece=nextPiece(&p);showGame(&b,h);Board c=adaptive(b,piece,h);
    printf("%u,%d,%d,%d,",seed,race,h,piece);show(&b);putchar(',');show(&c);printf(",%d\n",c.finished);b=c;
   }
  }
  return 0;
 }
 static char line[800];
 while(fgets(line,sizeof line,stdin)){
  line[strcspn(line,"\n")]=0;int seed,race,h,piece,over[2]={0};char r[3][64];
  int n=sscanf(line,"%d,%d,%d,%d,%60[0-9a-f],%60[0-9a-f],%d,%60[0-9a-f],%d",&seed,&race,&h,&piece,r[0],r[1],over,r[2],over+1);
  Board b=fromRows(r[0],0),c[2];showGame(&b,h);
  if(!strcmp(argv[1],"choose")){assert(n==7);Board d=adaptive(b,piece,h);c[0]=fromRows(r[1],0);if(memcmp(c[0].rows,d.rows,sizeof d.rows)){printf("%s,",line);show(&d);printf(",%d\n",d.finished);}continue;}
  assert(n==9);float points[2];for(int i=0;i<2;i++){c[i]=fromRows(r[1+i],over[i]);points[i]=over[i]?0:(cells(&b)+4-cells(c+i))/10==4?1200:0;}
  if(!strcmp(argv[1],"values")){printf("%s",line);for(int i=0;i<2;i++)printf(",%.1f",over[i]?0:points[i]+ahead(c[i],h-1,1));putchar('\n');continue;}
  assert(!strcmp(argv[1],"play")&&argc==5);int K=atoi(argv[3]),within=atoi(argv[4]),mark[4]={0,3,10,within},topped[2]={0};double sum[4][2]={0};
  for(int k=0;k<K;k++)for(int i=0;i<2;i++){
   Pieces q={(uint32_t)mix64(((uint64_t)(seed*4096u+race)<<32)+h*4096u+k+0x1abcull)};Board s=c[i];int left=h-1,at=0;s.score=points[i];float luck=0,f[7];
   for(int t=0;;t++){
    float mean=pieceValues(&s,left,f);int end=s.finished||left<=0||t>=within;
    while(at<4&&(t==mark[at]||end))sum[at++][k&1]+=(i?-1:1)*(s.score-luck+mean);
    if(end){topped[i]+=s.finished;break;}
    int x=nextPiece(&q);luck+=f[x]-mean;showGame(&s,left);s=adaptive(s,x,left);left--;
   }
  }
  printf("%s",line);for(int m=0;m<4;m++)for(int j=0;j<2;j++)printf(",%.1f",sum[m][j]/(K/2));printf(",%d,%d\n",topped[0],topped[1]);
 }
}
