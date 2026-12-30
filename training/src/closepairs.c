/* Close calls of the endless player, played out for real: PLAN.md, "Close calls played out for real, and boards the network rarely meets".

   closepairs find MODEL SEED KIND PAIRS    pairs from the network's own endless games, a line each:
        kind, seed.number, rows before, piece, Tetris at once (0 or 1) and rows for the landing search likes best, the same for the next, the gap between them
        by search in Tetrises (points less price x risk, over 1200), log risk of the better, height
        KIND plain: play as it falls, one pair at most from any 200 moves. high: after up to SPOIL (16) random pieces and 0 to 10 strong moves, a log risk between
        HIGH (-4) and -.7, and the search's worths within CLOSER (.2) of each other as a share, since a gap in Tetrises there is nearly all risk. rare: after a seeking spell (below) and 0 to 10 strong moves.
        A pair is taken where the best two of the 5 landings searched are within CLOSE (.05) Tetrises and don't make the same board.
   closepairs play MODEL SEED PLAYS OUT < PAIRS     each pair played on PLAYS times for 100 moves by MODEL, the same pieces for both. OUT gets a Play for each.
        SHARE=i/n plays only every nth pair. A line a pair: its name, plays, microseconds a move, moves made
   closepairs same MODEL SEED MOVES         how often this file's player and the app's search part, and with MARGIN how often it skips the search and still agrees

   The player is the app's: the best 3 landings by value judged by the best reply to all seven next pieces. MARGIN=x skips that where the best leads the second by
   over x Tetrises. PRICE is the price on dying in points. Built by tools/endlessapp.sh OUT src/closepairs.c.

   Seeking spell: 5 to 20 pieces. Nine times in ten the landing whose board has been met least, of those within NEAR (.3) Tetrises of the best by value; one time in
   ten any other that doesn't kill. Met: a count of outlines (steps between columns, cut at 3) with covered cells up to 3, over the first KNOWN (200000) moves of
   strong play and everything since.

   The luck of the pieces: before a piece is dealt, each of the seven is worth what the network makes of the best reply to it, Tetrises alone. The luck is the dealt
   one's worth less the mean of the seven. Its mean is 0 whatever the network believes, so taking it out brings in no opinion of any board. */
