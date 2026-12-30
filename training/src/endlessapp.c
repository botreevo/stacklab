/* A dial's network built with DIAL is read at PRICE, too.
   The endless player as the app plays it, and what a second output on its body needs. Build as src/doomboth.c. PRICE in the environment is the price on
   dying, in points. The app's search is SEARCH=3 with nothing else set: the 3 best landings, each judged by the best reply to all seven next pieces.

   endlessapp show MODEL < BOARDS         BOARDS is rows,piece a line (20 x 3 hex digits from the top, bit 9-x for column x; 0-6 for IOJLSZT). For each: the
        board's own points (thousands), log risk and value, then every landing: rows, Tetris or not, value alone, and the value one ahead of the KEEP (3) best
   endlessapp forecast MODEL SEED EPISODES OUT      boards and the Tetrises that follow them. An episode carries on from the last, places 0 to SPOIL (16) pieces
        at random, and then plays 200 pieces properly. OUT gets a float record for each of 12 boards on the way: episode, offset, height, filled cells,
        covered cells, points, log risk, Tetrises in the next 100 pieces, dead within them, and what the last layer gives (D numbers), as `out` weighs them.
        Every fourth episode begins from an empty board
   endlessapp mirror MODEL SEED PIECES    own play: the value of every hundredth board as it is and turned round
   endlessapp turned MODEL SEED MOVES TEMPERATURE       every tenth board of the careless player below, and turned round: rows, height, value of each, F of each
        (HEAD), and Tetrises in the next 100 pieces after each
   endlessapp wells MODEL SEED MOVES TEMPERATURE        height, then what a review says each move of the careless player costs, in F: as played, turned round (a
        well on the other side), and with every board valued both ways round
   endlessapp review MODEL < MOVES        moves of any player, a line each: rows,piece,rows after it, as `careless` writes them to MOVES=file. For each: height, then what this
        network's review says it cost, in F: boards valued as they are, and both ways round; -1 where the landing isn't one of ours
   endlessapp careless MODEL SEED MOVES TEMPERATURE     a player who takes a landing with chance e^(-short/TEMPERATURE), by value alone, in points. A line a
        move: height; the landing's rank by value alone; 1 if it's the best by the app's search, which the rest is against: value given up, Tetris points
        given up; risk of the best and of the one played; F of each, with HEAD=file (a third output); and with PLAYS=n, over n plays of 100 pieces from
        each with the same pieces: Tetrises after the best and the one played, and the share of plays that died
   For wells on the left (PLAN.md, "An endless network that knows left wells"), where every player is the model with the app's search, as it is or kept on the left (LEFT=1: asked about the board
   and the piece turned round, its landing turned back):
   endlessapp sides MODEL SEED EPISODES OUT      boards on the way of that player as in forecast (up to SPOIL random pieces to make a board, then strong play), 6 a time, 0 to 60 pieces on. Each is played on
        PLAYS (1) times for 100 pieces by the model as it is, and as often with the same pieces by the one kept on the left. OUT gets forecast's records, with the first player's Tetrises and share of plays that died.
        A line each: LEFT, height, 1 if its lowest edge is the left one, log risk, F (HEAD), Tetrises and share died by the first, and by the second
   endlessapp led MODEL SEED MOVES       that player's own moves: rows,piece,rows after it
   endlessapp dear MODEL SEED < MOVES    moves of another strong player, as `led` writes them: height, what this network's review says each cost in F, boards as they are and both ways round; and for every
        move it charges DEAREST (.02) or more, what it cost: Tetrises in 100 pieces after its best landing less after the one played, PLAYS plays with the same pieces, the better of the two ways to play on for each. Else 0 and 0. Last, 1 if it was played on
   endlessapp from MODEL SEED < BOARDS   boards, rows first a line (SPOTS=file in `sides` writes them): height, then Tetrises in the next 100 pieces and the share of PLAYS (4) that died, with the model as it is and with it kept on the left. The same SEED deals the same pieces to any model */
