// The searching player of race.c in a game that ends at a number of lines, for goal.c to link with. ADAPT, PRICE, PRUNE and
// PRUNER_NET in the environment set the search, as for race.c. Build it as race.c for an adaptive player.
static int gameEnd;
#define LINES gameEnd
#define main raceMain
#include "race.c"
#undef main
_Static_assert(CAP==340&&PRUNER&&ADAPTIVE,"build with make goal");
void searcherOpen(const char *path){char *args[]={"","0",(char*)path};setup(3,args);pruneSetup();adaptiveSetup();}
static int piecesOf(const Board *b){int cells=10*(gameEnd-b->linesCleared)+60;for(int i=0;i<20;i++)cells-=__builtin_popcount(b->rows[i]);int h=cells/4;return h<1?1:h>CAP?CAP:h;}
void searcherMove(const void *from,int piece,int end,void *to){
 Board b=*(const Board*)from;gameEnd=end;int h=piecesOf(&b);showGame(&b,h);*(Board*)to=adaptive(b,piece,h);
}
/* A search of fixed width that aims to win. Its leaves are worth the average chance of reaching each of `needs` from there,
   by the rule of goal.c: log odds 1.7 (P + bias - need) / S, with bias and S by the clock. The chance is averaged over the
   next pieces and the best reply is the likeliest to win, so luck that decides the game counts and luck that doesn't is
   ignored. Without needs a leaf is worth its points. The `wide` best landings are looked at two pieces ahead, or one if
   `narrow` is 0, with the best `narrow` replies to the first piece kept. */
static const int *needs;static int needCount;static float missBy[CAP+1],biasBy[CAP+1];
void searcherMiss(const float *miss,const float *bias){memcpy(missBy,miss,sizeof missBy);memcpy(biasBy,bias,sizeof biasBy);}
static float worth(const Board *b,int from,int h){
 int got=b->score-from,lines=gameEnd-b->linesCleared,over=b->finished||lines<=0;float e=over?0:value(*b,h);
 if(!needCount)return got+e;
 float sum=0;
 if(over){for(int i=0;i<needCount;i++)sum+=needs[i]<=got;return sum/needCount+3e-7f*got;}
 h=h<1?1:h;float most=got+1200*((lines+3)/4),at=got+e+biasBy[h],k=1.7f/missBy[h];
#pragma omp simd reduction(+:sum)
 for(int i=0;i<needCount;i++){
  float x=(at-needs[i])*k;x=x<-12?-12:x>12?12:x;x*=1.44269504f;float f=x-__builtin_floorf(x);int n=(int)__builtin_floorf(x);
  float y=1+f*(.693147180f+f*(.240226507f+f*(.0555041087f+f*(.00961812911f+f*.00133335581f))));union{int i;float f;}u={.i=(n+127)<<23};y*=u.f;y/=1+y;
  sum+=needs[i]<=got?1:needs[i]>most?0:y;
 }
 return sum/needCount+3e-7f*(got+e);
}
static int widest(const float *u,int n,int keep,int *order){
 if(keep>n)keep=n;
 for(int i=0;i<keep;i++){int best=-1;for(int j=0;j<n;j++){int used=0;for(int k=0;k<i;k++)used|=order[k]==j;if(!used&&(best<0||u[j]>u[best]))best=j;}order[i]=best;}
 return keep;
}
static float outlook(const Board *b,int from,int h,int narrow){ // the average over the next piece of the best reply
 if(b->finished||b->linesCleared>=gameEnd)return worth(b,from,h);
 if(h<1)h=1;
 float z[Scores],sum=0;prunePass(b,h,z);
 for(int q=0;q<7;q++){
  Board a[MAXC];float u[MAXC];int order[MAXC],n=favourites(b,q,z,pruneReplies,massReplies,a);if(!n){Board dead=*b;dead.finished=1;sum+=worth(&dead,from,h);continue;}
  float top=-INFINITY;for(int j=0;j<n;j++){u[j]=worth(a+j,from,h-1);if(u[j]>top)top=u[j];}
  if(narrow){int k=widest(u,n,narrow,order);top=-INFINITY;for(int i=0;i<k;i++){float v=outlook(a+order[i],from,h-1,0);if(v>top)top=v;}}
  sum+=top;
 }
 return sum/7;
}
void searcherWin(const void *from,int piece,int end,const int *need,int count,int wide,int narrow,void *to){
 Board b=*(const Board*)from,a[MAXC];float u[MAXC];int order[MAXC];gameEnd=end;needs=need;needCount=count;
 int h=piecesOf(&b),n=choices(&b,piece,a);showGame(&b,h);if(!n){b.finished=1;*(Board*)to=b;return;}
 for(int j=0;j<n;j++)u[j]=worth(a+j,b.score,h-1);
 int k=widest(u,n,wide,order),best=order[0];
 if(wide>1){float top=-INFINITY;for(int i=0;i<k;i++){float v=outlook(a+order[i],b.score,h-1,narrow);if(v>top){top=v;best=order[i];}}}
 *(Board*)to=a[best];
}
