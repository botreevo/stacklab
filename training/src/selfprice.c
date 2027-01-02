/* both.c with a price on dying that finds its own level: what a life is worth, the player's own Tetrises per life.

   selfprice run SEED UPDATES FALL KEEP PRICE FROM     resumable: the same command carries on

   Build with TETRIS_ONLY=1 (without it, a life's worth is in points). PRICE is where the price starts. FROM is
   scratch, survivor:MODEL (a live.c network, as in both.c) or both:MODEL (both outputs kept). With DIAL=n (net.h) the
   network learns every price at once, needs ADAPT=0, and PRICE is only the one measured in the log. dial:MODEL begins
   from a network for one price, which plays exactly as before until it learns to use the dial. race340:MODEL
   begins from a network for races of 340 pieces, and redial:LOW:HIGH:MODEL from a dial network with another range.
   FREEZE=1 in the environment trains only the dial's inputs and the risk output.
   In the environment: LOSS=mean fits the mean risk and not the log's (see riskSlope). ADAPT=0 keeps the price
   fixed, but still measures.

   TANDEM=1 in the build: networks learn by playing in pairs. See tandem.h.

   LEFT=.25 plays a quarter of the training games as a player that keeps its well on the left: see both.c.

   PAIRS=file teaches close calls that were played out for real beside self-play: see pairlesson.h.

   STARTS=file sends training games to given boards: at every update STARTS_EACH (6) of them, on average, go on from one drawn evenly
   from the file, rows first on each line (20 x 3 hex digits, from the top), with fresh pieces. Games in a random spell or on the bank's
   boards stay where they are. The draws hang on the seed and the update alone, so nothing more is saved.

   NOISE=x damages the learning network now and then, so it has to learn things again and new ones get room: after every NOISE_EVERY
   (5,000) updates each weight gets noise of x times the usual size of its layer's weights. Biases of the two outputs are spared.
   The slow copy that plays follows within some hundred updates. The draws hang on the seed and the update alone.

   SOUGHT=k in the environment learns from, and trains in, the play of the player that searches: see both.c.

   AIM=.4 in the environment holds the player at that Tetris rate (the share of lines cleared as Tetrises) instead: every
   100 updates the price rises while clean play is above it and falls while below, by 2% a point and at most a factor of
   2 in 500 updates. From random weights the price then starts low and climbs as the player gets better.
   GAIN=6 makes that 6% a point, for high rates, which answer the price more weakly. LEAST=10 lets the price fall to 10
   Tetrises, where it otherwise stops at 300.

   AVERAGES=1000,3000 keeps slow averages of the playing network's weights, over about that many updates, from update
   AVERAGES_FROM (1000). Training never uses them, so it is the same with or without. They are saved beside each
   model- file, as avg-SEED-UPDATE-LENGTH-PRICE.bin.

   TRAIN_RATE and TRAIN_STOP in the environment, and -DAVERAGE=n for the models saved, are live.c's. With them it can share
   its first part with other goals (together.h, tools/together.sh); a build with TOGETHER=1 leaves learner.bin at a stop.

   Training games are full of random spells, so their deaths say nothing about real play. Beside them, the
   playing network plays Clean pieces an update in games with no spells, each from empty until it dies.
   A life's worth is points per piece over deaths per piece. Deaths are too rare to count alone, so
     deaths per piece = c * (mean predicted risk) * (1-DISCOUNT)/DISCOUNT,
     c = (deaths seen + Prior) / (deaths predicted + Prior),
   where in steady play a calibrated network has c = 1. Points and risk are averaged over a half-life of Quick
   updates and c over Slow. Every 100 updates the price goes a tenth of the way to the estimate, on a log scale,
   and by at most a factor of 2 in 1,000 updates, between Least and Most. */
