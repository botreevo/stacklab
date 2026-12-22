/* How long would someone last in ordinary endless play, from a few thousand pieces and no harder ones?

   restart JUDGE.so JUDGE.bin PLAYER SEED PIECES REPS   with the player's settings in the environment, as for mode.c
   LEVELS=safe,first,second,... (rising) and LEVEL=height (tallest column) or risk (the judge's log risk of losing on
   the next piece). SHARE (0.4) of the PIECES go to ordinary games from empty boards. Each time the stack climbs from
   safe to the first level counts as a danger, and boards are saved where each level is first reached. The rest are
   dealt from those boards, one level after another, ordinary random pieces throughout: an attempt ends when the stack
   is safe again or reaches the next level (topping out, after the last). Dangers met in ordinary play count as
   attempts too. Then deaths a piece = dangers / ordinary pieces x the chance of each next level in turn.

   A line for each repeat: seed,ordinary pieces,ordinary Tetrises,ordinary deaths,dangers, then attempts,successes for
   each level. tools/restarts.py turns them into lifetimes and errors. */
#define PLAYERS_ONLY
#include "mode.c"
enum {MaxLevels=8,Pool=4096};
static double level[MaxLevels+1];static int levels,byRisk;static void (*risks)(const uint16_t*,double*);
static double danger(const Board *b){
 int h=0;for(int j=0;j<10;j++)if(bitLength(b->cols[j])>h)h=bitLength(b->cols[j]);
 if(!byRisk)return h;
 double x[7],t=0;risks(b->rows,x);for(int q=0;q<7;q++)t+=x[q];return log(t/7);
}
static int levelOf(const Board *b){if(b->finished)return levels+1;double v=danger(b);int k=0;while(k<levels&&v>=level[k+1])k++;return k?k:v<=level[0]?-1:0;} // -1 safe, 0 between
int main(int argc,char **argv){
 assert(argc==7);void *lib=dlopen(argv[1],RTLD_NOW|RTLD_LOCAL);assert(lib);
 void (*open)(const char*)=(void(*)(const char*))dlsym(lib,"judgeOpen");risks=(void(*)(const uint16_t*,double*))dlsym(lib,"judgeRisks");
 open(argv[2]);openPlayer(argv[3]);int seed=atoi(argv[4]),reps=atoi(argv[6]);long most=atol(argv[5]);double ordinaryPart=getenv("SHARE")?atof(getenv("SHARE")):.4;
 byRisk=getenv("LEVEL")&&!strcmp(getenv("LEVEL"),"risk");char text[201];snprintf(text,200,"%s",getenv("LEVELS"));levels=-1;
 for(char *p=strtok(text,",");p;p=strtok(0,",")){level[++levels]=atof(p);assert(levels<MaxLevels&&(!levels||level[levels]>level[levels-1]));}assert(levels>0);
 lapse=getenv("LAPSE")?atof(getenv("LAPSE")):0;const char *m=getenv("MISTAKE");mistake=!m||!strcmp(m,"random")?Random:!strcmp(m,"near")?Near:Lesser;
 static Board pool[MaxLevels+1][Pool];
 for(int rep=0;rep<reps;rep++){
  ENDLESS(rng,(long)seed*100000+rep);slips.state=(uint32_t)(seed*100000+rep)*2654435761u^0x51a95e11u;
  long used=0,n[MaxLevels+1]={0},w[MaxLevels+1]={0},tetrises=0,deaths=0,dangers=0;int kept[MaxLevels+1]={0};Board b={0};int top=0; // the highest level of this danger, 0 when armed
  while(used<most&&(used<ordinaryPart*most||top||kept[1]+kept[2]<2)){
   b=place(b,endlessPiece(&rng));used++;tetrises+=!b.finished&&b.linesCleared==4;b.linesCleared=b.score=b.tetrises=0;int k=levelOf(&b);
   if(k>top){
    if(!top)dangers++,top=1,n[1]++;
    for(;top<k&&top<=levels;top++){w[top]++;if(top<levels)n[top+1]++;}
    top=k;if(k<=levels&&kept[k]<Pool)pool[k][kept[k]++]=b;
   }
   if(k>levels){deaths++;b=(Board){0};top=0;}else if(k<0)top=0;
  }
  if(top)n[top]--; // out of pieces in the middle of one
  long ordinary=used;
  for(int i=1;i<=levels;i++){
   if(!kept[i])continue;
   double until=used+(most-used)/(double)(levels-i+1);int turn=0;
   while(used<most&&(used<until||!w[i])){
    Board c=pool[i][turn++%kept[i]];int k;
    do{c=place(c,endlessPiece(&rng));used++;c.linesCleared=c.score=c.tetrises=0;k=levelOf(&c);}while(k>=0&&k<=i&&used<most);
    if(k>=0&&k<=i)break;
    n[i]++;if(k<0)continue;
    w[i]++;for(int j=i+1;j<k;j++)n[j]++,w[j]++;
    if(k<=levels&&kept[k]<Pool)pool[k][kept[k]++]=c;
   }
  }
  printf("%d,%ld,%ld,%ld,%ld",seed*100000+rep,ordinary,tetrises,deaths,dangers);for(int i=1;i<=levels;i++)printf(",%ld,%ld",n[i],w[i]);puts("");fflush(stdout);
 }
}
