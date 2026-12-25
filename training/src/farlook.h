// A cheaper look ahead: as race.c's ahead, with its own limits at each depth. Included after race.c. far.mass[d], far.keep[d] and far.drop[d] hold for a board with d more pieces to
// look at beyond the next: the share of the pruner's odds kept, how many replies go on, and how many points behind the best reply (by the network) one may be and still go on.
// With one mass, keep REPLIES and no drop it is ahead() exactly. `far.id` parts the remembered values of settings.
static struct {float mass[4],drop[4];int keep[4];uint64_t id;} far={{.95,.95,.95,.95},{1e9,1e9,1e9,1e9},{1,REPLIES,REPLIES,REPLIES},1};
static float lookFar(Board b,int h,int deeper){
 if(b.finished||h<=0)return ENDED(b);
 uint64_t k=(memoKey(&b,h,deeper)^mix64(far.id*4+1))|1;int m=k>>(64-MEMO);if(memo[m].key==k)return memo[m].worth;
 float sum=0,z[Scores],usual=massReplies;massReplies=far.mass[deeper];prunePass(&b,h,z);
#if SWIFT
 Skyline sky;skylineOf(&b,&sky);
#endif
 for(int q=0;q<7;q++){
#if SWIFT
  skyline=&sky;
#endif
  Board a[MAXC];float u[MAXC];int order[MAXC],plan=h<PLAY_H?h:PLAY_H;massReplies=far.mass[deeper];int n=ranked(&b,q,plan-1,a,u,order,deeper?far.keep[deeper]:1,z,0);
#if SWIFT
  skyline=0;
#endif
  if(!n){Board dead=b;dead.finished=1;(void)dead;sum+=LIFE?h>1?-LIFE:0:ENDED(dead);continue;}
  float top=-INFINITY;
  for(int i=0;i<n;i++){float v=u[order[i]];if(deeper){if(i&&v<u[order[0]]-far.drop[deeper])break;Board *c=a+order[i];v=(c->score-b.score)+lookFar(*c,plan-1,deeper-1);}if(v>top)top=v;}
  sum+=top;
 }
 massReplies=usual;sum=PASSED*sum/7;memo[m].key=k;memo[m].worth=sum;return sum;
}