#define TESTING
#include "both.c"
static double dead(void){return 1000.*reborn[1]-price;}
static double worthOf(float q,float risk){return 1000.*q-price*exp(risk);}
static double valueOf(const Board *b,float *q,float *risk,Cache *c){*q=cached(b,&s.target,c);float l=logit(&s.target,c);*risk=l<0?l:0;return worthOf(*q,*risk);}
static Board fromRows(const char *x){Board b={0};for(int i=0;i<20;i++){int r;assert(sscanf(x+3*i,"%3x",&r)==1);for(int j=0;j<10;j++)if(r>>(9-j)&1)flip(&b,i,j);}b.horizon=1;return b;}
static Board clean(Board b){b.linesCleared=b.score=b.tetrises=0;b.horizon=1;return b;}
static void put(const Board *b){for(int r=0;r<20;r++)printf("%03x",b->rows[r]);}
static Board turnedRound(const Board *b){Board o={0};for(int i=0;i<20;i++)for(int j=0;j<10;j++)if(b->rows[i]>>(9-j)&1)flip(&o,i,9-j);o.horizon=1;return o;}
static int buried(const Board *b){int n=0;for(int x=0;x<10;x++){int seen=0;for(int y=0;y<20;y++){int f=b->rows[y]>>(9-x)&1;if(f)seen=1;else n+=seen;}}return n;}
static int keepBest=3;
static void moveOn(const Board *b,int piece,Board *o){Base base;Cache c;ready(b,&s.target,&slow,&base,&c);pickAhead(b,piece,&base,keepBest,o);*o=clean(*o);}
static void show(void){
 char rows[80];int piece;
 while(scanf("%60[^,],%d ",rows,&piece)==2){
  Board b=fromRows(rows),c[MAXC];float q,l;Cache h;double v=valueOf(&b,&q,&l,&h),w[MAXC];printf("%.9g,%.9g,%.9g",q,l,v);
  int n=choices(&b,piece,c);double left[MAXC],ahead[MAXC];
  for(int i=0;i<n;i++){w[i]=c[i].finished?dead():c[i].score-b.score+valueOf(c+i,&q,&l,&h);left[i]=w[i];ahead[i]=NAN;}
  for(int k=0;k<keepBest&&k<n;k++){int j=0;for(int i=1;i<n;i++)if(left[i]>left[j])j=i;left[j]=-INFINITY;Board a=c[j];a.horizon=1;ahead[j]=a.finished?dead():c[j].score-b.score+aheadBoth(&a,1);}
  for(int i=0;i<n;i++){printf(";");put(c+i);printf(",%d,%.9g,%.9g",c[i].score-b.score>0,w[i],ahead[i]);}
  putchar('\n');
 }
}
static void follow100(char **a){
 enum {After=200,Marks=12};static const int mark[Marks]={0,1,2,4,7,12,20,30,45,60,80,100};
 int seed=atoi(a[3]),spoil=getenv("SPOIL")?atoi(getenv("SPOIL")):16;long episodes=atol(a[4]);FILE *f=fopen(a[5],"wb");assert(f);
 ENDLESS(rng,seed);Pieces luck={(uint32_t)seed*2654435761u};Board b=clean((Board){0});
 for(long e=0;e<episodes;e++){
  if(e%4==0)b=clean((Board){0});
  else for(int i=(int)(uniform(&luck)*(spoil+1));i>0;i--){Board c[MAXC];int n=choices(&b,endlessPiece(&rng),c);if(!n)break;Board o=c[(int)(uniform(&luck)*n)];if(o.finished)break;b=clean(o);}
  float record[Marks][9+D];int made[After+1]={0},died=After+1,m=0;
  for(int t=0;t<After;t++){
   if(m<Marks&&mark[m]==t){
    float *x=record[m++];Cache c;float q,l;valueOf(&b,&q,&l,&c);x[0]=e;x[1]=t;x[2]=maxHeight(&b);x[3]=0;for(int y=0;y<20;y++)x[3]+=__builtin_popcount(b.rows[y]);
    x[4]=buried(&b);x[5]=q;x[6]=l;memcpy(x+9,c.sum,D*sizeof(float));
   }
   Board o;moveOn(&b,endlessPiece(&rng),&o);
   if(o.finished){died=t;for(int k=t+1;k<=After;k++)made[k]=made[t];b=clean((Board){0});break;}
   int cells=0;for(int y=0;y<20;y++)cells+=__builtin_popcount(o.rows[y])-__builtin_popcount(b.rows[y]);made[t+1]=made[t]+(cells==-36);b=o;
  }
  for(int k=0;k<m;k++){int t=mark[k];record[k][7]=made[t+100]-made[t];record[k][8]=died<t+100;fwrite(record[k],sizeof(float),9+D,f);}
 }
 fclose(f);
}
static void mirror(char **a){
 ENDLESS(rng,atoi(a[3]));Board b=clean((Board){0});
 for(long i=0;i<atol(a[4]);i++){
  Board o;moveOn(&b,endlessPiece(&rng),&o);if(o.finished){o=clean((Board){0});}b=o;
  if(i%100==99){Cache c;float q,l,q2,l2;valueOf(&b,&q,&l,&c);Board m=turnedRound(&b);valueOf(&m,&q2,&l2,&c);put(&b);printf(",%d,%.6g,%.6g,%.6g,%.6g\n",maxHeight(&b),q,l,q2,l2);}
 }
}
static float head[D+1];static int heads; // F, a third output, from HEAD=file: D weights and a bias
static double ofF(const Cache *c){double f=head[D];for(int j=0;j<D;j++)f+=head[j]*c->sum[j];return f<0?0:f;}
// What a landing leads to, one piece further by the best replies: Tetrises in points and the risk, and F with the Tetrises it and the replies make.
static Pair beyond(const Board *b,const Board *landed,double *f){
 Pair p={reborn[1],1};*f=0;if(landed->finished)return p;
 Board z=clean(*landed);p=behind(&z,1);double made=(landed->score-b->score)*.001;p.points+=made;*f=made/1.2;if(!heads)return p;
 Base base;Cache c;ready(&z,&s.target,&slow,&base,&c);
 for(int q=0;q<7;q++){Board o;pick(&z,q,&s.target,&slow,&base,&o);if(o.finished)continue;*f+=(o.score-z.score)/1200./7;o=clean(o);cached(&o,&s.target,&c);*f+=ofF(&c)/7;}
 return p;
}
// Tetrises in the next 100 pieces after a landing, played out. The same seed deals the same pieces.
static int playOut(Board b,uint64_t seed,int *dead){
 LongPieces rng={mix64(seed)};int made=0;*dead=1;if(b.finished)return 0;b=clean(b);
 for(int t=0;t<100;t++){Board o;int was=0,is=0;moveOn(&b,endlessPiece(&rng),&o);if(o.finished)return made;for(int y=0;y<20;y++){was+=__builtin_popcount(b.rows[y]);is+=__builtin_popcount(o.rows[y]);}made+=is-was==-36;b=o;}
 *dead=0;return made;
}
static void putTo(FILE *f,const Board *b){for(int r=0;r<20;r++)fprintf(f,"%03x",b->rows[r]);}
static void careless(char **a){
 FILE *moves=getenv("MOVES")?fopen(getenv("MOVES"),"w"):NULL;
 ENDLESS(rng,atoi(a[3]));Pieces luck={(uint32_t)atoi(a[3])*2654435761u};double T=atof(a[5]);Board b=clean((Board){0});int plays=getenv("PLAYS")?atoi(getenv("PLAYS")):0;
 for(long i=0;i<atol(a[4]);i++){
  int piece=endlessPiece(&rng);Board c[MAXC];int n=choices(&b,piece,c),best=0,at,k;if(!n){b=clean((Board){0});continue;}
  double v[MAXC],odds[MAXC],sum=0;Cache h;float q,l;
  for(int j=0;j<n;j++){v[j]=c[j].finished?dead():c[j].score-b.score+valueOf(c+j,&q,&l,&h);if(v[j]>v[best])best=j;}
  for(int j=0;j<n;j++)sum+=odds[j]=exp((v[j]-v[best])/T);
  double u=uniform(&luck)*sum;for(at=0;at<n-1&&u>=odds[at];at++)u-=odds[at];
  int rank=1,first=at;for(int j=0;j<n;j++)rank+=v[j]>v[at];
  // As the app: the best three by value, and the one played, one piece further. Their best is the best move.
  double top=-INFINITY,mine=0,f,wonF=0,gotF=0;Pair won={0,0},got={0,0};int in=0;double w[MAXC];memcpy(w,v,sizeof w);
  for(k=0;k<4;k++){
   int j=0;if(k<3){if(k>=n)continue;for(int x=1;x<n;x++)if(w[x]>w[j])j=x;w[j]=-INFINITY;in|=j==at;}else{if(in)break;j=at;}
   Pair p=beyond(&b,c+j,&f);double value=1000.*p.points-price*p.risk;if(j==at){mine=value;got=p;gotF=f;}if(value>top){top=value;won=p;wonF=f;first=j;}
  }
  double sums[4]={0};
  for(k=0;k<plays&&first!=at;k++)for(int side=0;side<2;side++){
   int dead,j=side?at:first;uint64_t seed=(uint64_t)atoi(a[3])*1000003+i*101+k;sums[side]+=playOut(c[j],seed,&dead)+(c[j].score>b.score&&!c[j].finished);sums[2+side]+=dead;}
  int d=plays?plays:1;
  printf("%d,%d,%d,%.7g,%.6g,%.6g,%.6g,%.5g,%.5g,%.5g,%.5g,%.5g,%.5g\n",maxHeight(&b),rank,first==at,top-mine,1000*(won.points-got.points),won.risk,got.risk,wonF,gotF,sums[0]/d,sums[1]/d,sums[2]/d,sums[3]/d);
  if(moves&&!c[at].finished){putTo(moves,&b);fprintf(moves,",%d,",piece);putTo(moves,c+at);fputc('\n',moves);}
  b=c[at].finished?clean((Board){0}):clean(c[at]);
 }
 if(moves)fclose(moves);
}
// Boards turned round: what the network makes of each way round, and what comes when it plays on from each, PLAYS times with the same pieces.
static void bothWays(char **a){
 ENDLESS(rng,atoi(a[3]));Pieces luck={(uint32_t)atoi(a[3])*2654435761u};double T=atof(a[5]);Board b=clean((Board){0});int plays=getenv("PLAYS")?atoi(getenv("PLAYS")):4;
 for(long i=0;i<atol(a[4]);i++){
  Board c[MAXC];int n=choices(&b,endlessPiece(&rng),c),at;if(!n){b=clean((Board){0});continue;}
  double v[MAXC],best=-INFINITY,sum=0;Cache h;float q,l;for(int j=0;j<n;j++){v[j]=c[j].finished?dead():c[j].score-b.score+valueOf(c+j,&q,&l,&h);best=fmax(best,v[j]);}
  for(int j=0;j<n;j++)sum+=exp((v[j]-best)/T);
  double u=uniform(&luck)*sum;for(at=0;at<n-1&&u>=exp((v[at]-best)/T);at++)u-=exp((v[at]-best)/T);
  b=c[at].finished?clean((Board){0}):clean(c[at]);if(i%10!=9)continue;
  Board m=turnedRound(&b);double w[2],f[2],came[2]={0};int gone;for(int k=0;k<2;k++){w[k]=valueOf(k?&m:&b,&q,&l,&h);f[k]=ofF(&h);for(int g=0;g<plays;g++)came[k]+=playOut(k?m:b,(uint64_t)i*131+g+atoi(a[3])*7919,&gone);}
  put(&b);printf(",%d,%.7g,%.7g,%.4f,%.4f,%.3f,%.3f\n",maxHeight(&b),w[0],w[1],f[0],f[1],came[0]/plays,came[1]/plays);
 }
}
// What a review says the careless player's moves cost, in F, when the same player keeps its well on the right, on the left, and either with every board valued
// both ways round and the better taken.
static double view(const Board *b,int both,double *f){
 Cache c;float q,l;double v=valueOf(b,&q,&l,&c);*f=ofF(&c);if(!both)return v;
 Board m=turnedRound(b);double w=valueOf(&m,&q,&l,&c);if(w>v){v=w;*f=ofF(&c);}return v;
}
static double charge(const Board *b,int piece,const Board *played,int both,int *found,Board *first){
 Board c[MAXC],z,o[MAXC];int n=choices(b,piece,c),at=-1;double v[MAXC],f,top=-INFINITY,mine=0,topF=0,mineF=0;
 for(int i=0;i<n;i++){v[i]=c[i].finished?dead():c[i].score-b->score+view(c+i,both,&f);if(!memcmp(c[i].rows,played->rows,sizeof c[i].rows))at=i;}
 *found=at>=0;if(at<0)return 0;
 for(int k=0,in=0;k<4;k++){
  int j=0;if(k<3){if(k>=n)continue;for(int i=1;i<n;i++)if(v[i]>v[j])j=i;v[j]=-INFINITY;in|=j==at;}else{if(in)break;j=at;}
  double sum=0,far=0,made=c[j].score-b->score;if(c[j].finished){sum=7*dead()/DISCOUNT;made=0;}
  else{z=clean(c[j]);for(int q=0;q<7;q++){int m=choices(&z,q,o);double best=dead(),g=0;for(int i=0;i<m;i++)if(!o[i].finished){double w=o[i].score-z.score+view(o+i,both,&f);if(w>best){best=w;g=(o[i].score-z.score)/1200.+f;}}sum+=best;far+=g;}}
  double w=made+DISCOUNT*sum/7;f=made/1200+far/7;if(j==at){mine=w;mineF=f;}if(w>top){top=w;topF=f;if(first)*first=c[j];}
 }
 return mine>=top||topF<mineF?0:topF-mineF;
}
static void wells(char **a){
 static const int other[7]={0,1,3,2,5,4,6};ENDLESS(rng,atoi(a[3]));Pieces luck={(uint32_t)atoi(a[3])*2654435761u};double T=atof(a[5]);Board b=clean((Board){0});
 for(long i=0;i<atol(a[4]);i++){
  int piece=endlessPiece(&rng);Board c[MAXC];int n=choices(&b,piece,c),at,ok[3];if(!n){b=clean((Board){0});continue;}
  double v[MAXC],best=-INFINITY,sum=0;Cache h;float q,l;for(int j=0;j<n;j++){v[j]=c[j].finished?dead():c[j].score-b.score+valueOf(c+j,&q,&l,&h);best=fmax(best,v[j]);}
  for(int j=0;j<n;j++)sum+=exp((v[j]-best)/T);
  double u=uniform(&luck)*sum;for(at=0;at<n-1&&u>=exp((v[at]-best)/T);at++)u-=exp((v[at]-best)/T);
  if(!c[at].finished){Board m=turnedRound(&b),to=turnedRound(c+at);double x=charge(&b,piece,c+at,0,ok,0),y=charge(&m,other[piece],&to,0,ok+1,0),z=charge(&m,other[piece],&to,1,ok+2,0);if(ok[0]&&ok[1]&&ok[2])printf("%d,%.5g,%.5g,%.5g\n",maxHeight(&b),x,y,z);}
  b=c[at].finished?clean((Board){0}):clean(c[at]);
 }
}
static void review(void){
 char from[80],to[80];int piece;
 while(scanf(" %60[^,],%d,%60s",from,&piece,to)==3){
  Board b=fromRows(from),o=fromRows(to);int one,two;double x=charge(&b,piece,&o,0,&one,0),y=charge(&b,piece,&o,1,&two,0);printf("%d,%.5g,%.5g\n",maxHeight(&b),one?x:-1,two?y:-1);
 }
}
static void moveAs(const Board *b,int piece,Board *o,int left){ // the model with the app's search, as it is or kept on the left
 if(left){Board m=turnedRound(b),a,t;moveOn(&m,otherWay[piece],&a);if(!a.finished&&turnedFor(b,piece,&a,&t)){*o=clean(t);return;}}
 moveOn(b,piece,o);}
