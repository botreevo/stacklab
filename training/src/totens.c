/* The race to ten Tetrises: make them in the fewest pieces. A top-out loses the whole race: an empty board, all ten to make again.

   totens play PLAYER GO FIRST GAMES      games FIRST on, a line each: game,finished,pieces,Tetrises made,lines cleared otherwise,cells left. A game is one try: it ends at
                                          the last Tetris or a top-out. It starts from an empty board with GO to make. tools/totens.py turns them into pieces to a finish, restarts counted.
   totens train PLAYER SEED UPDATES OUT   self-play from PLAYER: OUT.bin and OUT.rule, the running average of the last updates
   totens rule PLAYER FIRST GAMES OUT     from a counting network, the rule file that makes it a network of the kind below, by GAMES games from each number to go
   BOTH=1: a board is worth what the better of it and its mirror image is, as the network has a favourite side for its well
   SAFE=1: a landing that tops out is never taken while another doesn't
   EXTRA=n: a top-out costs n pieces besides the race that starts over. SHOW=1 prints every board after a landing, and the pieces still expected
   PLAYER is NET.bin:A:B, a network that counts Tetrises, told that A x Tetrises to go + B pieces are left, or NET.bin:FILE.rule, a network of this kind
   totens mess PLAYER SEED BOARDS -       boards after 5 to 25 careless landings: to go, then 20 rows of 3 hex digits. A landing is drawn with chance e^(worth/T), T .3, 1 or 3
   totens costs PLAYER SEED BOARDS PLAYS with FROM: on each of the file's first boards, a random piece's best landing and another at random, both played on PLAYS times on the same pieces,
                                          the best landing at once each time. A line each: board,to go,piece,which (0 best, 1 other),to go after,rows after,value now,one piece further,mean pieces to come,error,
                                          topped out,and the mean difference from the best and its error. RESTART=n (145.5) is what a top-out adds to the pieces that come
   totens pick PLAYER SEED BOARDS - with FROM: every landing of a random piece on the file's first boards: board,to go,piece (IOJLSZT),rows before,rows after,to go after,topped out,
                                          pieces to come now,one piece further (its own pieces only; the mean over seven of 1 + the least after the best reply),picked with LOOK
   FROM=FILE, with play: game n starts on the file's board n (counted round). ODD=1 also counts, at the end of a line: the starting height, landings that topped out although another
   didn't, and moves. DUMP=FILE keeps one board in 8 after a landing: int32 game, pieces so far, to go; then the last hidden sums and the output, for tools/racetrue.py
   FROM=FILE, with train: half the boards played at once start their games on the file's boards, and the rest on empty ones
   LOOK=n: the best n landings are judged again by the mean over all seven next pieces of the best reply, as the app does. 0: the best landing at once

   A network of this kind has the same shape. Its input for pieces left is fed told[Tetrises to go]. If U is what it says of a board, the pieces still expected are
   q x (base[to go] - U). A rule file holds q, then a line for 1 to 10 to go: told, base. With the right bases a counting network is its own first guess.
   Build: -DCAP=340 -DTETRIS_ONLY=1 -DSURVIVAL=0 -DWIDTH=16 -DSPATIAL=1 -DDELTA=2 -DCACHES=2 -DFAST=1 -DSWIFT=1 -DDECAY=0 -DBANDROWS=5 -DROLL=0 -DSLIDING=0 */
