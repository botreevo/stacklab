// The teacher for distil_zen.c's AVERAGE build when its networks come in two shapes: the plain mean over all of them.
// It joins two copies of teacher_average.c, one a shape, built with -Daverage_load=big_load -Daverage_value=big_value and
// small_load, small_value (tools/mix_teacher.sh). Networks are one argument, separated by spaces; +: before a name means the big shape.
#include <string.h>
#include <assert.h>
void big_load(char *),small_load(char *);float big_value(const void *,int),small_value(const void *,int);
static int bigs,smalls;
void average_load(char *models){
 static char big[4096],small[4096];
 for(char *p=strtok(models," ");p;p=strtok(0," ")){char *to=small;if(!strncmp(p,"+:",2)){to=big;p+=2;bigs++;}else smalls++;assert(strlen(to)+strlen(p)+2<4096);strcat(strcat(to,p)," ");}
 if(bigs)big_load(big);if(smalls)small_load(small);assert(bigs+smalls);
}
float average_value(const void *b,int n){float v=0;if(bigs)v+=bigs*big_value(b,n);if(smalls)v+=smalls*small_value(b,n);return v/(bigs+smalls);}
#if RACE
// With RACE=1 this is instead a player: greedy races from empty by that mean, on race.c's pieces.  mix FIRST LAST "models"
#define ONLYVAL
#define main race_main
#include "../src/race.c"
#undef main
int main(int argc,char **argv){
 assert(argc==4);initTables();average_load(argv[3]);puts(TETRIS_ONLY?"block,race,points,topped,tetrises,lines,pieces,nes":"block,race,points,topped,tetrises,lines,pieces");
 for(int j=atoi(argv[1]);j<=atoi(argv[2]);j++)for(int i=0;i<256;i++){
  Pieces r={47319980+j*256+i};Board b={0};int pieces=0,nes=0;static const int rule[5]={0,40,100,300,1200};
  for(int h=RACE_H;h>0&&!b.finished;h--){
   Board a[MAXC];int n=choices(&b,nextPiece(&r),a),best=0;float top=-INFINITY;pieces++;if(!n){b.finished=1;break;}
   for(int k=0;k<n;k++){float u=.001f*(a[k].score-b.score);if(!a[k].finished&&h>1)u+=average_value(a+k,h-1);if(u>top){top=u;best=k;}}
   nes+=rule[a[best].linesCleared-b.linesCleared];b=a[best];
  }
  printf("%d,%d,%d,%d,%d,%d,%d",j,i,b.score,b.finished,b.tetrises,b.linesCleared,pieces);if(TETRIS_ONLY)printf(",%d",nes);putchar('\n');
 }
}
#endif
