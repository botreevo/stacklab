/* closelook MODEL < positions : the record player's choice at given positions, and what three ahead says of it and of its close rivals (PLAN.md, "Does a look at close calls pay at 1,000 pieces?")
   A line in: race left rows piece, as for src/choices.c. The player is PRUNE, PRICE, HOLES_* and LATER_WORTH, as in race.c, from an empty memory. A rival's gap is how far it's behind in the scores
   the search ended with, so finding rivals costs nothing. The choice and the rivals within MARGIN points, nearest first and nine at most, are then valued three ahead, keeping DEEP of the pruner's odds
   (0: the share the player used on that board, so that what it already looked at three ahead is remembered).
   A line out: race left piece microseconds landings, then for each, the choice first: gap, value three ahead, microseconds since the look began, points, finished, rows. */
#define ROOTED 1
#define main race_main
#include "race.c"
#undef main
#if !PRUNER || !ADAPTIVE || !MEMO || !LATER || !MORE_ON_HOLES
#error "build as tools/closelook.sh does"
#endif
static double now(void){struct timespec t;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t);return t.tv_sec*1e6+t.tv_nsec*1e-3;}
int main(int argc,char **argv){
 assert(argc==2);loadNetwork(argv[1]);pruneSetup();adaptiveSetup();float margin=atof(getenv("MARGIN")),deep=atof(getenv("DEEP")),rate=atof(getenv("LATER_WORTH"));int race,left,piece;char rows[64];
 while(scanf("%d %d %63s %d",&race,&left,rows,&piece)==4){
  Board b={0};assert(strlen(rows)==60);for(int i=0;i<20;i++){unsigned v;assert(sscanf(rows+3*i,"%3x",&v)==1);for(int j=0;j<10;j++)if(v>>(9-j)&1)flip(&b,i,j);}
  memset(memo,0,sizeof memo);int plan=left<PLAN?left:PLAN;laterWorth=(left-plan)*rate;rooted.n=0;
  double t0=now();Board c=decide(b,piece,plan);double t1=now();
  enum {Most=10};int at[Most]={rooted.best},k=1;float gap[Most]={0};
  if(rooted.n&&!c.finished&&plan>1)for(;k<Most;k++){
   int near=-1;for(int i=0;i<rooted.n;i++){int used=rooted.a[i].finished;for(int j=0;j<k;j++)used|=at[j]==i;if(!used&&(near<0||rooted.score[i]>rooted.score[near]))near=i;}
   if(near<0||(gap[k]=rooted.score[rooted.best]-rooted.score[near])>=margin)break;at[k]=near;
  }
  printf("%d %d %d %.0f %d",race,left,piece,t1-t0,k);
  float usual=massReplies;t0=now();if(deep&&deep!=usual){memset(memo,0,sizeof memo);massReplies=deep;}
  for(int i=0;i<k;i++){
   Board a=k>1?rooted.a[at[i]]:c;float v=k>1?(a.score-b.score)+ahead(a,plan-1,2):0;
   printf(" %.1f %.2f %.0f %d %d ",gap[i],v,now()-t0,a.score-b.score,a.finished);for(int y=0;y<20;y++)printf("%03x",a.rows[y]);
  }
  massReplies=usual;putchar('\n');
 }
}