#include "zen.c"
enum {Goal=10};
static int racer,told[Goal+1],ahead;static float each=12.9f,base[Goal+1],lost,extra; // racer: a network of this kind. lost: what a top-out is worth to it
static void rule(const char *name){
 FILE *f=fopen(name,"r");assert(f&&fscanf(f,"%f",&each)==1);for(int k=1;k<=Goal;k++)assert(fscanf(f,"%d %f",told+k,base+k)==2&&told[k]>0&&told[k]<=CAP);fclose(f);
}
static void player(const char *text){
 char t[600];snprintf(t,sizeof t,"%s",text);char *c=strchr(t,':');assert(c);*c++=0;FILE *f=fopen(t,"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);
 float A,B;if(sscanf(c,"%f:%f",&A,&B)==2)for(int k=1;k<=Goal;k++){int n=(int)(A*k+B+.5f);told[k]=n<2?2:n>CAP?CAP:n;}else{racer=1;rule(c);}
 build(&s.target,&slow);
}
static float says(Board b,int n){Cache c;b.horizon=n<1?1:n;return cached(&b,&s.target,&c);}
static int both,safe;
static float heard(const Board *b,int n){float y=says(*b,n);return both?fmaxf(y,says(flipped(*b),n)):y;}
static float worthNow(const Board *b,int go){return go?heard(b,told[go])-base[go]:0;} // -pieces to come / q
static void emptyWorth(void){Board b={0};lost=worthNow(&b,Goal)-extra/each;}
// What a landing is worth, in thousands of points or their like. go: to make before it. left: pieces the counting network is told, after it
static float landing(const Board *a,int go,int left){
 if(racer)return a->finished?lost:worthNow(a,go-(a->tetrises>0));
 return .001f*a->score+(a->finished||left<1?0:heard(a,left));
}
static int landings(const Board *b,int piece,int go,int left,Board *a,float *u){
 Board x=*b;x.score=x.linesCleared=x.tetrises=x.finished=0;x.horizon=100;int n=choices(&x,piece,a);
 for(int i=0;i<n;i++)u[i]=landing(a+i,go,left);return n;
}
static float best(const Board *b,int piece,int go,int left,Board *to){
 Board a[MAXC];float u[MAXC];int n=landings(b,piece,go,left,a,u),k=0;if(!n){if(to){*to=*b;to->finished=1;to->tetrises=to->score=0;}return racer?lost:0;}
 if(to&&safe){int live=0;for(int i=0;i<n;i++)live|=!a[i].finished;if(live)for(int i=0;i<n;i++)if(a[i].finished)u[i]=-INFINITY;}
 for(int i=1;i<n;i++)if(u[i]>u[k])k=i;
 if(go==1)for(int i=0;i<n;i++)if(a[i].tetrises)k=i; // done
 if(to&&ahead>1&&!(go==1&&a[k].tetrises)){
  float top=-INFINITY;int pick=k;
  for(int c=0;c<ahead&&c<n;c++){int i=0;for(int j=1;j<n;j++)if(u[j]>u[i])i=j;if(u[i]==-INFINITY)break;u[i]=-INFINITY;
   float v;int then=go-(a[i].tetrises>0);
   if(a[i].finished)v=racer?lost:0;else{v=0;for(int p=0;p<7;p++)v+=best(a+i,p,then,left-1,0)/7;v+=racer?-1/each:.001f*a[i].score;}
   if(v>top){top=v;pick=i;}}
  k=pick;}
 if(to)*to=a[k];return u[k];
}
static int show,odd,careless;static FILE *dump;static int starts;static struct {int go;Board b;} *from;
static Board board60(const char *r){Board b={0};for(int y=0;y<20;y++){int v;assert(sscanf(r+3*y,"%3x",&v)==1);for(int x=0;x<10;x++)if(v>>(9-x)&1)flip(&b,y,x);}return b;}
static void settings(void){
 extra=getenv("EXTRA")?atof(getenv("EXTRA")):0;show=getenv("SHOW")!=0;odd=getenv("ODD")!=0;both=getenv("BOTH")!=0;safe=getenv("SAFE")!=0;if(getenv("DUMP"))assert(dump=fopen(getenv("DUMP"),"wb"));
 if(getenv("FROM")){FILE *f=fopen(getenv("FROM"),"r");assert(f);char r[80];int k;from=malloc(sizeof *from*1000000);while(fscanf(f,"%d %60s",&k,r)==2){from[starts].go=k;from[starts++].b=board60(r);}fclose(f);assert(starts);}
}
static void keep(const Board *b,int g,int t,int go){
 Cache c;Board x=*b;if(both&&says(flipped(x),told[go])>says(x,told[go]))x=flipped(x);x.horizon=told[go];float y=forward(&x,&s.target,&slow,&c);int h[3]={g,t,go};fwrite(h,4,3,dump);fwrite(c.sum,4,D,dump);fwrite(&y,4,1,dump);
}
static void mess(unsigned seed,int many){
 Pieces p={seed};static const float temps[3]={.3f,1,3};
 for(int i=0;i<many;){
  int go=1+i%Goal,m=5+(int)(21*uniform(&p));float T=temps[(int)(3*uniform(&p))];Board b={0};int dead=0;
  while(m--&&!dead){Board a[MAXC];float u[MAXC];int n=landings(&b,nextPiece(&p),go,told[go]-1,a,u);double top=-1e9,sum=0;for(int j=0;j<n;j++)if(u[j]>top)top=u[j];
   for(int j=0;j<n;j++)sum+=exp((u[j]-top)/T);double r=uniform(&p)*sum;int k=0;for(;k<n-1;k++)if((r-=exp((u[k]-top)/T))<0)break;b=a[k];dead=b.finished;b.score=b.linesCleared=b.tetrises=0;}
  if(dead)continue;printf("%d ",go);for(int y=0;y<20;y++)printf("%03x",b.rows[y]);puts("");i++;}
}
static void play1(int go,long first,int games){
 for(int g=0;g<games;g++){
  Pieces p={(unsigned)(first+g)*2654435761u+1};Board b={0};int k=go,t=0,other=0,cells=0,dead=0;careless=0;if(from){b=from[(first+g)%starts].b;k=from[(first+g)%starts].go;}int began=k,high=maxHeight(&b);
  while(k&&!dead&&t<20000){Board a;int piece=nextPiece(&p);best(&b,piece,k,told[k]-1,&a);t++;dead=a.finished;if(odd&&dead){Board z[MAXC];float u[MAXC];int n=landings(&b,piece,k,told[k]-1,z,u);for(int i=0;i<n;i++)if(!z[i].finished){careless++;break;}}if(a.tetrises)k--;else other+=a.linesCleared;b=a;if(dump&&k&&!dead&&(first+g+t)%8==0)keep(&b,first+g,t,k);if(show){printf("piece %d, %d to go, expected %.3f%s\n",t,k,k&&racer?-worthNow(&b,k)*each:0,dead?", topped out":"");for(int y=0;y<20;y++)if(b.rows[y]){for(int x=0;x<10;x++)putchar(getCell(&b,y,x)?'#':'.');puts("");}}}
  for(int y=0;y<20;y++)cells+=__builtin_popcount(b.rows[y]);
  printf("%ld,%d,%d,%d,%d,%d",first+g,!k,t,began-k,other,cells);if(odd)printf(",%d,%d",high,careless);puts("");
 }
}
static void costs(unsigned seed,int boards,int plays){
 float restart=getenv("RESTART")?atof(getenv("RESTART")):145.5f;Pieces p={seed};assert(starts>=boards&&racer);double *came[2]={malloc(8*plays),malloc(8*plays)};
 for(int i=0;i<boards;i++){
  Board b=from[i].b,a[MAXC];float u[MAXC];int k=from[i].go,piece=nextPiece(&p),n=landings(&b,piece,k,0,a,u),top=0,live=0,at[2];
  for(int j=0;j<n;j++){if(a[j].finished)u[j]=-INFINITY;else live++;if(u[j]>u[top])top=j;}
  if(live<2)continue;int r=(int)(uniform(&p)*(live-1));at[0]=top;for(int j=0;j<n;j++)if(j!=top&&!a[j].finished&&!r--){at[1]=j;break;}
  for(int w=0;w<2;w++){
   Board z=a[at[w]];int then=k-(z.tetrises>0);double sum=0,sq=0,ds=0,dq=0,die=0,far=0;
   if(then)for(int q=0;q<7;q++)far+=1/7.-each*best(&z,q,then,0,0)/7;
   for(int g=0;g<plays;g++){Pieces x={(seed*1000003u+i*4099u+g)*2654435761u+1};Board c=z;int go=then,t=0,dead=0;while(go&&!dead&&t<20000){Board to;best(&c,nextPiece(&x),go,0,&to);t++;dead=to.finished;if(to.tetrises)go--;c=to;}
    came[w][g]=t+dead*restart;die+=dead;sum+=came[w][g];sq+=came[w][g]*came[w][g];double d=came[w][g]-came[0][g];ds+=d;dq+=d*d;}
   printf("%d,%d,%d,%d,%d,",i,k,piece,w,then);for(int y=0;y<20;y++)printf("%03x",z.rows[y]);
   printf(",%.4f,%.4f,%.3f,%.3f,%.4f,%.3f,%.3f\n",-each*u[at[w]],far,sum/plays,sqrt((sq/plays-sum/plays*sum/plays)/(plays-1)),die/plays,ds/plays,sqrt((dq/plays-ds/plays*ds/plays)/(plays-1)));
  }fflush(stdout);}
}
static void pick(unsigned seed,int boards){
 Pieces p={seed};assert(starts>=boards&&racer);
 for(int i=0;i<boards;i++){
  Board b=from[i].b,a[MAXC],to;float u[MAXC];int k=from[i].go,piece=nextPiece(&p),n=landings(&b,piece,k,0,a,u);best(&b,piece,k,0,&to);
  for(int j=0;j<n;j++){
   int then=k-(a[j].tetrises>0);double far=0;if(a[j].finished)far=-each*lost;else if(then)for(int q=0;q<7;q++){float v=best(a+j,q,then,0,0);far+=(1-each*v)/7;}
   printf("%d,%d,%d,",i,k,piece);for(int y=0;y<20;y++)printf("%03x",b.rows[y]);putchar(',');for(int y=0;y<20;y++)printf("%03x",a[j].rows[y]);
   printf(",%d,%d,%.6f,%.6f,%d\n",then,a[j].finished,-each*u[j],far,!memcmp(a[j].rows,to.rows,sizeof to.rows)&&a[j].finished==to.finished);}
 }
}
static void makeRule(long first,int games,const char *out){
 double pieces[Goal+1]={0},dead[Goal+1]={0};
 for(int k=1;k<=Goal;k++)for(int g=0;g<games;g++){Pieces p={(unsigned)(first+g)*2654435761u+1};Board b={0};int go=k,d=0;while(go&&!d){Board a;best(&b,nextPiece(&p),go,told[go]-1,&a);pieces[k]+=1./games;d=a.finished;if(a.tetrises)go--;b=a;}dead[k]+=(double)d/games;}
 double whole=pieces[Goal]/(1-dead[Goal]);Board empty={0};FILE *f=fopen(out,"w");assert(f);fprintf(f,"%g\n",each);
 for(int k=1;k<=Goal;k++){double all=pieces[k]+dead[k]*whole;fprintf(f,"%d %.6f\n",told[k],says(empty,told[k])+all/each);printf("%d to go: told %d, %.1f pieces, topped out %.2f%%\n",k,told[k],all,100*dead[k]);}
 fclose(f);
}
typedef struct {Board b;float y;} Seen;
static void trainer(char **v){
 unsigned seed=atoi(v[3]);int updates=atoi(v[4]);assert(racer);s.net=s.target;build(&s.net,&online);ahead=0;
 static Board on[Streams];static int go[Streams];static Seen got[N];static float value[N],hope[N];static int then[N],who[N];static Net mean;double kept=0;
 Pieces own={seed^0x1b2f77u};for(int i=0;i<Streams;i++)go[i]=1+i%Goal;
 float peak=getenv("TRAIN_RATE")?atof(getenv("TRAIN_RATE")):.0002f;double t0=now(),miss=0;long tries=0,wins=0,pieces=0;int at=0;emptyWorth();
 for(int up=1;up<=updates;up++){
  int last[Streams];memset(last,-1,sizeof last);
  for(int i=0;i<N;i++){
   int j=at;at=(at+1)%Streams;Board b=on[j],seven[7];float sum=0;int k=go[j];
   for(int p=0;p<7;p++){float u=best(&b,p,k,0,seven+p);sum+=(k==1&&seven[p].tetrises?0:u)/7;}
   got[i].b=b;who[i]=k;value[i]=worthNow(&b,k);hope[i]=sum-1/each;then[i]=-1;if(last[j]>=0)then[last[j]]=i;
   Board a=seven[nextPiece(&stream[j])];pieces+=!starts||j&1;last[j]=i;
   if(a.tetrises)k--;
   if(a.finished||!k){if(!starts||j&1){tries++;wins+=!a.finished;}a=(Board){0};k=Goal;last[j]=-1;if(starts&&!(j&1)){int w=(int)(uniform(&own)*starts);a=from[w].b;k=from[w].go;}}
   a.score=a.linesCleared=a.tetrises=a.finished=0;on[j]=a;go[j]=k;
  }
  for(int i=N-1;i>=0;i--){got[i].y=hope[i]+(then[i]>=0?TRACE*(got[then[i]].y-value[then[i]]):0);} // the luck of the pieces is out already
  learningRate=peak*(up<updates*3/4?1:.02f+.98f*(updates-up)/(updates/4.f));
  for(int e=0;e<EPOCHS;e++){
   for(int i=0;i<N;i++){int k=i+(int)(uniform(&shuffle)*(N-i));Seen x=got[i];got[i]=got[k];got[k]=x;int w=who[i];who[i]=who[k];who[k]=w;}
   for(int i=0;i<N;i+=MINI){
    static Table dt;static Net g;memset(&dt,0,sizeof dt);memset(&g,0,sizeof g);
    for(int j=i;j<i+MINI;j++){Cache c;Board b=got[j].b;b.horizon=told[who[j]];float d=forward(&b,&s.net,&online,&c)-base[who[j]]-got[j].y;miss+=d*d;d=d>1?1:d<-1?-1:d;back(&c,d,0,&g,&dt,&b);}
    kernelGradient(&g,&dt);update(&g);
   }}
  ema();emptyWorth();
  {double w=kept?1-.001:0;if(up>updates/4||!kept){kept=1;for(size_t i=0;i<sizeof(Net)/4;i++)((float*)&mean)[i]=w*((float*)&mean)[i]+(1-w)*((float*)&s.net)[i];}} // over about 1,000 updates
  if(up%50==0){printf("%d,%.0f,%.2f,%.4f,%.2f,%.4f\n",up,now()-t0,wins?(double)pieces/wins:0,tries?1-(double)wins/tries:0,-lost*each,sqrt(miss/(50.*N*EPOCHS)));fflush(stdout);miss=0;tries=wins=pieces=0;}
  if(up==updates||up%1000==0){char n[600];snprintf(n,sizeof n,"%s.bin",v[5]);FILE *f=fopen(n,"wb");assert(f&&fwrite(&mean,sizeof mean,1,f)==1&&!fclose(f));
   snprintf(n,sizeof n,"%s.rule",v[5]);f=fopen(n,"w");fprintf(f,"%g\n",each);for(int k=1;k<=Goal;k++)fprintf(f,"%d %.6f\n",told[k],base[k]);fclose(f);}
 }
}
int main(int c,char **v){
 settings();assert(c==6);init(c>3?atoi(v[3]):1);player(v[2]);if(racer)emptyWorth();ahead=getenv("LOOK")?atoi(getenv("LOOK")):0;
 if(!strcmp(v[1],"rule"))makeRule(atol(v[3]),atoi(v[4]),v[5]);else if(!strcmp(v[1],"costs")){ahead=0;costs(atoi(v[3]),atoi(v[4]),atoi(v[5]));}else if(!strcmp(v[1],"pick"))pick(atoi(v[3]),atoi(v[4]));else if(!strcmp(v[1],"mess"))mess(atoi(v[3]),atoi(v[4]));else if(!strcmp(v[1],"play"))play1(atoi(v[3]),atol(v[4]),atoi(v[5]));else trainer(v);
}
