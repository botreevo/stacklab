// lookrace FIRST LAST MODEL : 340-piece races (blocks as race.c) by the record player looking further at its close calls (PLAN.md, "The strongest 340-piece player with time to think")
// Its choice (decide, MORE_ON_HOLES) and up to nine rivals within MARGIN points two ahead are valued three ahead (ahead(..,2), keeping DEEP of the pruner's odds). Rivals more than
// WITHIN behind there are dropped, and the rest valued four ahead (FARTHER). LOOK=a,b,c,d: a rival is worth a, b and c times its gaps two, three and four ahead, plus d; the choice 0.
// TOP=n: only the n best landings by the network alone can be rivals, as in the 10,000-piece player's search (0: all).
// FIRST=points (needs TOP and LOOK=0,1,0,0): landings more than this behind the best by the network alone aren't searched, and a landing with no rival left is played at once.
// Not where the best stands to lose SAFE (.8) Tetrises or more, its forecast risk of death times those still to come: there all TOP are searched.
// The best is played. With c 0 nothing is looked at four ahead. Without LOOK it's the record player. Prints race.c's lines, then close calls, moves changed, landings looked at four ahead, and seconds. TIMES and RACES as race.c.
// Built with ROOTED=1, CHEAP, FIRST and SECOND make it the cheap look's player instead (src/farlook.h).
// CHECK=seed,races plays src/thinkbank.c's races instead, by the record player's own choices, and prints race, pieces left and what would be picked (0: its choice).
#define main race_main
#include "race.c"
#undef main
#if ROOTED
#include "farlook.h"
#endif
#if ADAPTIVE
#define SETUP adaptiveSetup();
#else
#define SETUP
#endif
#if !MORE_ON_HOLES
static int moreHere;
#endif
static void forgetIf(int changed){
#if MEMO
 if(changed)memset(memo,0,sizeof memo);
#endif
 (void)changed;} // what is remembered holds for one share of the odds
