// lookrace FIRST LAST MODEL : 340-piece races (blocks as race.c) by the record player looking further at its close calls (PLAN.md, "The strongest 340-piece player with time to think")
// Its choice (decide, MORE_ON_HOLES) and up to nine rivals within MARGIN points two ahead are valued three ahead (ahead(..,2), keeping DEEP of the pruner's odds). Rivals more than
// WITHIN behind there are dropped, and the rest valued four ahead (FARTHER). LOOK=a,b,c,d: a rival is worth a, b and c times its gaps two, three and four ahead, plus d; the choice 0.
// The best is played. With c 0 nothing is looked at four ahead. Without LOOK it's the record player. Prints race.c's lines, then close calls, moves changed, landings looked at four ahead, and seconds. TIMES and RACES as race.c.
// CHECK=seed,races plays src/thinkbank.c's races instead, by the record player's own choices, and prints race, pieces left and what would be picked (0: its choice).
#define main race_main
#include "race.c"
#undef main
enum {Most=10};static float margin=120,within=35,deep=.95,farther=.95,line[4],usual;static int looking;static long close_,changed,looked;
static float env(const char *n,float d){return getenv(n)?atof(getenv(n)):d;}
static Board lookFurther(Board b,int piece,int h,Board chosen,int *pick){
 Board a[MAXC],c[Most]={chosen};float v[MAXC],g[3][Most];int n=choices(&b,piece,a),k=1,m=1,best=0;*pick=-1;moreHere=0;massReplies=usual;
 g[0][0]=(chosen.score-b.score)+ahead(chosen,h-1,1);
 for(int i=0;i<n;i++)v[i]=a[i].finished||!memcmp(a[i].rows,chosen.rows,sizeof chosen.rows)?-INFINITY:(a[i].score-b.score)+ahead(a[i],h-1,1);
 while(k<Most&&n){int t=0;for(int i=0;i<n;i++)if(v[i]>v[t])t=i;if(!(v[t]>g[0][0]-margin))break;c[k]=a[t];g[0][k++]=v[t];v[t]=-INFINITY;}
 if(k<2)return chosen;
 memset(memo,0,sizeof memo);massReplies=deep;for(int i=0;i<k;i++)g[1][i]=(c[i].score-b.score)+ahead(c[i],h-1,2);
 for(int i=1;i<k;i++)if(g[1][i]>g[1][0]-within){c[m]=c[i];g[0][m]=g[0][i];g[1][m++]=g[1][i];}
 if(m>1){
  float top=0;if(line[2]!=0){memset(memo,0,sizeof memo);massReplies=farther;}for(int i=0;i<m;i++)g[2][i]=line[2]!=0?(c[i].score-b.score)+ahead(c[i],h-1,3):0;
  for(int i=1;i<m;i++){float w=line[3];for(int d=0;d<3;d++)w+=line[d]*(g[d][i]-g[d][0]);if(w>top){top=w;best=i;}}
  close_++;looked+=m;changed+=best>0;*pick=best;
 }
 memset(memo,0,sizeof memo);massReplies=usual;return c[best];
}
int main(int argc,char **argv){
 assert(argc==4);loadNetwork(argv[3]);pruneSetup();adaptiveSetup();usual=massReplies;margin=env("MARGIN",margin);within=env("WITHIN",within);deep=env("DEEP",deep);farther=env("FARTHER",farther);int pick;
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
  for(;h>0&&!b.finished;h--){
   int piece=nextPiece(&r);Board before=b,chosen=decide(b,piece,h);
   if(looking&&h>1&&!chosen.finished)chosen=lookFurther(b,piece,h,chosen,&pick);
   b=chosen;nes+=rule[b.linesCleared-before.linesCleared];
   if(times){
    fprintf(times,"%d,%d,%d,%d,%d,0,%d,",j,i,h,piece,maxHeight(&before),b.score-before.score);
    for(int y=20-maxHeight(&before);y<20;y++)fprintf(times,"%03x",before.rows[y]);
    fputc('\n',times);
   }
  }
  printf("%d,%d,%d,%d,%d,%d,%d,%d,%ld,%ld,%ld,%.2f\n",j,i,b.score,b.finished,b.tetrises,b.linesCleared,RACE_H-h,nes,close_,changed,looked,(double)(clock()-start)/CLOCKS_PER_SEC);fflush(stdout);
 }
}