#define TESTING
#define WITH_RATES // both.c's rate table and toCome
#include <stddef.h>
#include "both.c"
#undef TESTING
enum {Games=8,Clean=496,Quick=1000,Slow=4000};
static const double Prior=3,Most=1200*3e6,AimMost=1200*4e7;
static double Least=1200*300.,gain=2;
static struct {Board b[Games];LongPieces rng[Games];double pieces,points,risk,seen,expected,price;long total,died,tetrises;} m;
// RISKY=n in the environment: n times an update, on average, a training game not in a spell jumps to a risky board
// that clean play reached. The last Held of them are kept for each unit of log risk down to -Levels, and a jump
// picks a level evenly, so boards about to die come up as often as the far commoner uneasy ones.
enum {Levels=8,Held=256};
static double risky;static struct {Board b[Levels][Held];long n[Levels];Pieces dice;long jumps;} store;
static void jump(void){
 for(int j=0;j<Streams;j++){
  if(uniform(&store.dice)*Streams>=risky)continue;
  int l=(int)(uniform(&store.dice)*Levels);long n=store.n[l]<Held?store.n[l]:Held;double u=uniform(&store.dice);
  if(spoil[j]||!n)continue;
  live[j]=store.b[l][(int)(u*n)];store.jumps++;
 }
}
static Board *starts;static int startCount;static double startEach=6;
static void openStarts(const char *path){
 FILE *f=fopen(path,"r");assert(f);char x[80];int room=0;
 while(fscanf(f," %60[0-9a-f]%*[^\n]",x)==1){if(startCount==room)starts=realloc(starts,(room=room*2+1024)*sizeof *starts);assert(strlen(x)==60);starts[startCount++]=callBoard(x);}
 assert(feof(f)&&startCount);fclose(f);if(getenv("STARTS_EACH"))startEach=atof(getenv("STARTS_EACH"));fprintf(stderr,"%d boards to start from, %g an update\n",startCount,startEach);
}
static void sendOff(unsigned seed,long update){
 Pieces dice={mix64(mix64(seed+0x57a7ull)+update)};
 for(int j=bankStreams;j<Streams;j++){int go=uniform(&dice)*(Streams-bankStreams)<startEach;double u=uniform(&dice);if(go&&!spoil[j])live[j]=starts[(int)(u*startCount)];}
}
static double noise;static long noiseEvery=5000;
static void blur(float *w,int n,Pieces *dice){ // normal noise of `noise` times the root mean square
 double sum=0;for(int i=0;i<n;i++)sum+=(double)w[i]*w[i];
 for(int i=0;i<n;i++){double u=uniform(dice),v=uniform(dice);w[i]+=noise*sqrt(sum/n)*sqrt(-2*log(1-u))*cos(2*3.14159265358979*v);}
}
static void damage(unsigned seed,long update){
 Pieces dice={mix64(mix64(seed+0xb1a5ull)+update)};
#define LAYER(x,spared) blur((float*)&s.net.x,sizeof s.net.x/sizeof(float)-(spared),&dice);
#if SPATIAL && !SEES && !ATTENTION
 LAYER(kernel,0)LAYER(conv,0)LAYER(rows,0)LAYER(cols,0)LAYER(dense,0)LAYER(residual,0)LAYER(out,1)LAYER(win,1)
#else
 assert(!"NOISE is for the ordinary rows-and-columns network");
#endif
#undef LAYER
 build(&s.net,&online);
}
static struct {Net sum[2];} averaged;static double lengths[2];static int averages;static long averagesFrom=1000;
static void slowAverage(long update){
 enum {Floats=sizeof(Net)/sizeof(float)};const float *now=(const float*)&s.target;if(update<averagesFrom)return;
 for(int k=0;k<averages;k++){float *a=(float*)&averaged.sum[k],x=update==averagesFrom?1:1/lengths[k];for(int i=0;i<Floats;i++)a[i]+=x*(now[i]-a[i]);}
}
static void saveAverages(unsigned seed,long update){
 for(int k=0;k<averages&&update>=averagesFrom;k++){char name[100];sprintf(name,"avg-%u-%ld-%.0f-%.0f.bin",seed,update,lengths[k],price);FILE *f=fopen(name,"wb");assert(f&&fwrite(&averaged.sum[k],sizeof(Net),1,f)==1&&!fclose(f));}
}
// CORRECT=a in the environment weights each training board by (how often clean play meets boards of its risk / how often
// training does) to the power a, for both outputs. So the bank and the random spells can visit risky boards often, for
// detail, without making ordinary ones matter less: 0 is no correction, 1 a full one. Boards are split where their
// forecast log risk crosses -9, -6 and -3. Shares are kept over a half-life of Slow updates, and the weights of a
// batch average 1.
enum {Regions=4};
static double corrects;static struct {double clean[Regions],train[Regions],weight[Regions];} regions;
static int region(double risk){return risk<-9?0:risk<-6?1:risk<-3?2:3;}
static void correct(void){
 static int at[N];double slowly=exp2(-1./Slow),clean=0,train=0,sum=0;
 for(int k=0;k<Regions;k++)regions.train[k]*=slowly;
 for(int i=0;i<N;i++){Cache c;forward(&buf[i].b,&s.target,&slow,&c);regions.train[at[i]=region(logit(&s.target,&c))]++;}
 for(int k=0;k<Regions;k++){clean+=regions.clean[k]+.5;train+=regions.train[k]+.5;}
 for(int k=0;k<Regions;k++)regions.weight[k]=pow((regions.clean[k]+.5)/clean/((regions.train[k]+.5)/train),corrects);
 for(int i=0;i<N;i++)sum+=regions.weight[at[i]];
 for(int i=0;i<N;i++)buf[i].weight=regions.weight[at[i]]*N/sum;
}
static void measure(void){
 double quick=exp2(-1./Quick),slowly=exp2(-1./Slow);
 if(corrects)for(int k=0;k<Regions;k++)regions.clean[k]*=slowly;
 m.pieces*=quick;m.points*=quick;m.risk*=quick;m.seen*=slowly;m.expected*=slowly;
#if THREADS>1 // the games don't touch each other, so each is played through first and counted below
 static struct {Board b,a;Pair x;} play[Clean];
 EACH(g,Games,"omp for schedule(dynamic,1)"){
  Board b=m.b[g];
  for(int i=g;i<Clean;i+=Games){
   b.horizon=1;Base base;Cache c;ready(&b,&s.target,&slow,&base,&c);play[i].b=b;
   play[i].x=seek(&b,nextLongPiece(m.rng+g),&base,&play[i].a);
   b=play[i].a;if(b.finished)b=(Board){0};b.score=b.linesCleared=b.tetrises=0;
  }
 }DONE
#endif
 for(int i=0;i<Clean;i++){
  int g=i%Games;
#if THREADS>1
  Board b=play[i].b,a=play[i].a;Pair x=play[i].x;
#else
  Board b=m.b[g],a;b.horizon=1;Base base;Cache c;ready(&b,&s.target,&slow,&base,&c);
#if LUCKY
  if(!g)ask(m.b,Streams,0,Games,Games);
  double odds[7],left=luckOdds(&b,asked[Streams+g],odds);int piece=luckDeal(odds);
  Pair x=seek(&b,piece,&base,&a);a.saved=left;watch(Streams+g,&b,a.score>b.score,a.finished,0);
#else
  Pair x=seek(&b,nextLongPiece(m.rng+g),&base,&a);
#endif
#endif
  m.pieces++;m.total++;
  if(a.finished){m.seen++;m.died++;m.b[g]=(Board){0};continue;}
  if(corrects)regions.clean[region(x.risk)]++;
  double r=exp(x.risk)*(1-DISCOUNT)/DISCOUNT;m.risk+=r;m.expected+=r;
  m.points+=a.score-b.score;m.tetrises+=a.linesCleared==4;
  a.score=a.linesCleared=a.tetrises=0;m.b[g]=a;
  if(risky&&x.risk>-Levels){int l=(int)-x.risk;store.b[l][store.n[l]++%Held]=a;}
 }
}
// TRACE=x in the environment: each target takes x of what follows from the target of the board actually reached
// next, and the rest from the network's forecast. A forecast of the landing just picked is too rosy, as it was
// picked for looking good, and one-step targets hand that on at every step. With the trace, real deaths reach
// back about 1/(1-x) pieces directly. That is noisy, so it needs LOSS=mean, which settles on the mean of the
// noise. The trace stops where a random spell chose the move, and at the end of the batch.
static double trace;
static void collectTraced(void){
 static struct {double q,r,points;int on,dead;} step[N];static Pair kept[7];
 for(int i=0;i<N;i++){
  int j=cursor;cursor=(cursor+1)%Streams;Board b=live[j];b.horizon=1;b.finished=0;
  Base base;Cache scratch;ready(&b,&s.target,&slow,&base,&scratch);
  Board next[7];double q=0,r=0;
  for(int p=0;p<7;p++){kept[p]=pick(&b,p,&s.target,&slow,&base,next+p);q+=kept[p].points;r+=exp(kept[p].risk);reward+=(next[p].score-b.score)/7.;}
  buf[i].b=b;buf[i].weight=1;step[i].q=q/7;step[i].r=r/7;heightSum+=maxHeight(&b);
  int piece=nextPiece(&stream[j]);long before=spoiled;live[j]=follow(b,next[piece],piece,j,log(DISCOUNT*r/7));
  step[i].on=spoiled==before;step[i].dead=next[piece].finished;step[i].points=(next[piece].score-b.score)*.001;
 }
 for(int i=N;i--;){
  double q=step[i].q,r=step[i].r,x=trace;
  if(step[i].on&&step[i].dead){r+=x*(1-r);q+=x*(0-q);}
  else if(step[i].on&&i+Streams<N){r+=x*(exp(buf[i+Streams].alive)-r);q+=x*(step[i].points+buf[i+Streams].y-q);}
  buf[i].y=DISCOUNT*q;buf[i].alive=log(DISCOUNT*r);assert(isfinite(buf[i].y)&&isfinite(buf[i].alive));
 }
}
static double aim;static struct {double pieces,tetrises;} lately; // for AIM: clean play, over a half-life of Recent updates
enum {Recent=200};
static double calibration(void){return (m.seen+Prior)/(m.expected+Prior);}
static double worth(void){return m.points/(m.risk*calibration());}
static void adjust(void){
 if(aim){double most=log(2)/5,step=gain*(10*lately.tetrises/lately.pieces-aim);price=fmin(AimMost,fmax(Least,price*exp(fmin(most,fmax(-most,step)))));return;} // .4 lines a piece
 double step=.1*log(fmax(worth(),1e-9)/price),most=log(2)/10;
 price=fmin(Most,fmax(Least,price*exp(fmin(most,fmax(-most,step)))));
}
static void begin(const char *from){
 const char *model=strrchr(from,':');
 if(model){
#if TOLD
  readNet(model+1,&s.net); // from before TOLD's inputs, if need be
#else
  FILE *f=fopen(model+1,"rb");assert(f);
#if SPATIAL && INPUTS>16
  // A network from before the clock's inputs: they begin at nothing.
  enum {Before=offsetof(Net,dense)+(Spatial+16)*D*sizeof(float),New=(INPUTS-16)*D*sizeof(float),After=sizeof(Net)-Before-New};
  fseek(f,0,SEEK_END);long size=ftell(f);rewind(f);
  if(size==(long)(sizeof(Net)-New)){memset(&s.net,0,sizeof s.net);assert(fread(&s.net,Before,1,f)==1&&fread((char*)&s.net+Before+New,After,1,f)==1);}else
#endif
  assert(fread(&s.net,sizeof(Net),1,f)==1);
  assert(fgetc(f)==EOF);fclose(f);
#endif
 }
 if(!strncmp(from,"survivor:",9)){
  float bias=START;
#if SPATIAL
  bias+=s.net.out[D];
#endif
  for(int j=0;j<Last;j++)s.net.win[j]=s.net.out[j];
  memset(s.net.out,0,sizeof s.net.out);s.net.win[Last]=bias;
 }else if(!strcmp(from,"scratch"))s.net.win[Last]=START;
 else assert(!strncmp(from,"both:",5)||!strncmp(from,"dial:",5)||!strncmp(from,"race",4)||!strncmp(from,"redial:",7)||!strncmp(from,"clocked:",8));
 if(!strncmp(from,"clocked:",8)){ // clocked:MODEL, a race network paid for Tetrises. On the clock it plays as before, off it as with a full clock
#if CLOCKED && RACING && SPATIAL
  memcpy(s.net.dense[Spatial+16],s.net.dense[Spatial],16*sizeof s.net.dense[0]);memset(s.net.dense[Spatial],0,16*sizeof s.net.dense[0]);
  memset(s.net.win,0,sizeof s.net.win);s.net.win[Last]=START;
#else
  assert(!"build with CLOCKED and RACING");
#endif
 }
 if(!strncmp(from,"race",4)){ // raceN:MODEL, a points network with N pieces on its clock, held at N - 1. Its risk begins at START.
#if SPATIAL
  int n=atoi(from+4);assert(n>1);float left[16],now[16],all[D]={0};clockAt(n-1,n,left);clockInputs(1,now);
  for(int j=0;j<16;j++)for(int k=0;k<D;k++){all[k]+=left[j]*s.net.dense[Spatial+j][k];s.net.dense[Spatial+j][k]=0;}
  memcpy(s.net.dense[Spatial+15],all,sizeof all);memset(s.net.win,0,sizeof s.net.win);s.net.win[Last]=START;
#else
  assert(!"rows and columns only");
#endif
 }
 if(!strncmp(from,"redial:",7)){ // redial:LOW:HIGH:MODEL, a dial network whose dial went from LOW to HIGH, in points
#if DIAL && SPATIAL
  // Refit the dial's weights to give the same sums at every setting of this dial. Outside the old one, its nearest end.
  enum {K=16,Points=400};double low,high,a[K][K+D]={{0}};assert(sscanf(from,"redial:%lf:%lf:",&low,&high)==2);
  for(int i=0;i<Points;i++){
   double p=(DIAL_LOW)*pow((DIAL_HIGH)/(DIAL_LOW),i/(Points-1.)),u=2*log(fmin(high,fmax(low,p))/low)/log(high/low)-1;float now[K],old[K]={0};dialInputs(p,now);
   old[0]=u;for(int j=0;j<9;j++){double d=(u-(j-4)/4.)*4;old[1+j]=exp(-.5*d*d);}old[15]=1;
   double want[D]={0};for(int j=0;j<K;j++)for(int k=0;k<D;k++)want[k]+=old[j]*s.net.dense[Spatial+j][k];
   for(int j=0;j<K;j++){for(int k=0;k<K;k++)a[j][k]+=now[j]*now[k]/Points;for(int k=0;k<D;k++)a[j][K+k]+=now[j]*want[k]/Points;}
  }
  for(int j=0;j<K;j++)a[j][j]+=1e-7;
  for(int j=0;j<K;j++)for(int i=0;i<K;i++)if(i!=j){double f=a[i][j]/a[j][j];for(int k=j;k<K+D;k++)a[i][k]-=f*a[j][k];}
  for(int j=0;j<K;j++)for(int k=0;k<D;k++)s.net.dense[Spatial+j][k]=a[j][K+k]/a[j][j];
#else
  assert(!"build with DIAL");
#endif
 }
 // WAS=d: the network looked ahead with DISCOUNT d. Raise the points to about where the present one will put them, for
 // a player making TETRISES (.045) a piece, so that training starts nearer.
 if(getenv("WAS")){double was=1/(1-atof(getenv("WAS"))),is=1/(1-DISCOUNT);s.net.out[Last]+=(is-was)*(getenv("TETRISES")?atof(getenv("TETRISES")):.045)*1.2;}
 if(!strncmp(from,"dial:",5)){ // a finished network for one price, given a dial that does nothing yet
#if DIAL && SPATIAL
  float clock[16],all[D]={0};clockInputs(1,clock);
  for(int j=0;j<16;j++)for(int k=0;k<D;k++){all[k]+=clock[j]*s.net.dense[Spatial+j][k];s.net.dense[Spatial+j][k]=0;}
  memcpy(s.net.dense[Spatial+15],all,sizeof all);
#else
  assert(!"build with DIAL");
#endif
 }
 s.target=s.net;build(&s.net,&online);build(&s.target,&slow);
#if AVERAGE
 average=s.target;
#endif
#if CLOCKED
 if(getenv("HOLD")&&atoi(getenv("HOLD"))){static Net first;first=s.net;held=&first;}
#endif
}
// As keepState in live.c, with the measurements and the price as well.
static void keep(const char *name,Progress p){
 char tmp[100];sprintf(tmp,"%s.tmp",name);m.price=price;
 FILE *f=fopen(tmp,"wb");assert(f&&fwrite(&p,sizeof p,1,f)==1&&fwrite(&m,sizeof m,1,f)==1&&(!risky||fwrite(&store,sizeof store,1,f)==1)&&(!corrects||fwrite(&regions,sizeof regions,1,f)==1)&&(!aim||fwrite(&lately,sizeof lately,1,f)==1)&&(!averages||fwrite(&averaged,sizeof averaged,1,f)==1));
#if LUCKY
 assert(fwrite(&lucky,sizeof lucky,1,f)==1);
#endif
#if RARE
 assert(fwrite(&rare,sizeof rare,1,f)==1);
#endif
 parts(f,1);assert(!fclose(f)&&!rename(tmp,name));
}
#if DIAL
static void drawAsRace(void){ // the share RACE_DRAW of the settings drawn as a race of 10,000 pieces goes through them, from the rate table RATES
 raceShare=atof(getenv("RACE_DRAW"));assert(raceShare>0&&raceShare<=1);readRates(getenv("RATES"));
 for(int n=1;n<=10000;n++){ // a price between two settings is split between them
  double u=log(1200*toCome(n,1)/(DIAL_LOW))/log((DIAL_HIGH)/(DIAL_LOW))*(DIAL-1);u=fmin(DIAL-1,fmax(0,u));int i=u;
  raceOdds[i]+=(1-(u-i))/10000;if(u>i)raceOdds[i+1]+=(u-i)/10000;
 }
 for(int i=0;i<DIAL;i++)if(raceOdds[i])fprintf(stderr,"%.1f Tetrises: %.2f%%\n",dialPrice[2+i]/1200,100*raceOdds[i]);
}
static void drawNear(const char *x){ // NEAR=.5,1e6,1e7: that share of the settings drawn is one worth 1 to 10 million Tetrises a life, each alike. The rest are drawn as ever
 double low,high;int n=0;assert(sscanf(x,"%lf,%lf,%lf",&raceShare,&low,&high)==3&&raceShare>0&&raceShare<=1);
 for(int i=0;i<DIAL;i++)n+=raceOdds[i]=dialPrice[2+i]>=1200*low&&dialPrice[2+i]<=1200*high;
 assert(n);for(int i=0;i<DIAL;i++)raceOdds[i]/=n;
 fprintf(stderr,"%.0f%% of draws from %d settings\n",100*raceShare,n);
}
#endif
#ifndef CHECKING
int main(int argc,char **argv){
 if(argc!=8||strcmp(argv[1],"run")){fprintf(stderr,"usage: %s run SEED UPDATES FALL KEEP PRICE FROM\n",argv[0]);return 2;}
 unsigned seed=strtoul(argv[2],0,10);long updates=atol(argv[3]),fall=atol(argv[4]),every=atol(argv[5]);setPrice(atof(argv[6]));
 const char *loss=getenv("LOSS");meanRisk=loss&&!strcmp(loss,"mean");int adapt=!getenv("ADAPT")||atoi(getenv("ADAPT"));
 if(getenv("FREEZE")&&atoi(getenv("FREEZE"))){assert(DIAL&&SPATIAL);onlyDial=1;}
 if(getenv("TRACE"))trace=atof(getenv("TRACE"));assert(trace>=0&&trace<1&&(!trace||meanRisk));
 if(getenv("AIM"))aim=atof(getenv("AIM"));assert(!aim||(adapt&&aim>0&&aim<1&&!DIAL));
 if(getenv("LEAST"))Least=1200*atof(getenv("LEAST"));if(getenv("GAIN"))gain=atof(getenv("GAIN"));assert(Least>0&&gain>0);
 if(getenv("AVERAGES")){averages=sscanf(getenv("AVERAGES"),"%lf,%lf",lengths,lengths+1);assert(averages>0&&lengths[0]>=1&&(averages<2||lengths[1]>=1));if(getenv("AVERAGES_FROM"))averagesFrom=atol(getenv("AVERAGES_FROM"));}
#if OUTCOMES
 fateWeight=getenv("OUTCOME_WEIGHT")?atof(getenv("OUTCOME_WEIGHT")):0;assert(!getenv("TRACE"));
#endif

#if RARE
 if(getenv("RARE_SHARE"))rareShare=atof(getenv("RARE_SHARE"));assert(rareShare>=0&&rareShare<.5&&!getenv("TRACE"));rare.dice.state=seed^0x4a7e15b3u;
#endif
 if(getenv("NOISE")){noise=atof(getenv("NOISE"));if(getenv("NOISE_EVERY"))noiseEvery=atol(getenv("NOISE_EVERY"));assert(noise>=0&&noise<1&&noiseEvery>0);}
 if(getenv("LEFT")){lefts=atof(getenv("LEFT"));assert(lefts>0&&lefts<=1&&!trace&&!sought&&!DIAL&&!REBORN);}
 if(getenv("PAIRS"))openPairs(getenv("PAIRS"));
 if(getenv("STARTS")){assert(!DIAL&&!(getenv("TRACE")&&atof(getenv("TRACE"))));openStarts(getenv("STARTS"));}
 if(getenv("RISKY"))risky=atof(getenv("RISKY"));
 if(getenv("PLAYED_AT")){playedAt=atof(getenv("PLAYED_AT"));assert(playedAt>0&&!DIAL&&!trace);}
 // RAMP=n: the rate rises from nothing over the first n updates. Adam starts without its averages, so a finished network's first steps are too long.
 long ramp=getenv("RAMP")?atol(getenv("RAMP")):0;
 if(getenv("SOUGHT")){sought=atoi(getenv("SOUGHT"));if(getenv("SOUGHT_ABOVE"))soughtAbove=atof(getenv("SOUGHT_ABOVE"));deeper();assert(sought>0&&!trace&&!DIAL&&!REBORN);}
 if(getenv("CORRECT"))corrects=atof(getenv("CORRECT"));assert(corrects>=0&&corrects<=1);
#if NES
 if(getenv("TRACE")){fprintf(stderr,"TRACE deals evenly\n");return 2;}
#endif
 if(getenv("TILT")){fprintf(stderr,"selfprice does not deal by TILT: use both.c run\n");return 2;}
 init(seed);
#if TANDEM
 tandemOpen(seed);assert(!trace&&!sought&&!lefts&&!playedAt&&!corrects&&!starts);
#endif
#if LUCKY
 luckOpen(seed);assert(!trace&&!sought&&!risky);
#endif
 openBank(seed);assert(!bankStreams||(bankOwn&&!trace&&!risky)); // live.c's bank: BANK_FROM=own only
 chance.state=seed^0x91e10da5u;store.dice.state=seed^0x5bd1e995u;Progress p={0};char resume[80],name[80];
 for(int g=0;g<Games;g++)m.rng[g].state=mix64(900000ull+seed*1000ull+g);
 sprintf(resume,"resume-%u.bin",seed);sprintf(name,"log-%u.csv",seed);FILE *f=fopen(resume,"rb"),*log;
 if(f){
#if CLOCKED
  if(getenv("HOLD")&&atoi(getenv("HOLD")))begin(argv[7]); // for the network held to. The rest is read over it
#endif
  assert(fread(&p,sizeof p,1,f)==1&&fread(&m,sizeof m,1,f)==1&&(!risky||fread(&store,sizeof store,1,f)==1)&&(!corrects||fread(&regions,sizeof regions,1,f)==1)&&(!aim||fread(&lately,sizeof lately,1,f)==1)&&(!averages||fread(&averaged,sizeof averaged,1,f)==1));
#if LUCKY
  assert(fread(&lucky,sizeof lucky,1,f)==1);
#endif
#if RARE
  assert(fread(&rare,sizeof rare,1,f)==1);
#endif
  parts(f,0);assert(fgetc(f)==EOF);fclose(f);price=m.price;
  log=fopen(name,"r+");assert(log&&!ftruncate(fileno(log),p.logged)&&!fseek(log,0,SEEK_END));
 }else{
  begin(argv[7]);log=fopen(name,"w");assert(log);
  fprintf(log,"update,seconds,height,points_error,risk_error,price_tetrises,worth_tetrises,calibration,tetrises_per_piece,predicted_pieces_per_life,clean_pieces,clean_deaths,clean_tetrises%s"
#if LUCKY
   ",push_spent,most_over,worth_sd,forecast,came,forecast_error"
#endif
#if OUTCOMES
   ",outcome_loss,outcome_pull,outcome_mean,value_mean,outcome_dies"
#endif
#if RARE
   ",seeking_moves,first_met,kinds"
#endif
   "\n",callPairs?",pair_gap_error":"");
 }
#if CLOCKED
 if(held)build(held,&heldTable);
#endif
#if DIAL
 assert(!adapt&&!trace&&!risky);
 if(getenv("RACE_DRAW"))drawAsRace();
 if(getenv("NEAR")){assert(!raceShare);drawNear(getenv("NEAR"));}
 if(!p.update){dialLuck.state=seed^0x7a3c91e5u;for(int j=0;j<Streams;j++)live[j].horizon=firstSetting(j);}
#endif
 if(bankStreams&&!bank.filled[0])fillBank();
#if LUCKY
 if(ownJudge)judgeNow();
#endif
 double start=now()-p.seconds,saved=now();
 const float rate=getenv("TRAIN_RATE")?atof(getenv("TRAIN_RATE")):baseRate;const long stop=getenv("TRAIN_STOP")?atol(getenv("TRAIN_STOP")):0;
 if(stop%100){fprintf(stderr,"TRAIN_STOP must be a multiple of 100\n");return 1;}
 while(p.update<updates){
  long r=++p.update,left=updates-r;learningRate=rate*(left>=fall?1:.03+.97*left/fall);if(r<ramp)learningRate*=(double)r/ramp;
  if(risky)jump();
  if(starts)sendOff(seed,r);
#ifdef DROPOUT
  dropAt=r*1000; // so that a run that was stopped draws the same
#endif
  if(noise&&r>1&&(r-1)%noiseEvery==0)damage(seed,r);
#if TANDEM
  tandemStep=(r-1)*N;tandemMeet(r-1);
#endif
  if(trace)collectTraced();else collectBoth();
  if(corrects)correct();
  learnBoth();if(averages)slowAverage(r);
#if AVERAGE
  trail();
#endif
  long before=m.tetrises;measure();
#if LUCKY
  luckNext(r);
#endif
  if(aim){double keep=exp2(-1./Recent);lately.pieces=lately.pieces*keep+Clean;lately.tetrises=lately.tetrises*keep+m.tetrises-before;}
  if(r%100)continue;
  if(adapt)adjust();
#if LUCKY
  if(ownJudge)judgeNow(); // at the new price, as a run carried on from here begins
#endif
  fprintf(log,"%ld,%.1f,%.2f,%.3f,%.3f,%.0f,%.0f,%.3f,%.5f,%.0f,%ld,%ld,%ld",r,now()-start,heightSum/1e5,sqrt(pointsError/1e5),sqrt(riskError/1e5),
   price/1200,worth()/1200,calibration(),m.points/1200/m.pieces,m.pieces/m.risk,m.total,m.died,m.tetrises);
  if(callPairs){fprintf(log,",%.4f",sqrt(callError/callErrors)/1.2);callError=callErrors=0;}
#if LUCKY
  fprintf(log,",%.4f,%.2g,%.4f,%.4f,%.4f,%.4f",lucky.spent/lucky.pieces/luckAdd,lucky.over,lucky.spread/lucky.pieces,lucky.forecast/lucky.judged,lucky.came/lucky.judged,sqrt(lucky.square/lucky.judged));
  lucky.spent=lucky.pieces=lucky.over=lucky.spread=lucky.forecast=lucky.came=lucky.square=lucky.judged=0;
#endif
#if OUTCOMES
  {double mean=0,of=0,die=0;for(int i=0;i<N;i++){for(int k=0;k<=Most15;k++)mean+=k*fated[i][k];die+=fated[i][Dies];of+=buf[i].y/1.2;}
  fprintf(log,",%.4f,%.3f,%.3f,%.3f,%.2g",fateLoss/fateSeen,sqrt(fatePull/fateOwn),mean/N,of/N,die/N);fateLoss=fatePull=fateOwn=0;fateSeen=0;}
#endif
#if RARE
  {int kinds=0;for(int i=0;i<RareKinds;i++)kinds+=rare.met[i]>=1;fprintf(log,",%.4f,%ld,%d",rareMoves/(100.*N),rareNew,kinds);rareMoves=rareNew=0;}if(r%1000==0)rareFade();
#endif
  fputc('\n',log);fflush(log);
  deaths=0;heightSum=reward=pointsError=riskError=0;p.logged=ftell(log);p.seconds=now()-start;
  if(every&&r%every==0){sprintf(name,"model-%u-%ld-%.0f.bin",seed,r,price);save(name);if(averages)saveAverages(seed,r);
#if LUCKY
   sprintf(name,"third-%u-%ld.bin",seed,r);saveThird(name);
#endif
  }
  if(now()-saved>SAVE_EVERY||r==stop){keep(resume,p);saved=now();}
  if(r==stop){
#if TOGETHER
   FILE *f=fopen("learner.bin","wb");assert(f&&fwrite(&s.net,sizeof(Net),1,f)==1&&!fclose(f));
#endif
   fclose(log);return 0;
  }
 }
 if(bankStreams)printf("bank starts %ld, deaths %ld, shelves %d %d %d %d\n",bankStarts,bankDeaths,bank.filled[0],bank.filled[1],bank.filled[2],bank.filled[3]);
 if(risky)printf("%ld jumps\n",store.jumps);
 if(corrects)for(int k=0;k<Regions;k++)printf("region %d: clean %.3g, training %.3g, weight %.3g\n",k,regions.clean[k],regions.train[k],regions.weight[k]);
 fclose(log);if(averages)saveAverages(seed,p.update);sprintf(name,"final-%u-%.0f.bin",seed,price);save(name);
#if LUCKY
 sprintf(name,"third-%u-final.bin",seed);saveThird(name);
#endif
}
#endif
