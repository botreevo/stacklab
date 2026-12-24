// The searching player of race.c in a game that ends at a number of lines, for goal.c to link with. ADAPT, PRICE, PRUNE and
// PRUNER_NET in the environment set the search, as for race.c. Build it as race.c for an adaptive player.
static int gameEnd;
#define LINES gameEnd
#define main static raceMain // unused
#define AIM
#include "race.c"
#undef value
#undef main
_Static_assert(CAP==340&&PRUNER&&ADAPTIVE,"build with make goal");
void searcherOpen(const char *path){char *args[]={"","0",(char*)path};setup(3,args);pruneSetup();adaptiveSetup();}
static int piecesOf(const Board *b){int cells=10*(gameEnd-b->linesCleared)+60;for(int i=0;i<20;i++)cells-=__builtin_popcount(b->rows[i]);int h=cells/4;return h<1?1:h>CAP?CAP:h;}
void searcherMove(const void *from,int piece,int end,void *to){
 Board b=*(const Board*)from;gameEnd=end;int h=piecesOf(&b);showGame(&b,h);*(Board*)to=adaptive(b,piece,h);
}
/* A search of fixed width that aims to win. A leaf is worth the chance of winning from there: over n, weight[k][n] times the
   chance of n or more Tetrises still to come, with k made on the way. goal.c makes the weights and has the same rule: log
   odds 1.7 (P + bias - need) / S. The chance is averaged over the next pieces and the best reply is the likeliest to win,
   so luck that decides the game counts and luck that doesn't is ignored. Without weights a leaf is worth its points. The
   `wide` best landings are looked at two pieces ahead, or one if `narrow` is 0, with the best `narrow` replies kept. */
enum {Most=36,Made=4};
static const float (*weight)[Most];static float shifted,missBy[CAP+1],biasBy[CAP+1];
void searcherMiss(const float *miss,const float *bias){memcpy(missBy,miss,sizeof missBy);memcpy(biasBy,bias,sizeof biasBy);}
/* With a judge set, it gives the average of w[n] times the chances itself: goal.c's, with its trained correction. */
/* The correction is slow, so a last reply is judged only if it's among the best `judged` without it. 0: all of them. */
static int judging=1,judged=0,atRoot=0;
static float (*judge)(const void*,int,int,const float*,float);
void searcherJudge(float (*f)(const void*,int,int,const float*,float)){judge=f;if(getenv("AT_ROOT"))atRoot=1;if(getenv("JUDGED"))judged=atoi(getenv("JUDGED"));}
static float worth(const Board *b,const Board *from,int h){
 int got=b->score-from->score,lines=gameEnd-b->linesCleared,over=b->finished||lines<=0;float e=over?0:value(*b,h)+shifted;
 if(!weight)return got+e;
 int k=b->tetrises-from->tetrises;const float *w=weight[k<Made?k:Made-1];if(over)return w[0]+3e-7f*got;
 h=h<1?1:h;if(judge&&judging)return judge(b,lines,h,w,e+biasBy[h])+3e-7f*(got+e);
 int most=(lines+3)/4;float sum=w[0],at=e+biasBy[h]+600,c=1.7f/missBy[h];
#pragma omp simd reduction(+:sum)
 for(int n=1;n<Most;n++){
  float x=(at-1200*n)*c;x=x<-12?-12:x>12?12:x;x*=1.44269504f;float f=x-__builtin_floorf(x);int i=(int)__builtin_floorf(x);
  float y=1+f*(.693147180f+f*(.240226507f+f*(.0555041087f+f*(.00961812911f+f*.00133335581f))));union{int i;float f;}u={.i=(i+127)<<23};y*=u.f;y/=1+y;
  sum+=n>most?0:w[n]*y;
 }
 return sum+3e-7f*(got+e);
}
static int widest(const float *u,int n,int keep,int *order){
 if(keep>n)keep=n;
 for(int i=0;i<keep;i++){int best=-1;for(int j=0;j<n;j++){int used=0;for(int k=0;k<i;k++)used|=order[k]==j;if(!used&&(best<0||u[j]>u[best]))best=j;}order[i]=best;}
 return keep;
}
static float outlook(const Board *b,const Board *from,int h,int narrow){ // the average over the next piece of the best reply
 if(b->finished||b->linesCleared>=gameEnd)return worth(b,from,h);
 if(h<1)h=1;
 float z[Scores],sum=0;prunePass(b,h,z);
 for(int q=0;q<7;q++){
  Board a[MAXC];float u[MAXC];int order[MAXC],n=favourites(b,q,z,pruneReplies,massReplies,a);if(!n){Board dead=*b;dead.finished=1;sum+=worth(&dead,from,h);continue;}
  float top=-INFINITY;int some=judge&&judged&&(narrow||n>judged);judging=!some;
  for(int j=0;j<n;j++){u[j]=worth(a+j,from,h-1);if(u[j]>top)top=u[j];}
  judging=1;
  if(some&&!narrow){int k=widest(u,n,judged,order);top=-INFINITY;for(int i=0;i<k;i++){float v=worth(a+order[i],from,h-1);if(v>top)top=v;}}
  if(narrow){int k=widest(u,n,narrow,order);top=-INFINITY;for(int i=0;i<k;i++){float v=outlook(a+order[i],from,h-1,0);if(v>top)top=v;}}
  sum+=top;
 }
 return sum/7;
}
void searcherWin(const void *from,int piece,int end,const float (*w)[Most],int wide,int narrow,void *to){
 Board b=*(const Board*)from,a[MAXC];float u[MAXC];int order[MAXC];gameEnd=end;weight=w;
 int h=piecesOf(&b),n=choices(&b,piece,a);showGame(&b,h);if(!n){b.finished=1;*(Board*)to=b;return;}
 for(int j=0;j<n;j++)u[j]=worth(a+j,&b,h-1);
 int k=widest(u,n,wide,order),best=order[0];
 if(wide>1){float top=-INFINITY;for(int i=0;i<k;i++){float v=outlook(a+order[i],&b,h-1,narrow);if(v>top){top=v;best=order[i];}}}
 *(Board*)to=a[best];
}
/* The adaptive search, aiming to win. It adds up the points on the way and the value of the last board, so that value is the
   chance to win in points, less the points on the way. A point is worth what it adds to the chance from here, but at least
   Least, so that a game that is all but decided takes little time. PRICE keeps its meaning. */
