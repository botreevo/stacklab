// How often do networks choose the same move? usage: agree GAMES model [model ...]   build like race, CACHES at least the number of models.
// Each network plays GAMES greedy races of its own, on its own pieces, and at every decision all of them choose. Prints a line a pair: the two
// numbers, and the share of decisions where the resulting boards are the same, in percent. With m: before a name it plays as its mirror image.
#define ONLYVAL
#include "eval.c"
static float one(Board b,int h,int j){Cache c;if(b.finished||!h)return 0;b.horizon=h;Board m=flipped(b);return 1000*network(reflect[j]?&m:&b,j,&c);}
int main(int argc,char **argv){
 assert(argc>3);setup(argc,argv);long same[64][64]={0},all=0;
 for(int who=0;who<count;who++)for(int g=0;g<atoi(argv[1]);g++){
  Pieces r={(uint32_t)mix64(0xa9eeull*4096+who*1024+g)};Board b={0};
  for(int h=PLAY_H;h>0&&!b.finished;h--){
   Board a[MAXC];int n=choices(&b,nextPiece(&r),a),pick[64];if(!n)break;
   for(int j=0;j<count;j++){float top=-INFINITY;for(int i=0;i<n;i++){float v=a[i].score-b.score+one(a[i],h-1,j);if(v>top){top=v;pick[j]=i;}}}
   for(int i=0;i<count;i++)for(int j=0;j<i;j++)same[i][j]+=!memcmp(a[pick[i]].rows,a[pick[j]].rows,sizeof b.rows);
   all++;b=a[pick[who]];
  }
 }
 for(int i=0;i<count;i++)for(int j=0;j<i;j++)printf("%d,%d,%.1f\n",j+1,i+1,100.*same[i][j]/all);
}