#define main endlessapp_main
#include "endlessapp.c"
#undef main
#include <time.h>
enum {Long=100,Blocks=4};
typedef struct {uint32_t pair,play;uint8_t made[2],died[2],peak[2],height[2],covered[2],met,none;float soon[2],luck[2][Blocks];} Play;
// made: Tetrises in 100 moves with the one at once. died: the move that killed, or 0. met: the move after which both boards were the same, or 0.
// soon: the Tetrises, one n moves on counting DISCOUNT^n, as the network's points do. height, covered: of the last board. luck: by when, below
static const int upTo[Blocks]={10,30,60,100};
static double margin=INFINITY;static long moves,skipped;
static void worths(const Board *landed,float w[7],double *sum){ // each next piece's worth after a landing, in Tetrises, and the search's sum over them
 Board z=clean(*landed),o;Base base;Cache c;ready(&z,&s.target,&slow,&base,&c);*sum=0;
 for(int q=0;q<7;q++){Pair x=pick(&z,q,&s.target,&slow,&base,&o);w[q]=x.points/1.2f;*sum+=1000.*x.points-price*exp(x.risk);}
}
static void stepOn(const Board *b,int piece,Board *out,float w[7]){
 Base base;Cache scratch;Board c[MAXC];ready(b,&s.target,&slow,&base,&scratch);int n=choices(b,piece,c);double v[MAXC],top=-INFINITY,second=-INFINITY;moves++;
 for(int i=0;i<n;i++){Pair p={0,0};v[i]=-INFINITY;if(c[i].finished)continue;p.points=bothAt(&base,c+i,&s.target,&slow,&p.risk);
  v[i]=c[i].score-b->score+1000.*p.points-price*exp(p.risk);if(v[i]>top){second=top;top=v[i];}else if(v[i]>second)second=v[i];}
 *out=*b;if(top==-INFINITY){out->finished=1;return;}
 int keep=top-second>1200*margin?1:keepBest;skipped+=keep==1;double best=-INFINITY;
 while(keep--){int k=0;for(int i=1;i<n;i++)if(v[i]>v[k])k=i;if(v[k]==-INFINITY)break;
  float x[7];double sum;worths(c+k,x,&sum);sum=c[k].score-b->score+DISCOUNT*sum/7;if(sum>best){best=sum;*out=c[k];memcpy(w,x,sizeof x);}v[k]=-INFINITY;}
 *out=clean(*out);
}
static int tetris(const Board *from,const Board *to){return cellsOf(to)-cellsOf(from)==-36;}
// ---- finding
static uint16_t *met;enum {Outlines=1<<24};
static uint32_t outline(const Board *b){uint64_t k=0;for(int x=1;x<10;x++){int d=depth(b,x)-depth(b,x-1);d=d<-3?-3:d>3?3:d;k=k*7+d+3;}int g=buried(b);k=k*4+(g>3?3:g);return mix64(k)%Outlines;}
static void meet(const Board *b){uint16_t *x=met+outline(b);*x+=*x<65535;}
static int seekRare(Board *b,int piece,Pieces *luck){
 Base base;Cache scratch;Board c[MAXC];ready(b,&s.target,&slow,&base,&scratch);int n=choices(b,piece,c),at=-1,ties=0,far=0;double v[MAXC],top=-INFINITY,near=getenv("NEAR")?atof(getenv("NEAR")):.3;uint16_t least=65535;
 for(int i=0;i<n;i++){Pair p={0,0};v[i]=-INFINITY;if(c[i].finished)continue;p.points=bothAt(&base,c+i,&s.target,&slow,&p.risk);v[i]=c[i].score-b->score+1000.*p.points-price*exp(p.risk);if(v[i]>top)top=v[i];}
 if(top==-INFINITY)return 0;
 for(int i=0;i<n;i++)far+=v[i]>-INFINITY&&v[i]<top-1200*near;
 if(far&&uniform(luck)<.1){int k=(int)(uniform(luck)*far);for(int i=0;i<n;i++)if(v[i]>-INFINITY&&v[i]<top-1200*near&&!k--)at=i;}
 else for(int i=0;i<n;i++)if(v[i]>=top-1200*near){Board z=clean(c[i]);uint16_t m=met[outline(&z)];if(at<0||m<least){least=m;at=i;ties=1;}else if(m==least&&uniform(luck)*++ties<1)at=i;}
 *b=clean(c[at]);meet(b);return 1;
}
// close: in Tetrises, or below 0 as a share of the worth
static int closeCall(const Board *b,int piece,double close,Board two[2],double *gap,double *risk){
 enum {Kept=5};Base base;Cache scratch;Board c[MAXC];ready(b,&s.target,&slow,&base,&scratch);int n=choices(b,piece,c),k[2]={-1,-1};double v[MAXC],w[2]={-INFINITY,-INFINITY};float r[MAXC];
 for(int i=0;i<n;i++){Pair p={0,0};v[i]=-INFINITY;if(c[i].finished)continue;p.points=bothAt(&base,c+i,&s.target,&slow,&p.risk);r[i]=p.risk;v[i]=c[i].score-b->score+1000.*p.points-price*exp(p.risk);}
 for(int m=0;m<Kept;m++){int j=0;for(int i=1;i<n;i++)if(v[i]>v[j])j=i;if(!n||v[j]==-INFINITY)break;v[j]=-INFINITY;float x[7];double sum;worths(c+j,x,&sum);sum=c[j].score-b->score+DISCOUNT*sum/7;
  if(sum>w[0]){w[1]=w[0];k[1]=k[0];w[0]=sum;k[0]=j;}else if(sum>w[1]){w[1]=sum;k[1]=j;}}
 if(k[1]<0)return 0;
 *gap=(w[0]-w[1])/1200;*risk=r[k[0]];two[0]=c[k[0]];two[1]=c[k[1]];return (close<0?w[0]-w[1]<-close*fabs(w[0]):*gap<close)&&memcmp(two[0].rows,two[1].rows,sizeof two[0].rows);
}
static void find(char **a){
 int seed=atoi(a[3]),plain=!strcmp(a[4],"plain"),high=!strcmp(a[4],"high"),rare=!strcmp(a[4],"rare"),spoil=getenv("SPOIL")?atoi(getenv("SPOIL")):16;assert(plain+high+rare==1);
 long want=atol(a[5]),known=getenv("KNOWN")?atol(getenv("KNOWN")):200000,since=0;double close=getenv("CLOSE")?atof(getenv("CLOSE")):.05,above=getenv("HIGH")?atof(getenv("HIGH")):-4;if(high)close=-(getenv("CLOSER")?atof(getenv("CLOSER")):.2);
 ENDLESS(rng,seed);Pieces luck={(uint32_t)seed*2654435761u+7};Board b=clean((Board){0}),o,two[2];float w[7];double gap,risk;
 if(rare){met=calloc(Outlines,2);assert(met);margin=.1;for(long i=0;i<known;i++){stepOn(&b,endlessPiece(&rng),&o,w);b=o.finished?clean((Board){0}):o;meet(&b);}margin=INFINITY;}
 for(int i=0;i<200;i++){stepOn(&b,endlessPiece(&rng),&o,w);b=o.finished?clean((Board){0}):o;}
 for(long got=0;got<want;){
  int tries=1;
  if(plain)tries=1<<30;
  else{ // a spell, then a few strong moves, then up to 20 boards to look for a close call on
   if(high)for(int i=(int)(uniform(&luck)*(spoil+1));i>0;i--){Board c[MAXC];int n=choices(&b,endlessPiece(&rng),c);if(!n)break;o=c[(int)(uniform(&luck)*n)];if(o.finished)break;b=clean(o);}
   else for(int i=5+(int)(uniform(&luck)*16);i>0;i--)if(!seekRare(&b,endlessPiece(&rng),&luck))break;
   for(int i=(int)(uniform(&luck)*11);i>0;i--){stepOn(&b,endlessPiece(&rng),&o,w);if(o.finished){b=clean((Board){0});break;}b=o;}
   tries=20;
  }
  for(int t=0;t<tries;t++){
   int piece=endlessPiece(&rng);since++;
   if((!plain||since>=200)&&closeCall(&b,piece,close,two,&gap,&risk)&&(!high||(risk>above&&risk<-.7))){
    printf("%s,%d.%ld,",a[4],seed,got++);put(&b);printf(",%d",piece);
    for(int k=0;k<2;k++){printf(",%d,",two[k].score>b.score);put(two+k);}
    printf(",%.5f,%.3f,%d\n",gap,risk,maxHeight(&b));since=0;t=tries;if(plain&&got==want)return;
   }
   stepOn(&b,piece,&o,w);b=o.finished?clean((Board){0}):o;
   if(since==0&&plain){t=0;}
  }
  if(!plain)for(int i=0;i<60;i++){stepOn(&b,endlessPiece(&rng),&o,w);b=o.finished?clean((Board){0}):o;} // back to ordinary play, so the next one is another board
 }
}
// ---- playing on
static void play(char **a){
 long plays=atol(a[4]);int i0=0,n0=1;if(getenv("SHARE"))assert(sscanf(getenv("SHARE"),"%d/%d",&i0,&n0)==2);FILE *f=fopen(a[5],"wb");assert(f);
 char kind[16],name[32],before[80],rows[2][80];int piece,now[2];static double weight[Long+1];for(int t=0;t<=Long;t++)weight[t]=pow(DISCOUNT,t);
 for(uint32_t id=0;scanf(" %15[^,],%31[^,],%60[^,],%d,%d,%60[^,],%d,%60[^,]%*[^\n]",kind,name,before,&piece,now,rows[0],now+1,rows[1])==8;id++){
  if((int)(id%n0)!=i0)continue;
  Board start[2];float first[2][7];double sum;for(int k=0;k<2;k++){start[k]=clean(fromRows(rows[k]));worths(start+k,first[k],&sum);}
  struct timespec x,y;clock_gettime(CLOCK_THREAD_CPUTIME_ID,&x);long was=moves;
  for(long g=0;g<plays;g++){
   LongPieces rng={mix64(((uint64_t)atoi(a[3])<<40)+(uint64_t)id*1000003+g)};Board b[2]={start[0],start[1]};float w[2][7];memcpy(w,first,sizeof w);
   Play p={.pair=id,.play=g};for(int k=0;k<2;k++){p.made[k]=now[k];p.soon[k]=now[k];p.peak[k]=maxHeight(b+k);}
   for(int t=1,block=0;t<=Long;t++){
    int q=endlessPiece(&rng);while(t>upTo[block])block++;
    for(int k=0;k<2;k++){
     if(p.died[k])continue;
     float mean=0;for(int j=0;j<7;j++)mean+=w[k][j]/7;p.luck[k][block]+=w[k][q]-mean;
     Board o;stepOn(b+k,q,&o,w[k]);if(o.finished){p.died[k]=t;continue;}
     if(tetris(b+k,&o)){p.made[k]++;p.soon[k]+=weight[t];}
     b[k]=o;int h=maxHeight(&o);if(h>p.peak[k])p.peak[k]=h;
    }
    if(p.died[0]&&p.died[1])break;
    if(!p.died[0]&&!p.died[1]&&!memcmp(b[0].rows,b[1].rows,sizeof b[0].rows)){p.met=t;break;}
   }
   for(int k=0;k<2;k++){p.height[k]=maxHeight(b+k);p.covered[k]=buried(b+k);}
   fwrite(&p,sizeof p,1,f);
  }
  clock_gettime(CLOCK_THREAD_CPUTIME_ID,&y);double us=(y.tv_sec-x.tv_sec)*1e6+(y.tv_nsec-x.tv_nsec)*1e-3;
  printf("%s,%s,%ld,%.1f,%ld\n",kind,name,plays,us/(moves-was),moves-was);fflush(stdout);
 }
 fclose(f);
}
static void same(char **a){
 ENDLESS(rng,atoi(a[3]));Board b=clean((Board){0});long n=atol(a[4]),other=0,late=0,skips=0;double usual=margin;
 for(long i=0;i<n;i++){int q=endlessPiece(&rng);Board x,y,z;float w[7];moveOn(&b,q,&x);margin=INFINITY;stepOn(&b,q,&y,w);long was=skipped;margin=usual;stepOn(&b,q,&z,w);skips+=skipped>was;
  other+=x.finished!=y.finished||memcmp(x.rows,y.rows,sizeof x.rows)!=0;late+=memcmp(y.rows,z.rows,sizeof y.rows)!=0;b=x.finished?clean((Board){0}):x;}
 printf("%ld moves: %ld unlike the app's search; margin %g skips %.1f%% and changes %.2f%%\n",n,other,usual,100.*skips/n,100.*late/n);
}
#ifndef PARTS
int main(int argc,char **argv){
 assert(argc>=5&&getenv("PRICE"));initTables();initBasis();FILE *f=fopen(argv[2],"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.target,&slow);
 setPrice(atof(getenv("PRICE")));refresh();deeper();if(getenv("MARGIN"))margin=atof(getenv("MARGIN"));
 if(!strcmp(argv[1],"find"))find(argv);else if(!strcmp(argv[1],"play"))play(argv);else if(!strcmp(argv[1],"same"))same(argv);else assert(0);
}
#endif
