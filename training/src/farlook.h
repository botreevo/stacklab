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
// The cheap look as a player (ROOTED=1). The record player searches. Rivals of its choice within `gate` points by its own search get a first, very cheap look, as does the choice; those
// within `cut` by that get the second. One is worth a times its gap by the search, b by the first look, c by the second, plus d; the best is played, the choice being worth 0.
// CHEAP="gate cut a b c d", FIRST and SECOND: "depth mass0..3 keep1..3 drop1..3". Each keeps its own remembered values.
static struct {int on,depth[2];float gate,cut,line[4];__typeof__(far) shape[2];} cheap;static long farCalls,farChanged,farLooked[2];
static void cheapSetup(void){if(!getenv("CHEAP"))return;assert(sscanf(getenv("CHEAP"),"%f %f %f %f %f %f",&cheap.gate,&cheap.cut,cheap.line,cheap.line+1,cheap.line+2,cheap.line+3)==6);
 for(int w=0;w<2;w++){__typeof__(far) *f=cheap.shape+w;f->id=w+1;assert(sscanf(getenv(w?"SECOND":"FIRST"),"%d %f %f %f %f %d %d %d %f %f %f",cheap.depth+w,f->mass,f->mass+1,f->mass+2,f->mass+3,f->keep+1,f->keep+2,f->keep+3,f->drop+1,f->drop+2,f->drop+3)==11);}
 cheap.on=1;}
static float cheapValue(Board b,Board c,int h,int w){far=cheap.shape[w];farLooked[w]++;return (c.score-b.score)+lookFar(c,h-1,cheap.depth[w]);}
static Board decideCheap(Board b,int piece,int h){
 Board chosen=decide(b,piece,h);if(!cheap.on||chosen.finished||h<2)return chosen;
 int n=rooted.n,mine=rooted.best,best=mine,k=0,m=0,who[MAXC];float gap[MAXC],top=0;
 for(int i=0;i<n;i++)if(i!=mine&&!rooted.a[i].finished&&rooted.score[i]>rooted.score[mine]-cheap.gate)who[k++]=i;
 if(!k)return chosen;
 float base=cheapValue(b,chosen,h,0);for(int j=0;j<k;j++){float g=cheapValue(b,rooted.a[who[j]],h,0)-base;if(g>-cheap.cut){who[m]=who[j];gap[m++]=g;}}
 if(!m)return chosen;
 farCalls++;base=cheapValue(b,chosen,h,1);
 for(int j=0;j<m;j++){int i=who[j];float w=cheap.line[0]*(rooted.score[i]-rooted.score[mine])+cheap.line[1]*gap[j]+cheap.line[2]*(cheapValue(b,rooted.a[i],h,1)-base)+cheap.line[3];if(w>top){top=w;best=i;}}
 farChanged+=best!=mine;return rooted.a[best];
}