static int cellsOf(const Board *b){int n=0;for(int y=0;y<20;y++)n+=__builtin_popcount(b->rows[y]);return n;}
static double onFrom(Board b,uint64_t seed,int left,double *died){ // Tetrises in the next 100 pieces
 LongPieces rng={mix64(seed)};int made=0;if(b.finished){++*died;return 0;}b=clean(b);
 for(int t=0;t<100;t++){Board o;moveAs(&b,endlessPiece(&rng),&o,left);if(o.finished){++*died;break;}made+=cellsOf(&o)-cellsOf(&b)==-36;b=o;}
 return made;}
static int depth(const Board *b,int x){int y=0;while(y<20&&!(b->rows[y]>>(9-x)&1))y++;return y;}
static void sides(char **a){
 static const int mark[6]={0,2,7,20,40,60};int seed=atoi(a[3]),spoil=getenv("SPOIL")?atoi(getenv("SPOIL")):16,plays=getenv("PLAYS")?atoi(getenv("PLAYS")):1,left=getenv("LEFT")!=0&&atoi(getenv("LEFT"));long episodes=atol(a[4]);FILE *f=fopen(a[5],"wb"),*spots=getenv("SPOTS")?fopen(getenv("SPOTS"),"w"):0;assert(f);
 ENDLESS(rng,seed);Pieces luck={(uint32_t)seed*2654435761u};Board b=clean((Board){0});for(int i=0;i<200;i++){Board o;moveAs(&b,endlessPiece(&rng),&o,left);b=o.finished?clean((Board){0}):o;}
 for(long e=0;e<episodes;e++){
  for(int i=(int)(uniform(&luck)*(spoil+1));i>0;i--){Board c[MAXC];int n=choices(&b,endlessPiece(&rng),c);if(!n)break;Board o=c[(int)(uniform(&luck)*n)];if(o.finished)break;b=clean(o);}
  for(int t=0,m=0;t<=60;t++){
   if(mark[m]==t){float x[9+D];Cache c;float q,l;valueOf(&b,&q,&l,&c);x[0]=e;x[1]=t;x[2]=maxHeight(&b);x[3]=cellsOf(&b);x[4]=buried(&b);x[5]=q;x[6]=l;memcpy(x+9,c.sum,D*sizeof(float));
    double made[2]={0},died[2]={0};for(int g=0;g<plays;g++)for(int k=0;k<2;k++)made[k]+=onFrom(b,((uint64_t)seed<<40)+e*1009+m*101+g,k,died+k)/plays;
    if(spots){for(int r=0;r<20;r++)fprintf(spots,"%03x",b.rows[r]);fprintf(spots,",%d\n",left);}
    x[7]=made[0];x[8]=died[0]/plays;fwrite(x,sizeof(float),9+D,f);printf("%ld,%d,%d,%d,%.5g,%.4f,%.3f,%.3f,%.3f,%.3f\n",e,left,maxHeight(&b),depth(&b,0)>depth(&b,9),l,ofF(&c),made[0],died[0]/plays,made[1],died[1]/plays);m++;}
   Board o;moveAs(&b,endlessPiece(&rng),&o,left);if(o.finished){b=clean((Board){0});break;}b=o;
  }
 }
 fclose(f);if(spots)fclose(spots);}
