/* Settings of the search in goals.c and tenplay.c, from the environment. LOOK, an argument there, is how many landings of the piece in
   hand are valued again, each by the mean over the next piece of its best reply.
   REPLIES=m: the best m replies to each next piece are valued again too, by the mean over the piece after that of its best reply.
   MARGIN=x: only landings within x of the best one's log odds are valued again, at either step.
   PRUNE=n,p with PRUNER_NET=file, when built with PRUNER=1: replies are the favourites of a pruning network (pruner.h), at most n for a
   piece and fewer once their share is p. The piece in hand always gets every landing. */
static int replies;static float margin=INFINITY;
#if PRUNER
#include "pruner.h"
static int pruneReplies;static float massReplies=2;
#endif
static void searchSetup(void){
 const char *s;if((s=getenv("REPLIES")))replies=atoi(s);if((s=getenv("MARGIN")))margin=strtof(s,0);
#if PRUNER
 if((s=getenv("PRUNE"))){sscanf(s,"%d,%f",&pruneReplies,&massReplies);assert(prunerLoad(getenv("PRUNER_NET")));}
#else
 assert(!getenv("PRUNE"));
#endif
}
typedef struct {
#if PRUNER
 float z[LANDINGS];
#else
 char none;
#endif
} Favour;
static void favours(const Board *b,int n,Favour *f){ // n pieces to come
#if PRUNER
 if(pruneReplies){int cells=4*n;for(int i=0;i<20;i++)cells+=__builtin_popcount(b->rows[i]);prunerPass(b->cols,b->rows,(cells-60)/10>1?(cells-60)/10:1,f->z);}
#endif
}
static int candidates(const Board *b,int piece,const Favour *f,Board *a){
#if PRUNER
 if(pruneReplies){
  int g[MAXC],r[MAXC],c[MAXC],h[10],o[MAXC];float y[MAXC];int n=placements(b,piece,g,r,c,h);
  for(int j=0;j<n;j++)y[j]=f->z[landing(h,piece,g[j],r[j],c[j])];
  n=prunerKeep(y,n,pruneReplies,massReplies,o);for(int j=0;j<n;j++)a[j]=after(b,g[o[j]],r[o[j]],c[o[j]]);
  return n;
 }
#endif
 return choices(b,piece,a);
}
