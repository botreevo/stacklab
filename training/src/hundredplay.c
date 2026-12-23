/* The ordinary 100-piece player, paid for every Tetris, on the deals of src/goals.c: game g gets the same pieces in both.
   hundredplay FIRST GAMES LOOK MODEL    LOOK as in goals.c: the best n landings are valued again by the mean over the next piece of
   the best reply. LASTI=1 makes the last piece an I that the player knows of. A line a game: game,tetrises,topped,pieces, then the
   pieces played when it made its 1st, 2nd, ... 10th Tetris (empty if it didn't). */
#define ONLYVAL 1
#include "eval.c"
_Static_assert(TETRIS_ONLY==1&&RACE_H==100,"build with make goals");
static float reply(const Board *b,int n){
 if(!n||b->finished)return 0;
 if(n<=LASTI)return value(*b,n);
 float sum=0;
 for(int q=0;q<7;q++){Board a[MAXC];int m=choices(b,q,a);float top=0;for(int j=0;j<m;j++){float u=a[j].score-b->score+value(a[j],n-1);if(u>top)top=u;}sum+=top;}
 return sum/7;
}
int main(int argc,char **argv){
 assert(argc==5);setup(argc-2,argv+2);int first=atoi(argv[1]),games=atoi(argv[2]),look=atoi(argv[3]);
 printf("game,tetrises,topped,pieces");for(int k=1;k<=10;k++)printf(",t%d",k);putchar('\n');
 for(int g=first;g<first+games;g++){
  Pieces r={mix64(g+0x7e4ull)};Board b={0};int at[10]={0},n=0;
  for(int h=RACE_H;h>0&&!b.finished;h--){
   int p=nextPiece(&r);if(LASTI&&h==1)p=0;
   Board a[MAXC];float u[MAXC];int m=choices(&b,p,a),best=0;if(!m){b.finished=1;break;}
   for(int j=0;j<m;j++){u[j]=a[j].score-b.score+value(a[j],h-1);if(u[j]>u[best])best=j;}
   if(look){
    float top=-INFINITY;int pick=best;
    for(int k=0;k<look&&k<m;k++){int i=0;for(int j=1;j<m;j++)if(u[j]>u[i])i=j;if(u[i]==-INFINITY)break;u[i]=-INFINITY;float v=a[i].score-b.score+reply(a+i,h-1);if(v>top){top=v;pick=i;}}
    best=pick;
   }
   n++;if(a[best].tetrises>b.tetrises)at[b.tetrises]=n;b=a[best];
  }
  printf("%d,%d,%d,%d",g,b.tetrises,b.finished,n);for(int k=0;k<10;k++){putchar(',');if(at[k])printf("%d",at[k]);}putchar('\n');
 }
}
