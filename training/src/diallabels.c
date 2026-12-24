/* What a dial's own search finds a few pieces behind the boards its look ends on, to teach the dial (fitted/dialfit.c). PLAN.md,
   "Teaching the 10,000-piece dial what its own search finds". Points and risk are backed up apart, at the price the board is played at.

   diallabels boards SEED N KIND MODEL > FILE     N labelled boards (struct Taught below)
   diallabels positions SEED N KIND MODEL > FILE  N boards with a piece to place (struct Place), and the landing MODEL's search takes
   diallabels choose MODEL < POSITIONS > FILE     the same positions, with the landing MODEL's search takes
   diallabels value MODEL [all] < PAIRS > CSV     PAIRS is pasted A and B from `choose`: what each one's landing is worth DEEP (5) pieces ahead
                                                  by MODEL, where they differ. With all, for A alone: the best of the search's three as well
   diallabels look MODEL DEPTH VALUES.csv < POSITIONS > FILE   the best of the search's three by a look DEPTH pieces ahead, and both looks' values
   diallabels shares MODEL WITHIN SHARE.. < POSITIONS > CSV    for the search's three landings: worth by MODEL alone, then two and three ahead at each
                                                  share of the replies kept. Three ahead only if a rival is under WITHIN points behind two ahead, else 0
   diallabels take MODEL LANDINGS < POSITIONS > FILE   the same positions with the search's landing number so and so, one a line in LANDINGS (-1: its own choice)
   diallabels relabel MODEL < BOARDS > FILE       the same boards, labelled LABEL pieces behind
   diallabels play MODEL ROUNDS LENGTH SEED < PAIRS > CSV  second less first in Tetrises, played out: see playOn
   KIND  race     prices of a 10,000-piece race, any number of pieces left as likely, boards of ordinary searched play
         danger   the same prices, but 1 to 8 random landings now and then, and boards kept evenly over bands of what they stand to lose
                  (chance of death x Tetrises to come, from .05 up, a factor of 4 a band), none over 2 times the rarest; its moves aren't searched
         prices   any price on the dial, evenly on a log scale; half the boards ordinary, half as danger
   The search is the record player's: best 3, two ahead, 1 reply, kept to PRUNE_MASS of PRUNER_NET. RATES is the dial's rate table.
   LABEL=3 pieces behind the leaf, of which one path in 49 of a landing's look is taken at random. Build as both.c, with PRUNED=1. */