static void from(char **a){
 char rows[80];int plays=getenv("PLAYS")?atoi(getenv("PLAYS")):4;
 for(long i=0;scanf(" %60[0-9a-f]%*[^\n]",rows)==1;i++){
  Board b=fromRows(rows);double made[2]={0},died[2]={0};for(int g=0;g<plays;g++)for(int k=0;k<2;k++)made[k]+=onFrom(b,((uint64_t)atoi(a[3])<<40)+i*101+g,k,died+k)/plays;
  printf("%d,%.3f,%.3f,%.3f,%.3f\n",maxHeight(&b),made[0],died[0]/plays,made[1],died[1]/plays);}}
static void led(char **a){
 ENDLESS(rng,atoi(a[3]));Board b=clean((Board){0});int left=getenv("LEFT")!=0&&atoi(getenv("LEFT"));
 for(long i=0;i<atol(a[4]);i++){int p=endlessPiece(&rng);Board o;moveAs(&b,p,&o,left);if(o.finished){b=clean((Board){0});continue;}put(&b);printf(",%d,",p);put(&o);putchar('\n');b=o;}}
static void dear(char **a){
 char from[80],to[80];int piece,plays=getenv("PLAYS")?atoi(getenv("PLAYS")):4;double least=getenv("DEAREST")?atof(getenv("DEAREST")):.02;uint64_t seed=(uint64_t)atoi(a[3])<<40;
 for(long i=0;scanf(" %60[^,],%d,%60s",from,&piece,to)==3;i++){
  Board b=fromRows(from),o=fromRows(to),best=b;int one,two;double x=charge(&b,piece,&o,0,&one,&best),y=charge(&b,piece,&o,1,&two,0),cost=0;if(!one||!two)continue;int out=x>=least;
  if(out){double made[2][2]={{0}},gone=0;for(int g=0;g<plays;g++)for(int s=0;s<2;s++)for(int k=0;k<2;k++)made[s][k]+=onFrom(s?o:best,seed+i*101+g,k,&gone)/plays;
   double was[2];const Board *l[2]={&best,&o};for(int s=0;s<2;s++)was[s]=fmax(made[s][0],made[s][1])+(!l[s]->finished&&cellsOf(l[s])-cellsOf(&b)==-36);cost=was[0]-was[1];}
  printf("%d,%.5g,%.5g,%.4f,%d\n",maxHeight(&b),x,y,cost,out);}}
int main(int argc,char **argv){
 assert(argc>=3&&getenv("PRICE"));initTables();initBasis();FILE *f=fopen(argv[2],"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.target,&slow);
 setPrice(atof(getenv("PRICE")));refresh();deeper();if(getenv("HEAD")){FILE *g=fopen(getenv("HEAD"),"rb");assert(g&&fread(head,4,D+1,g)==D+1);fclose(g);heads=1;}
 if(getenv("SEARCH"))keepBest=atoi(getenv("SEARCH"));
 if(!strcmp(argv[1],"show"))show();else if(!strcmp(argv[1],"review"))review();else if(!strcmp(argv[1],"forecast"))follow100(argv);else if(!strcmp(argv[1],"mirror"))mirror(argv);else if(!strcmp(argv[1],"careless"))careless(argv);else if(!strcmp(argv[1],"turned"))bothWays(argv);else if(!strcmp(argv[1],"wells"))wells(argv);else if(!strcmp(argv[1],"sides"))sides(argv);else if(!strcmp(argv[1],"led"))led(argv);else if(!strcmp(argv[1],"from"))from(argv);else if(!strcmp(argv[1],"dear"))dear(argv);else return 2;
}