#define Least 1e-5f
static Board start;static float perPoint;
/* A perfect learner of the search's own opinion: every value is instead what a look one piece further says (deeper 1), or two with the best `deeper` replies kept. */
static int deeper;void searcherDeeper(int n){deeper=n;}
static float aimed(Board b,int n){
 if(!weight)return value(b,n);
 if(deeper&&!b.finished&&b.linesCleared<gameEnd){
#if SWIFT
  const Skyline *whose=skyline;skyline=0; // the search is asking about another board
#endif
  float v=outlook(&b,&start,n,deeper>1?deeper:0)/perPoint-(b.score-start.score);
#if SWIFT
  skyline=whose;
#endif
  return v;
 }
 return worth(&b,&start,n)/perPoint-(b.score-start.score);
}
/* AT_ROOT in the environment: the last boards of the search go without the trained correction. Each landing of the piece in hand
   gets the difference it makes to that landing's own chance, whatever the search below finds. That costs next to nothing. */

static void extras(const Board *a,int n,int h,float *extra){
 for(int i=0;i<n;i++){extra[i]=0;if(weight&&atRoot){judging=1;float with=worth(a+i,&start,h);judging=0;extra[i]=(with-worth(a+i,&start,h))/perPoint;}}
}
void searcherAim(const void *from,int piece,int end,const float (*w)[Most],void *to){
 start=*(const Board*)from;gameEnd=end;weight=w;int h=piecesOf(&start);showGame(&start,h);
 judging=!atRoot;shifted=600;float up=worth(&start,&start,h);shifted=-600;perPoint=(up-worth(&start,&start,h))/1200;shifted=0;
 if(perPoint<Least)perPoint=Least;
 *(Board*)to=adaptive(start,piece,h);judging=1;
}
/* For winfit.c: the replies to one piece on one board, as the search might meet them: `steps` pieces after one of the best landings of the
   piece in hand (0: the landings themselves), at most `cap`, those best without a further look. now, one and two: what each is worth by the
   network, by a look one piece further, and by two with the best `narrow` replies kept. */
static int drawn(uint32_t *r,int n){*r=*r*1664525u+1013904223u;return (uint64_t)*r*n>>32;}
int searcherTeach(const void *from,int piece,int end,const float (*w)[Most],int steps,int cap,int narrow,uint32_t *r,void *boards,int *made,float *now,float *one,float *two){
 start=*(const Board*)from;gameEnd=end;weight=w;Board b=start,a[MAXC];float u[MAXC],z[Scores];int order[MAXC],h=piecesOf(&b),n=choices(&b,piece,a);showGame(&b,h);h--;
 for(int s=0;;s++){
  if(!n)return 0;
  for(int j=0;j<n;j++)u[j]=worth(a+j,&start,h);
  if(s==steps)break;
  int k=widest(u,n,s?1:4,order),i=s||drawn(r,5)<2?0:drawn(r,k);b=a[order[i]];if(b.finished||b.linesCleared>=gameEnd||h<2)return 0;
  prunePass(&b,h,z);n=favourites(&b,drawn(r,7),z,pruneReplies,massReplies,a);h--;
 }
 n=widest(u,n,cap,order);
 for(int i=0;i<n;i++){const Board *x=a+order[i];((Board*)boards)[i]=*x;made[i]=x->tetrises-start.tetrises;now[i]=u[order[i]];one[i]=outlook(x,&start,h,0);two[i]=outlook(x,&start,h,narrow);}
 return n;
}
/* Another price of time, and how much of the pruner's favour its replies must hold. */
void searcherSet(float p,float mass){price=p;massReplies=mass;}
/* What that search thought of each landing: its chance to win less the best one's, and how deep it looked. one: the same one piece ahead,
   -1 where either wasn't looked at. */
int searcherRoots(void *boards,float *gap,float *one,int *depth,int *best,float *chance){
 *chance=rooted.score[rooted.best]*perPoint;
 memcpy(boards,rooted.a,rooted.n*sizeof(Board));memcpy(depth,rooted.depth,rooted.n*sizeof *depth);*best=rooted.best;
 for(int i=0;i<rooted.n;i++){gap[i]=(rooted.score[i]-rooted.score[rooted.best])*perPoint;one[i]=rooted.depth[i]&&rooted.depth[rooted.best]?(rooted.one[i]-rooted.one[rooted.best])*perPoint:-1;}
 return rooted.n;
}