enum {Most=10};static int top;static float margin=120,within=35,deep=.95,farther=.95,line[4],usual;static int looking;static long close_,changed,looked;
static float env(const char *n,float d){return getenv(n)?atof(getenv(n)):d;}
static Board lookFurther(Board b,int piece,int h,Board chosen,int *pick){
 Board a[MAXC],c[Most]={chosen};float v[MAXC],g[3][Most];int n=choices(&b,piece,a),k=1,m=1,best=0;*pick=-1;moreHere=0;massReplies=usual;
 g[0][0]=(chosen.score-b.score)+ahead(chosen,h-1,1);
 float floor_=-INFINITY,own[MAXC];if(top){for(int i=0;i<n;i++)own[i]=a[i].finished?-INFINITY:(a[i].score-b.score)+value(a[i],h-1); // only the TOP best without looking ahead
  for(int j=0;j<n;j++){int above=0;for(int i=0;i<n;i++)above+=own[i]>own[j]||(own[i]==own[j]&&i<j);if(above==top-1)floor_=own[j];}}
 for(int i=0;i<n;i++)v[i]=(top&&own[i]<floor_)||a[i].finished||!memcmp(a[i].rows,chosen.rows,sizeof chosen.rows)?-INFINITY:(a[i].score-b.score)+ahead(a[i],h-1,1);
 while(k<Most&&n){int t=0;for(int i=0;i<n;i++)if(v[i]>v[t])t=i;if(!(v[t]>g[0][0]-margin))break;c[k]=a[t];g[0][k++]=v[t];v[t]=-INFINITY;}
 if(k<2)return chosen;
 forgetIf(MORE_ON_HOLES||deep!=usual);massReplies=deep;for(int i=0;i<k;i++)g[1][i]=(c[i].score-b.score)+ahead(c[i],h-1,2);
 for(int i=1;i<k;i++)if(g[1][i]>g[1][0]-within){c[m]=c[i];g[0][m]=g[0][i];g[1][m++]=g[1][i];}
 if(m>1){
  float high=0;if(line[2]!=0){forgetIf(MORE_ON_HOLES||farther!=deep);massReplies=farther;}for(int i=0;i<m;i++)g[2][i]=line[2]!=0?(c[i].score-b.score)+ahead(c[i],h-1,3):0;
  for(int i=1;i<m;i++){float w=line[3];for(int d=0;d<3;d++)w+=line[d]*(g[d][i]-g[d][0]);if(w>high){high=w;best=i;}}
  close_++;looked+=m;changed+=best>0;*pick=best;
 }
 forgetIf(MORE_ON_HOLES||farther!=usual||deep!=usual);massReplies=usual;return c[best];
}
static float first,safe=.8; // the 10,000-piece player at a price: search only what is close, and look three ahead only where that is close
#pragma push_macro("price") // dialvalue.h renames it for the search, and this is its own
#undef price
static float stands(Board b,int n){ // Tetrises this landing stands to lose by the network's own forecast
#if DIALRACE
 if(n>0){float risk;turnTo(n);b.horizon=1;bothAt(0,&b,&s.target,&slow,&risk);return at[n].price*exp(risk)/1200;}
#endif
 return INFINITY;
}
#pragma pop_macro("price")
#ifndef NEAR // how deep closeOnly searches before it asks what is close: 1 is two pieces ahead, 0 one, for faster players. Close calls go one further
#define NEAR 1
#endif
static Board closeOnly(Board b,int piece,int h){
 Board a[MAXC],c[Most];float v[MAXC],g[Most];int n=choices(&b,piece,a),k=0,best=0,rivals=0;showGame(&b,h);moreHere=0;massReplies=usual;
 for(int i=0;i<n;i++)v[i]=a[i].finished?-INFINITY:(a[i].score-b.score)+value(a[i],h-1);
 for(float high=0,only=first;k<top&&n;){int t=0;for(int i=1;i<n;i++)if(v[i]>v[t])t=i;if(v[t]==-INFINITY||(k&&v[t]<high-only))break;if(!k){high=v[t];if(stands(a[t],h-1)>=safe)only=INFINITY;}c[k++]=a[t];v[t]=-INFINITY;}
 if(!k){b.finished=1;return b;}if(k==1)return c[0];
 for(int i=0;i<k;i++){g[i]=(c[i].score-b.score)+ahead(c[i],h-1,NEAR);if(g[i]>g[best])best=i;}
 for(int i=0;i<k;i++)rivals+=i!=best&&g[i]>g[best]-margin;if(!rivals)return c[best];
 float high=-INFINITY;int far=best,limit=best;close_++;forgetIf(MORE_ON_HOLES||deep!=usual);massReplies=deep;
 for(int j=-1;j<k;j++){int i=j<0?best:j;if((j>=0&&i==best)||!(g[i]>=g[limit]-margin))continue;float w=(c[i].score-b.score)+ahead(c[i],h-1,NEAR+1);looked++;if(w>high){high=w;far=i;}}
 changed+=far!=best;forgetIf(MORE_ON_HOLES||deep!=usual);massReplies=usual;return c[far];
}
int main(int argc,char **argv){
 assert(argc==4);loadNetwork(argv[3]);pruneSetup();SETUP usual=massReplies;margin=env("MARGIN",margin);within=env("WITHIN",within);deep=env("DEEP",deep);farther=env("FARTHER",farther);top=env("TOP",0);first=getenv("CHEAP")?0:env("FIRST",0);safe=env("SAFE",safe);assert(!first||(top&&top<Most));int pick;
#if ROOTED
 cheapSetup();assert(!cheap.on||!getenv("LOOK"));
#else
 assert(!getenv("CHEAP"));
#endif
 if(getenv("LOOK")){assert(sscanf(getenv("LOOK"),"%f,%f,%f,%f",line,line+1,line+2,line+3)==4);looking=1;}
 if(getenv("CHECK")){
  int seed,races;assert(looking&&sscanf(getenv("CHECK"),"%d,%d",&seed,&races)==2);
  for(int race=0;race<races;race++){Pieces p={(uint32_t)mix64(((uint64_t)(uint32_t)seed<<32)+race+0x7b1ull)};Board b={0};
   for(int h=RACE_H;h>1&&!b.finished;h--){int piece=nextPiece(&p);Board chosen=decide(b,piece,h);if(!chosen.finished){lookFurther(b,piece,h,chosen,&pick);if(pick>=0)printf("%d,%d,%d\n",race,h,pick);}b=chosen;}}
  return 0;
 }
 FILE *times=getenv("TIMES")?fopen(getenv("TIMES"),"w"):0;if(times)fprintf(times,"block,race,left,piece,height,us,points,rows\n");
 int from=0,to=255;if(getenv("RACES"))assert(sscanf(getenv("RACES"),"%d-%d",&from,&to)==2&&from>=0&&to<256);
 printf("block,race,points,topped,tetrises,lines,pieces,nes,close,changed,looked,seconds\n");
 for(int j=atoi(argv[1]);j<=atoi(argv[2]);j++)for(int i=from;i<=to;i++){
  Pieces r={47319980+j*256+i};Board b={0};int h=RACE_H,nes=0;static const int rule[5]={0,40,100,300,1200};clock_t start=clock();close_=changed=looked=0;
#if ROOTED
  long was[3]={farCalls,farChanged,farLooked[1]};
#endif
  for(;h>0&&!b.finished;h--){
   int piece=nextPiece(&r);Board before=b,chosen=looking&&first&&h>1?closeOnly(b,piece,h):
#if ROOTED
   decideCheap(b,piece,h);
#else
   decide(b,piece,h);
#endif
   if(looking&&!first&&h>1&&!chosen.finished)chosen=lookFurther(b,piece,h,chosen,&pick);
   b=chosen;nes+=rule[b.linesCleared-before.linesCleared];
   if(times){
    fprintf(times,"%d,%d,%d,%d,%d,0,%d,",j,i,h,piece,maxHeight(&before),b.score-before.score);
    for(int y=20-maxHeight(&before);y<20;y++)fprintf(times,"%03x",before.rows[y]);
    fputc('\n',times);
   }
  }
#if ROOTED
  if(cheap.on){close_=farCalls-was[0];changed=farChanged-was[1];looked=farLooked[1]-was[2];}
#endif
  printf("%d,%d,%d,%d,%d,%d,%d,%d,%ld,%ld,%ld,%.2f\n",j,i,b.score,b.finished,b.tetrises,b.linesCleared,RACE_H-h,nes,close_,changed,looked,(double)(clock()-start)/CLOCKS_PER_SEC);fflush(stdout);
 }
}
