// holelook MODEL < positions : what would a stronger search choose here, and how long would it take? (PLAN.md, "More thinking on boards with holes")
// A line in: race left points rows piece, rows as 60 hex digits. ADAPT, PRICE: the ordinary player, its choice is setting 0.
// A line out, "C": race left holes height piece gap, then for each setting its landing and microseconds, each from an empty memory. gap: points from
// the ordinary choice to its closest rival, two ahead. Then a line for src/playout.c, "P": race left piece and every landing that some setting
// chooses or that is one of the best four within MARGIN points two ahead; a setting's landing is its number there.
static int repliesNow=3;
#define REPLIES repliesNow
#define main race_main
#include "race.c"
#undef main
#if !PRUNER || !ADAPTIVE || !MEMO
#error "build with -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DMEMO=18"
#endif
// price: of the adaptive search, up to three ahead. four: that many of its best three ahead are looked at four ahead, with R replies at the first
// three levels and up to `kept` of the pruner's odds.
static const struct {float price,kept;int replies,four,replies4;float kept4;} settings[]={
#if ROUND2 // what keeping more of the pruner's odds buys by itself
 {0,.8,3},{0,.9,3},{0,.95,3},{0,.98,3},{.0001,.95,3},{.0001,.98,3},{.00003,.98,3},{.0006,.95,3},{.0006,.8,3},{.0005,.8,3},{.0004,.8,3}
#else
 {0,.8,3},{.0001,.8,3},{.00003,.8,3},{.00001,.8,3},{.000003,.8,3},{.00003,.95,3},{.00001,.95,3},{.000003,.95,6},
 {.00001,.8,3,2,2,.8},{.00001,.8,3,4,2,.8},{.00001,.8,3,4,3,.8}
#endif
};
enum {Settings=sizeof settings/sizeof*settings};
static void forget(void){memset(memo,0,sizeof memo);}
static int same(const Board *a,const Board *b){return !memcmp(a->rows,b->rows,sizeof a->rows)&&a->linesCleared==b->linesCleared;}
int main(int argc,char **argv){
 assert(argc==2);loadNetwork(argv[1]);pruneSetup();adaptiveSetup();float usual=price,margin=getenv("MARGIN")?atof(getenv("MARGIN")):60;
 int race,left,piece;char rows[64];
 while(scanf("%d %d %63s %d",&race,&left,rows,&piece)==4){
  Board b={0};assert(strlen(rows)==60);for(int i=0;i<20;i++){unsigned v;assert(sscanf(rows+3*i,"%3x",&v)==1);for(int j=0;j<10;j++)if(v>>(9-j)&1)flip(&b,i,j);}
  Board a[MAXC];float v[MAXC];int n=choices(&b,piece,a);if(!n)continue;
  int pick[Settings];double us[Settings];
  for(int s=0;s<Settings;s++){
   price=settings[s].price?settings[s].price:usual;repliesNow=settings[s].replies;massReplies=settings[s].kept;forget();
   struct timespec t0,t1;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t0);Board c=decide(b,piece,left);
   if(settings[s].four&&!c.finished){
    Board x[4]={c};int k=1;float u[MAXC];repliesNow=3;for(int i=0;i<n;i++)u[i]=a[i].finished||same(a+i,&c)?-INFINITY:(a[i].score-b.score)+ahead(a[i],left-1,1);
    float own=(c.score-b.score)+ahead(c,left-1,1);
    while(k<settings[s].four){int m=0;for(int i=1;i<n;i++)if(u[i]>u[m])m=i;if(!(u[m]>own-margin))break;x[k++]=a[m];u[m]=-INFINITY;}
    if(k>1){repliesNow=settings[s].replies4;massReplies=settings[s].kept4;forget();float top=-INFINITY;
     for(int i=0;i<k;i++){float w=(x[i].score-b.score)+ahead(x[i],left-1,3);if(w>top){top=w;c=x[i];}}}
   }
   clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t1);us[s]=(t1.tv_sec-t0.tv_sec)*1e6+(t1.tv_nsec-t0.tv_nsec)*1e-3;
   pick[s]=-1;for(int i=0;i<n;i++)if(same(a+i,&c)){pick[s]=i;break;}
  }
  if(pick[0]<0)continue;
  repliesNow=3;massReplies=.8;forget();showGame(&b,left);
  int set[MAXC],k=0,at[MAXC];float gap=INFINITY,own=0;for(int i=0;i<n;i++){at[i]=-1;v[i]=a[i].finished?-INFINITY:(a[i].score-b.score)+ahead(a[i],left-1,1);}
  own=v[pick[0]];for(int i=0;i<n;i++)if(!same(a+i,a+pick[0])&&own-v[i]<gap)gap=own-v[i];
  for(int s=0;s<Settings;s++)if(pick[s]>=0&&at[pick[s]]<0){at[pick[s]]=k;set[k++]=pick[s];}
  for(int r=0;r<4;r++){int m=-1;for(int i=0;i<n;i++){int seen=0;for(int j=0;j<k;j++)seen|=same(a+i,a+set[j]);if(!seen&&v[i]>own-margin&&(m<0||v[i]>v[m]))m=i;}if(k>=4||m<0)break;at[m]=k;set[k++]=m;}
  int holes=0;for(int j=0;j<10;j++)holes+=bitLength(b.cols[j])-__builtin_popcount(b.cols[j]);
  printf("C %d %d %d %d %d %.1f",race,left,holes,maxHeight(&b),piece,gap);for(int s=0;s<Settings;s++)printf(" %d %.0f",pick[s]<0?-1:at[pick[s]],us[s]);
  printf("\nP %d %d %d",race,left,piece);
  for(int i=0;i<k;i++){Board *c=a+set[i];printf(" %d %d ",c->score,c->finished);for(int y=0;y<20;y++)printf("%03x",c->rows[y]);}
  putchar('\n');fflush(stdout);
 }
}
