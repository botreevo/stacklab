// searchrecord SEED SECONDS model : positions from search play, each root candidate valued at several depths.
// One line a candidate: game,left,height,holes,piece,cand,gain,v0,v1,e1,p1,v2,e2,p2,ref  (values include the points of the placement)
// THIRD=1: ref is three pieces ahead at the search's own settings (3 replies, 80%) for the best 6 two ahead, and nan for the others,
// followed by its own e3,p3. tools/adaptive3.py adds the third level to a table from it.
// NOPRUNER=1: no pruning network, every reply valued. LOOKED is how many of them are looked into further, by their values (3).
#ifndef NOPRUNER
#define NOPRUNER 0
#endif
#ifndef LOOKED
#define LOOKED 3
#endif
#ifndef THIRD
#define THIRD 0
#endif
static int repliesNow;
#define REPLIES repliesNow
#define SEARCH 1
#define PRUNER 1
#define main race_main
#include "race.c"
#undef main
static float deep(Board *c,const Board *b,int h,int replies,float mass,int depth,long *e,long *p){
 pruneReplies=NOPRUNER?0:99;massReplies=mass;repliesNow=replies;long e0=networkCalls,p0=passes;
 float v=(c->score-b->score)+ahead(*c,h-1,depth);*e=networkCalls-e0;*p=passes-p0;return v;
}
int main(int argc,char **argv){
 assert(argc==4);loadNetwork(argv[3]);assert(NOPRUNER||prunerLoad(getenv("PRUNER_NET")));
 Pieces r={(uint32_t)atoll(argv[1])};time_t end=time(0)+atoi(argv[2]);
 for(int game=0;time(0)<end;game++){
  Board b={0};int skip=nextPiece(&r);
  for(int h=RACE_H;h>0&&!b.finished&&time(0)<end;h--){
   int piece=nextPiece(&r);Board a[MAXC];float u[MAXC];int o[MAXC];
   int n=ranked(&b,piece,h-1,a,u,o,64,0,1);if(!n)break;
   if((h+skip)%9){ // play on with a cheap search
    int k=n<3?n:3,best=0;float top=-INFINITY;long e,p;
    for(int i=0;i<k;i++){float v=deep(a+o[i],&b,h,0,.8f,0,&e,&p);if(v>top){top=v;best=o[i];}}
    b=a[best];continue;
   }
   int hi=maxHeight(&b),holes=0;for(int j=0;j<10;j++)holes+=bitLength(b.cols[j])-__builtin_popcount(b.cols[j]);
   float v1[64],v2[64],ref[64];long e1[64],p1[64],e2[64],p2[64],e3[64]={0},p3[64]={0},e,p;int best=0;
   for(int i=0;i<n;i++)v1[i]=deep(a+o[i],&b,h,0,.8f,0,e1+i,p1+i);
   for(int i=0;i<n;i++){
    int rank=0;for(int j=0;j<n;j++)rank+=v1[j]>v1[i];
    if(i<12||rank<8){v2[i]=deep(a+o[i],&b,h,LOOKED,.8f,1,e2+i,p2+i);ref[i]=THIRD?NAN:deep(a+o[i],&b,h,6,.99f,1,&e,&p);}
    else{v2[i]=ref[i]=NAN;e2[i]=p2[i]=0;}
   }
   for(int i=0;i<n;i++){
    if(THIRD){int rank=0;for(int j=0;j<n;j++)rank+=v2[j]>v2[i];if(v2[i]==v2[i]&&rank<6)ref[i]=deep(a+o[i],&b,h,LOOKED,.8f,2,e3+i,p3+i);}
    if(!(ref[i]<=ref[best]))if(ref[i]==ref[i])best=i;
    printf("%d,%d,%d,%d,%d,%d,%d,%.1f,%.1f,%ld,%ld,%.1f,%ld,%ld,%.1f",game,h,hi,holes,piece,i,a[o[i]].score-b.score,u[o[i]],v1[i],e1[i],p1[i],v2[i],e2[i],p2[i],ref[i]);
    if(THIRD)printf(",%ld,%ld",e3[i],p3[i]);
    puts("");
   }
   b=a[o[best]];
  }
 }
}
