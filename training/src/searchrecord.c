// searchrecord SEED SECONDS model : positions from search play, each root candidate valued at several depths.
// One line a candidate: game,left,height,holes,piece,cand,gain,v0,v1,e1,p1,v2,e2,p2,ref  (values include the points of the placement)
static int repliesNow;
#define REPLIES repliesNow
#define SEARCH 1
#define PRUNER 1
#define main race_main
#include "race.c"
#undef main
static float deep(Board *c,const Board *b,int h,int replies,float mass,long *e,long *p){
 pruneReplies=99;massReplies=mass;repliesNow=replies;long e0=evaluations,p0=passes;
 float v=(c->score-b->score)+ahead(*c,h-1,replies>0);*e=evaluations-e0;*p=passes-p0;return v;
}
int main(int argc,char **argv){
 assert(argc==4);initTables();assert(gen_load(argv[3]));fastSetup();assert(prunerLoad(getenv("PRUNER_NET")));
 Pieces r={(uint32_t)atoll(argv[1])};time_t end=time(0)+atoi(argv[2]);
 for(int game=0;time(0)<end;game++){
  Board b={0};int skip=nextPiece(&r);
  for(int h=RACE_H;h>0&&!b.finished&&time(0)<end;h--){
   int piece=nextPiece(&r);Board a[MAXC];float u[MAXC];int o[MAXC];
   int n=ranked(&b,piece,h-1,a,u,o,64,0,1);if(!n)break;
   if((h+skip)%9){ // play on with a cheap search
    int k=n<3?n:3,best=0;float top=-INFINITY;long e,p;
    for(int i=0;i<k;i++){float v=deep(a+o[i],&b,h,0,.8f,&e,&p);if(v>top){top=v;best=o[i];}}
    b=a[best];continue;
   }
   int hi=maxHeight(&b),holes=0;for(int j=0;j<10;j++)holes+=bitLength(b.cols[j])-__builtin_popcount(b.cols[j]);
   float v1[64],v2[64],ref[64];long e1[64],p1[64],e2[64],p2[64],e,p;int best=0;
   for(int i=0;i<n;i++)v1[i]=deep(a+o[i],&b,h,0,.8f,e1+i,p1+i);
   for(int i=0;i<n;i++){
    int rank=0;for(int j=0;j<n;j++)rank+=v1[j]>v1[i];
    if(i<12||rank<8){v2[i]=deep(a+o[i],&b,h,3,.8f,e2+i,p2+i);ref[i]=deep(a+o[i],&b,h,6,.99f,&e,&p);}
    else{v2[i]=ref[i]=NAN;e2[i]=p2[i]=0;}
    if(!(ref[i]<=ref[best]))if(ref[i]==ref[i])best=i;
    printf("%d,%d,%d,%d,%d,%d,%d,%.1f,%.1f,%ld,%ld,%.1f,%ld,%ld,%.1f\n",game,h,hi,holes,piece,i,a[o[i]].score-b.score,u[o[i]],v1[i],e1[i],p1[i],v2[i],e2[i],p2[i],ref[i]);
   }
   b=a[o[best]];
  }
 }
}