#define NOMAIN
#include <limits.h>
#include "both.c"
typedef struct {uint16_t rows[20];int16_t setting,kind;float own[2],label[2];} Taught;            // points in thousands, risk as a log
typedef struct {uint16_t rows[20],landing[20];int16_t setting,piece,points,left;float value;} Place; // points: of the landing
static Pieces dice;
static int roll(int n){return (int)(uniform(&dice)*n);}
static void turn(int h){static int at;if(at==h)return;at=h;setPrice(dialPrice[h]);refresh();}
static double worthOf(Pair p,double gained){return gained+1000.*p.points-price*exp(p.risk);}
static Pair judged(Board b){Pair p;b.horizon=1;p.points=bothAt(0,&b,&s.target,&slow,&p.risk);return p;}
// The best reply to a piece by the dial's own value, among the pruner's favourites. 0 if there is none.
static int reply(const Board *b,int q,float *z,const Skyline *sky,Board *out,Pair *kept){
 Board c[MAXC];int n=favourites(b,q,z,sky,c),best=-1;double top=-INFINITY;
 for(int i=0;i<n;i++){if(c[i].finished)continue;Pair p=judged(c[i]);double w=worthOf(p,c[i].score-b->score);if(w>top){top=w;best=i;*kept=p;}}
 if(best<0)return 0;*out=c[best];return 1;
}
// Points in thousands and the chance of death (not its log), DEPTH pieces on.
static Pair behindBoard(const Board *b,int depth){
 float z[SwiftScores];Skyline sky;double points=0,risk=0;prunerDrops(b->cols,b->rows,130,z);skylineOf(b,&sky);
 for(int q=0;q<7;q++){
  Board a;Pair p;if(!reply(b,q,z,&sky,&a,&p)){points+=reborn[1];risk+=1;continue;}
  if(depth>1)p=behindBoard(&a,depth-1);else p.risk=exp(p.risk);
  points+=p.points+(a.score-b->score)*.001;risk+=p.risk;
 }
 return (Pair){DISCOUNT*points/7,DISCOUNT*risk/7};
}
static double deepWorth(const Board *from,const Board *landing,int depth){Pair p=behindBoard(landing,depth);return landing->score-from->score+1000.*p.points-price*p.risk;}
static int three(const Board *b,int piece,Board *out){ // the three landings the search looks behind, best first
 Board c[MAXC];double v[MAXC];int n=choices(b,piece,c),k=0;
 for(int i=0;i<n;i++)v[i]=c[i].finished?-INFINITY:worthOf(judged(c[i]),c[i].score-b->score);
 while(k<3){int m=-1;for(int i=0;i<n;i++)if(v[i]>-INFINITY&&(m<0||v[i]>v[m]))m=i;if(m<0)break;out[k]=c[m];out[k++].horizon=1;v[m]=-INFINITY;}
 return k;
}
static int searchedLanding(const Board *b,Board *c,int n,double *value){
 int best=-1;double top=-INFINITY;for(int i=0;i<n;i++){double w=deepWorth(b,c+i,2);if(w>top){top=w;best=i;}}
 *value=top;return best;
}
// ROUNDS games of LENGTH pieces from each of two landings, the same pieces for both, by this network's search at the position's price.
// A game is worth its points, discounted, and what the dial makes of its last board, or of a death; less its luck: for each piece what the
// best landing is worth with it, less the average over the seven. Two games that meet on one board are the same from there.
typedef struct {Board b;double worth,luck,pass;int dead;} Game;
static void playOn(Game *g,int piece){
 if(g->dead)return;Board c[3];double m[7],mean=0,v;g->pass*=DISCOUNT;
 for(int q=0;q<7;q++){Board a[MAXC];int n=choices(&g->b,q,a);m[q]=1000.*reborn[1]-price;for(int i=0;i<n;i++)if(!a[i].finished){double w=worthOf(judged(a[i]),a[i].score-g->b.score);if(w>m[q])m[q]=w;}mean+=m[q]/7;}
 g->luck+=g->pass*(m[piece]-mean);int n=three(&g->b,piece,c);
 if(!n){g->dead=1;g->worth+=g->pass*(1000.*reborn[1]-price);return;}
 int k=searchedLanding(&g->b,c,n,&v);g->worth+=g->pass*(c[k].score-g->b.score);g->b=c[k];g->b.score=g->b.linesCleared=g->b.tetrises=0;g->b.horizon=1;
}
static int settingFor(int kind){
 if(kind==2)return 2+roll(DIAL);
 double u=log(1200*toCome(1+roll(10000),1)/(DIAL_LOW))/log((DIAL_HIGH)/(DIAL_LOW))*(DIAL-1);
 int h=2+(int)(u+uniform(&dice));return h<2?2:h>DIAL+1?DIAL+1:h;
}
static Board clean(Board b){b.score=b.linesCleared=b.tetrises=b.finished=0;b.horizon=1;return b;}
static Board boardOf(const uint16_t *rows){Board b={0};for(int y=0;y<20;y++)for(int x=0;x<10;x++)if(rows[y]>>(9-x)&1)flip(&b,y,x);b.horizon=1;return b;}
static void rowsOf(const Board *b,uint16_t *rows){for(int y=0;y<20;y++){rows[y]=0;for(int x=0;x<10;x++)if(b->rows[y]>>x&1)rows[y]|=1<<x;}}
enum{Bands=8};static long seen[Bands+1],kept[Bands+1];
static int band(double risk){double lose=price/1200*exp(risk)/.05;int k=lose<1?0:1+(int)(log(lose)/log(4));return k>Bands?Bands:k;}
static int wanted(int k){long least=LONG_MAX;if(!k)return 0;for(int i=2;i<=Bands;i++)if(seen[i]&&kept[i]<least)least=kept[i];return kept[k]<=50+2*least;}
int main(int argc,char **argv){
 assert(argc>2);initTables();initBasis();int gives=!strcmp(argv[1],"boards")||!strcmp(argv[1],"positions");const char *model=argv[gives?5:2];
 FILE *f=fopen(model,"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.target,&slow);readRates(getenv("RATES"));pruneOpen();assert(pruneMass>0);
 int deep=getenv("LABEL")?atoi(getenv("LABEL")):3,least=getenv("DEEP")?atoi(getenv("DEEP")):5;
 if(!strcmp(argv[1],"choose")){
  Place p;while(fread(&p,sizeof p,1,stdin)==1){turn(p.setting);Board b=boardOf(p.rows),c[3];double v;int n=three(&b,p.piece,c),k=n?searchedLanding(&b,c,n,&v):-1;
   if(k<0){memset(p.landing,0,sizeof p.landing);p.points=-1;p.value=0;}else{rowsOf(c+k,p.landing);p.points=c[k].score;p.value=v;}
   assert(fwrite(&p,sizeof p,1,stdout)==1);}
  return 0;
 }
 if(!strcmp(argv[1],"play")){
  assert(argc==6);int least=getenv("BANDS")?atoi(getenv("BANDS")):0,rounds=atoi(argv[3]),length=atoi(argv[4]);unsigned seed=strtoul(argv[5],0,10);Place p[2];puts("position,setting,rounds,plain,luckless,first_died,second_died");
  for(long i=0;fread(p,sizeof p[0],2,stdin)==2;i++){
   if(p[0].left<least)continue; // BANDS=k: only boards in band k or above, by what they stand to lose
   if(p[0].points<0||p[1].points<0||(!memcmp(p[0].landing,p[1].landing,40)&&p[0].points==p[1].points))continue;
   turn(p[0].setting);double plain=0,even=0;int died[2]={0};
   for(int r=0;r<rounds;r++){
    Pieces deal={mix64(seed*1000003ull+i*1009ull+r)};Game g[2];memset(g,0,sizeof g);for(int j=0;j<2;j++){g[j].b=boardOf(p[j].landing);g[j].worth=p[j].points;g[j].pass=1;}
    int met=0;for(int n=0;n<length&&!met;n++){int q=(int)(uniform(&deal)*7);for(int j=0;j<2;j++)playOn(g+j,q);met=(g[0].dead&&g[1].dead)||(!g[0].dead&&!g[1].dead&&!memcmp(g[0].b.rows,g[1].b.rows,sizeof g[0].b.rows));}
    if(!met)for(int j=0;j<2;j++)if(!g[j].dead)g[j].worth+=g[j].pass*worthOf(judged(g[j].b),0);
    double d=(g[1].worth-g[0].worth)/1200;plain+=d;even+=d-(g[1].luck-g[0].luck)/1200;for(int j=0;j<2;j++)died[j]+=g[j].dead;
   }
   printf("%ld,%d,%d,%.5f,%.5f,%d,%d\n",i,p[0].setting,rounds,plain/rounds,even/rounds,died[0],died[1]);fflush(stdout);
  }
  return 0;
 }
 if(!strcmp(argv[1],"relabel")){
  Taught o;while(fread(&o,sizeof o,1,stdin)==1){turn(o.setting);Board b=boardOf(o.rows);Pair far=behindBoard(&b,deep);o.label[0]=far.points;o.label[1]=log(far.risk);assert(fwrite(&o,sizeof o,1,stdout)==1);}
  return 0;
 }
 if(!strcmp(argv[1],"look")){
  Place p;int far=atoi(argv[3]);double within=getenv("WITHIN")?atof(getenv("WITHIN")):INFINITY;FILE *csv=fopen(argv[4],"w");assert(csv&&far>2);fputs("position,setting,band,landings,two1,two2,two3,far1,far2,far3,taken_two,taken_far,us_two,us_far\n",csv);
  for(long i=0;fread(&p,sizeof p,1,stdin)==1;i++){turn(p.setting);Board b=boardOf(p.rows),c[3];double v[2][3]={{0}};struct timespec t[3];
   clock_gettime(CLOCK_MONOTONIC,t);int n=three(&b,p.piece,c),k[2]={0};for(int j=0;j<n;j++)v[0][j]=deepWorth(&b,c+j,2);
   clock_gettime(CLOCK_MONOTONIC,t+1);
   int ask=0;for(int j=1;j<n;j++)if(v[0][j]>v[0][k[0]])k[0]=j;for(int j=0;j<n;j++)ask|=j!=k[0]&&v[0][k[0]]-v[0][j]<within; // WITHIN: a rival this many points behind, or no deeper look
   for(int j=0;j<n;j++)v[1][j]=ask?deepWorth(&b,c+j,far):v[0][j];clock_gettime(CLOCK_MONOTONIC,t+2);
   for(int a=0;a<2;a++)for(int j=1;j<n;j++)if(v[a][j]>v[a][k[a]])k[a]=j;
   if(!n){memset(p.landing,0,sizeof p.landing);p.points=-1;p.value=0;}else{rowsOf(c+k[1],p.landing);p.points=c[k[1]].score;p.value=v[1][k[1]];}
   fprintf(csv,"%ld,%d,%d,%d",i,p.setting,p.left,n);for(int a=0;a<2;a++)for(int j=0;j<3;j++)fprintf(csv,",%.2f",v[a][j]);fprintf(csv,",%d,%d",k[0],k[1]);
   for(int a=0;a<2;a++)fprintf(csv,",%.0f",1e6*(t[a+1].tv_sec-t[a].tv_sec)+1e-3*(t[a+1].tv_nsec-t[a].tv_nsec));fputs("\n",csv);
   assert(fwrite(&p,sizeof p,1,stdout)==1);}
  assert(!fclose(csv));return 0;
 }
 if(!strcmp(argv[1],"take")){
  Place p;FILE *in=fopen(argv[3],"r");assert(in);while(fread(&p,sizeof p,1,stdin)==1){int k;assert(fscanf(in,"%d",&k)==1);
   if(k>=0){turn(p.setting);Board b=boardOf(p.rows),c[3];int n=three(&b,p.piece,c);assert(k<n);rowsOf(c+k,p.landing);p.points=c[k].score;}
   assert(fwrite(&p,sizeof p,1,stdout)==1);}
  return 0;
 }
 if(!strcmp(argv[1],"shares")){
  assert(argc>4);double within=atof(argv[3]);printf("position,landings,own1,own2,own3");for(int a=4;a<argc;a++)for(int d=2;d<4;d++)for(int j=1;j<4;j++)printf(",%s%d_%s",d==2?"two":"far",j,argv[a]);puts("");
  Place p;for(long i=0;fread(&p,sizeof p,1,stdin)==1;i++){turn(p.setting);Board b=boardOf(p.rows),c[3];int n=three(&b,p.piece,c);printf("%ld,%d",i,n);
   for(int j=0;j<3;j++)printf(",%.2f",j<n?worthOf(judged(c[j]),c[j].score-b.score):0);
   for(int a=4;a<argc;a++){pruneMass=atof(argv[a]);double v[3]={0},w[3]={0};int best=0,ask=0;for(int j=0;j<n;j++){v[j]=deepWorth(&b,c+j,2);if(v[j]>v[best])best=j;}
    for(int j=0;j<n;j++)ask|=j!=best&&v[best]-v[j]<within;if(ask)for(int j=0;j<n;j++)w[j]=deepWorth(&b,c+j,3);
    for(int j=0;j<3;j++)printf(",%.2f",v[j]);for(int j=0;j<3;j++)printf(",%.2f",w[j]);}
   puts("");}
  return 0;
 }
 if(!strcmp(argv[1],"value")){
  Place p[2];int all=argc>3;long i=0;puts(all?"position,left,setting,worth,best":"position,left,setting,first,second");
  for(;fread(p,sizeof p[0],all?1:2,stdin)==(all?1u:2u);i++){
   turn(p[0].setting);Board b=boardOf(p[0].rows);if(p[0].points<0)continue;double w[2];
   for(int j=0;j<(all?1:2);j++){Board a=boardOf(p[j].landing);a.score=p[j].points;w[j]=p[j].points<0?-price:deepWorth(&b,&a,least);if(!all&&!j&&!memcmp(p[0].landing,p[1].landing,40)&&p[0].points==p[1].points)goto same;}
   if(all){Board c[3];int n=three(&b,p[0].piece,c);w[1]=-INFINITY;for(int k=0;k<n;k++)w[1]=fmax(w[1],deepWorth(&b,c+k,least));}
   printf("%ld,%d,%d,%.3f,%.3f\n",i,p[0].left,p[0].setting,w[0],w[1]);same:;
  }
  return 0;
 }
 int boards=!strcmp(argv[1],"boards");unsigned seed=strtoul(argv[2],0,10);long want=atol(argv[3]),got=0,moves=0,died=0;
 int kind=!strcmp(argv[4],"race")?0:!strcmp(argv[4],"danger")?1:!strcmp(argv[4],"prices")?2:-1;assert(kind>=0);
 dice.state=mix64(seed*1000003ull+kind);Board b=clean((Board){0});int stay=0,wild=0,since=99,spoils=0;turn(settingFor(kind));
 while(got<want){
  if(!stay--){stay=150+roll(200);turn(settingFor(kind));since=0;spoils=kind==1||(kind==2&&roll(2));wild=0;}
  int piece=roll(7);Board c[3];int n=three(&b,piece,c);moves++;
  if(!n){died++;b=clean((Board){0});wild=0;since=0;continue;}
  since++;double v;
  if(spoils&&!wild&&!roll(40))wild=1+roll(8);
  if(wild){Board a[MAXC];int m=choices(&b,piece,a),k=0;for(int i=0;i<m;i++)if(!a[i].finished)a[k++]=a[i];wild--;if(k){b=clean(a[roll(k)]);continue;}}
  // boards from 40 pieces after a change of price, or a fresh start, so that they are this price's own
  if(since>40){
   if(boards)for(int t=0;t<(spoils?6:3);t++){
    Board x=c[roll(n)],y;Pair p={0,0};int alive=1;
    for(int d=0;d<2&&alive;d++){float z[SwiftScores];Skyline sky;prunerDrops(x.cols,x.rows,130,z);skylineOf(&x,&sky);alive=reply(&x,roll(7),z,&sky,&y,&p);x=clean(y);}
    if(!alive)continue;
    int k=band(p.risk);seen[k]++;if(spoils&&!wanted(k))continue;kept[k]++;
    Taught o={.kind=kind};rowsOf(&x,o.rows);Pair far=behindBoard(&x,deep);
    double u=log(price/(DIAL_LOW))/log((DIAL_HIGH)/(DIAL_LOW))*(DIAL-1);o.setting=2+(int)(u+.5);
    o.own[0]=p.points;o.own[1]=p.risk;o.label[0]=far.points;o.label[1]=log(far.risk);assert(isfinite(o.label[0])&&isfinite(o.label[1]));
    assert(fwrite(&o,sizeof o,1,stdout)==1);if(++got>=want)break;
   }else if(!roll(3)){
    double worst=judged(c[0]).risk;int k=band(worst);seen[k]++;
    if(!spoils||wanted(k)){kept[k]++;Place o={0};rowsOf(&b,o.rows);double u=log(price/(DIAL_LOW))/log((DIAL_HIGH)/(DIAL_LOW))*(DIAL-1);o.setting=2+(int)(u+.5);
     int at=searchedLanding(&b,c,n,&v);rowsOf(c+at,o.landing);o.piece=piece;o.points=c[at].score;o.left=k;o.value=v;assert(fwrite(&o,sizeof o,1,stdout)==1);got++;b=clean(c[at]);continue;}
   }
  }
  // ordinary boards are the searching player's own. Among the spoiled ones, a move is only a step to the next, so it isn't searched
  b=clean(c[spoils?0:searchedLanding(&b,c,n,&v)]);
 }
 fprintf(stderr,"%ld moves, %ld deaths; bands seen",moves,died);for(int k=0;k<=Bands;k++)fprintf(stderr," %ld",seen[k]);fprintf(stderr,"; kept");for(int k=0;k<=Bands;k++)fprintf(stderr," %ld",kept[k]);fputs("\n",stderr);
}
