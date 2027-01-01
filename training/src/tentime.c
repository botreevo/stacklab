/* Perfect tens against time a move (PLAN.md, "Perfect tens against time a move"): whole games by players that search in different ways, with the luck of the pieces beside each.
     tentime FIRST GAMES MODEL[,MODEL...]     Several networks play as one, by the mean of the logs of their chances. They have to share a build, and CACHES has to be their number at least to be fast.
     The game, its ending and the count of the last pieces are src/tenplay.c's (KIND=1 isn't needed: the chance is exact before those pieces).
   ONE="top within"      the best `top` landings by the network, within `within` in the log of the chance, are searched two pieces ahead (without it the network's best is played)
   TWO=x, THREE=x        those within x of the best by that are searched three pieces ahead, and then those within x by that four
   SHAPE1, SHAPE2, SHAPE3="mass0,replies1,mass1,within1[,replies2,mass2,within2[,...]]"   how each of the three looks: with d more pieces to look at after the next one, `replies` d go on,
                         those within `within` d in the log, and landings are kept until the pruner's odds add up to `mass` d (at most 8 landings, KEEP=n for another number)
   With ONE="3 1", SHAPE1=.95,3,.95,1 it's the counting player, and with ONE="5 1.5", TWO=.03 and SHAPE2=.95,3,.95,1,3,.95,1 today's best.
   SPLIT="0:fourth12,61:today" with SETTINGS=file searches by the pieces to come instead of ONE to SHAPE3: this one included, from 61 up as the file's line today says, below that as fourth12.
   LEGACY=1 plays by tenplay.c's own code instead (its LOOK=3, or DEEP), to check that.
   A line a game: game,left,made,chance (exact, of the board with `left` to come),luck (how much more the pieces dealt were worth than the average one, by the network, in chance), moves and seconds of its search.
   BANK=file with SHARE=c: boards with over 10 to come, each taken with a chance of its own chance of ten (the network's) over c, at most 1 and at least LEAST (0), for tentime scores.
     tentime scores BANK SETTINGS MODEL     which landing each setting plays on those boards, and what a much bigger search (REF1 to REF3 as SHAPE3; REFTOP="top within") makes of it. SETTINGS lines:
   name top within SHAPE1 [TWO SHAPE2 [THREE SHAPE3]]. A line a board: to come, how much it counts for, then for each setting its landing's chance over the best one's by the big search, and its ms. PART=i,n takes every n-th board.
        MORE=1 adds the board's chance, how likely it was to be taken, and how far the second best landing is behind, by the network and after the second setting's first look
        Without REF it only says which landing (its number) each setting plays: board,left,count,chance, then landing and ms for each.
     tentime judge BANK PICKS MODEL     the chance (REF as above) of each landing in such a file, for the boards where they differ. MODEL can be another network than the one that chose. REFDEEP=n: REF looks n pieces past the next one, not 3.
   FLOOR=x: with over 10 to come, no search where the network gives its best landing a plain chance of x or less (12.25 times as much with the game's ending): the game is lost, and there it can rate all landings alike, which makes them all near ties.
   FROM=file (src/tenroofs.c's SPOTS): games go on from its boards. Game 1000 k + d is board k (from 0) with deal SEED + d, so FIRST is 1000 k and GAMES at most 1000: the same pieces for every board and player.
     EACH=n with it: FIRST is the first board and GAMES how many, n games from each: game 1000 k + d with deal SEED + 1000 pos + d, so that boards with one pos share their pieces and others don't.
   TABLE=10: boards with one Tetris to make are looked up in TEN_TABLE from 10 to come, not 8, so no network is asked about them.
   TWIN=file, with TABLE unset: every game is played on a second time from 20 to come as with TABLE=10, its lines to file and its trace to file.trace. Before that the two are the same game, as no search from there reaches 10 to come.
   TRACE=file: four float32 a move: pieces to come with it, the network's chance before it's dealt, its luck, seconds. A move with 0 to come ends a game. */
#define TENPLAY_MAIN
#include "tenplay.c"
/* BELIEVE=x: with over 11 to come, a board that the network gives more than x times the most any board had with as many to come, in 20,000 games of ten-ending-3 (plain chances, below), counts as no chance at all.
   Networks call a few strange boards a certain ten with 88 to come, and a search that sees more landings finds them (PLAN.md, "a pruner taught on the new line's landings"). */
static float believed[RACE_H+1];
static void believeSetup(float x){static const float at[]={12,16,20,25,30,40,50,60,70,80,88,100},most[]={.0096,.0061,.0050,.0040,.0038,.0028,.0022,.0017,.0013,.00103,.00082,.00063};
 for(int h=0;h<=RACE_H;h++){believed[h]=INFINITY;if(h<12)continue;int i=0;while(i<10&&h>at[i+1])i++;believed[h]=x*TENPAY*exp(log(most[i])+(log(most[i+1])-log(most[i]))*fmin(1,(h-at[i])/(at[i+1]-at[i])));}}
static long looked,lookMost;static int cut;static uint64_t era; // WORK=n: a move looks at n boards at most, and plays the best of the last round it finished (0: no limit). Then nothing is remembered from one move to the next, so the landing doesn't depend on that
static int lateFrom; // with ONE_OF and two networks: boards with this many pieces to come or fewer are asked of the second
static float sane(Board b,int h){looked++;
#ifdef ONE_OF
 oneOf=lateFrom&&h<=lateFrom;
#endif
 float v=value(b,h);return believed[0]&&v>believed[h]?0:v;}
#define value sane
enum{Deep=5,HeldBits=18};typedef struct{float mass[Deep],within[Deep];int replies[Deep];uint64_t id;}Shape;
static Shape shape[3];static struct{uint64_t key;float v;}*held;
static int turn; // TURN=1, only for a player that asks both ways round (b:): a board with its lower edge on the left is looked at in the mirror, as the pruner knows only wells on the right. Over all seven pieces the two are worth the same to such a player
static float lookOn(const Board*b,int n,int more,const Shape*s){ // the mean over the next piece of its best reply, `more` further pieces ahead for the best of them
 float v,sum=0;if(tenKnown(b,n,&v))return TENPAY*v;
 Board turned;if(turn&&bitLength(b->cols[0])<bitLength(b->cols[9])){turned=flipped(*b);b=&turned;}
 if(lookMost&&looked>lookMost){cut=1;return 0;}
 uint64_t k=mix64(era<<32^(s->id<<16|n<<8|more));for(int i=0;i<20;i+=5){uint64_t r=0;for(int j=0;j<5;j++)r=r<<10|b->rows[i+j];k=mix64(k^r);}k|=1;
 uint64_t at=k>>(64-HeldBits);if(held[at].key==k)return held[at].v;
 massReplies=s->mass[more];Favour f;favours(b,n,&f);
 for(int q=0;q<7;q++){Board a[MAXC];float w[MAXC];massReplies=s->mass[more];int m=candidates(b,q,&f,a);float top=0;for(int j=0;j<m;j++){w[j]=value(a[j],n-1);if(w[j]>top)top=w[j];}
  if(more&&top>0){float least=top*expf(-s->within[more]),best=0;for(int c=0;c<s->replies[more]&&c<m;c++){int i=0;for(int j=1;j<m;j++)if(w[j]>w[i])i=j;if(w[i]<=0||(c&&w[i]<least))break;w[i]=-1;float u=lookOn(a+i,n-1,more-1,s);if(u>best)best=u;}top=best;}
  sum+=top;}
 if(cut)return 0;held[at].key=k;return held[at].v=sum/7;}
static float lookGap; // after the first look: how far the second best landing is behind, in the log of the chance
static int searched(const Board*a,const float*v,int m,int n,int most,float within,const float*near){ // the landing to play
 float u[MAXC],w[MAXC];int at[MAXC],k=0,pick;memcpy(u,v,m*sizeof*u);lookGap=99;
 for(;k<most&&k<m;k++){int i=0;for(int j=1;j<m;j++)if(u[j]>u[i])i=j;if(k&&u[i]<v[at[0]]*expf(-within))break;at[k]=i;u[i]=-1;}
 pick=at[0];if(k<2||v[pick]<=0)return pick;
 for(int d=0;d<3;d++){
  float top=0;int was=pick;for(int i=0;i<k&&!cut;i++){w[i]=lookOn(a+at[i],n,d+1,shape+d);if(w[i]>top)top=w[i],pick=at[i];}if(cut){pick=was;break;}
  if(!d&&top>0){float next=0;for(int i=0;i<k;i++)if(at[i]!=pick&&w[i]>next)next=w[i];lookGap=next>0?logf(top/next):99;}
  if(d==2||near[d]<0||top<=0)break;
  int l=0;for(int i=0;i<k;i++)if(w[i]>=top*expf(-near[d]))at[l++]=at[i];k=l;if(k<2)break;}
 return pick;}
static void shapeOf(Shape*x,const char*s,int more){int c;memset(x,0,sizeof*x);assert(sscanf(s,"%f%n",x->mass,&c)==1);s+=c;for(int d=1;d<=more;d++){assert(sscanf(s,",%d,%f,%f%n",x->replies+d,x->mass+d,x->within+d,&c)==3);s+=c;}assert(!*s);}
/* COUNTTO=n: all landings are counted out from n to come after them, not 9 (at most 12). COUNTMOST=boards: where 20,000 boards don't do, up to so many. SPOTS20=file: every board at 20 to come, as FROM reads them.
   COUNTS=file: a line a count that was tried for longer: pieces to come after the landing, Tetrises to make before it, landings, boards tried, whether it was finished, seconds, the network's best value. */
static int lastDeep; // LASTDEEP=1: with 10 pieces or fewer left too, what can't be counted out is searched as the setting says, not by tenplay.c's older search
static Seen*big;static uint64_t bigMask,bigMost;static FILE*countLog;
static double countedFar(const Board*a,int m,int n,float*u){
 double x=counted(a,m,n,u);if(x>=0||!bigMost||n>countFrom||m<1)return x;
 int cells=0;for(int j=0;j<m;j++)if(!a[j].finished){int c=4*n;for(int i=0;i<20;i++)c+=__builtin_popcount(a[j].rows[i]);if(c>cells)cells=c;}
 if(cells>120||(n>8&&cells==40))return -1;
 float top=0;for(int j=0;j<m;j++)if(u[j]>top)top=u[j];if(top<=0)return -1;
 struct timespec t0,t1;clock_gettime(CLOCK_MONOTONIC,&t0);Seen*s=seen;uint64_t k=seenMask,o=most;seen=big;seenMask=bigMask;most=bigMost;x=counted(a,m,n,u);uint64_t tried=used;seen=s;seenMask=k;most=o;used=0;over=0;clock_gettime(CLOCK_MONOTONIC,&t1);
 if(countLog)fprintf(countLog,"%d,%d,%d,%lu,%d,%.4f,%.4g\n",n,cells/40,m,tried,x>=0,t1.tv_sec-t0.tv_sec+1e-9*(t1.tv_nsec-t0.tv_nsec),top/TENPAY);
 return x;}
typedef struct{int h,p;float v,take;Board b;}Taken;
typedef struct{char name[32];int top;float within,near[2];Shape s[3];}Set;static Set set[256];static int sets;
static void settingsOf(const char*settings){FILE*f=fopen(settings,"r");assert(f);char line[600];uint64_t id=10;
 while(fgets(line,600,f)){if(line[0]=='#'||line[0]=='\n')continue;Set*x=set+sets++;char s[3][99];assert(sets<256);x->near[0]=x->near[1]=-1;if(strchr(line,':')){sets--;continue;}int n=sscanf(line,"%31s %d %f %98s %f %98s %f %98s",x->name,&x->top,&x->within,s[0],x->near,s[1],x->near+1,s[2]);assert(n==3||n==4||n==6||n==8);for(int d=0;d<(n-2)/2;d++){shapeOf(x->s+d,s[d],d+1);x->s[d].id=id++;}}
 fclose(f);}
/* VALUES=1 with edges: a line for each landing worth .7 of the best or more instead: number, to come, how likely it was taken, its exact chance, the network's, and the value of the third round of the first setting in TRY. */
/* tentime edges FILE EXACT MODEL: the landing each of SETTINGS' lines named in TRY=a,b plays on edge.c's positions, by searched(): number, best chance, played one's, then for each its chance and ms */
static int edges_(const char*file,const char*exactly){
 FILE*g=fopen(file,"rb"),*e=fopen(exactly,"r");assert(g&&e);settingsOf(getenv("SETTINGS"));int who[16],k=0;for(char*s=strtok(strdup(getenv("TRY")),",");s;s=strtok(0,",")){int i=0;while(i<sets&&strcmp(set[i].name,s))i++;assert(i<sets&&k<16);who[k++]=i;}
 struct{int32_t game,n,piece,pick;float claim,luck;Board b;}x;static char line[20000];static double w[4096];
 while(fgets(line,sizeof line,e)){int c=0;for(char*s=strtok(line,",");s;s=strtok(0,","))w[c++]=atof(s);if(!w[8]||w[10+(int)w[5]]<0)continue;assert(!fseek(g,(long)w[0]*(long)sizeof x,SEEK_SET)&&fread(&x,sizeof x,1,g)==1);
  static Board a[MAXC];float u[MAXC];int m=choices(&x.b,x.piece,a),best=0;assert(m==(int)w[6]);for(int j=0;j<m;j++){u[j]=value(a[j],x.n);if(u[j]>u[best])best=j;}
  double b=0;for(int j=0;j<m;j++)b=fmax(b,w[10+j]);if(getenv("VALUES")){era++;memcpy(shape,set[who[0]].s,sizeof shape);if(b>0)for(int j=0;j<m;j++)if(w[10+j]>=.7*b)printf("%d,%d,%.6g,%.6g,%.6g,%.6g\n",(int)w[0],x.n,w[4],w[10+j],u[j]/TENPAY,lookOn(a+j,x.n,3,shape+2)/TENPAY);continue;}
  printf("%d,%d,%.6g,%.6g,%.6g",(int)w[0],x.n,w[4],b,w[10+x.pick]);
  for(int i=0;i<k;i++){era++;struct timespec t0,t1;clock_gettime(CLOCK_MONOTONIC,&t0);Set*s=set+who[i];memcpy(shape,s->s,sizeof shape);int j=searched(a,u,m,x.n,s->top,s->within,s->near);clock_gettime(CLOCK_MONOTONIC,&t1);printf(",%.6g,%.3f",w[10+j],1e3*(t1.tv_sec-t0.tv_sec)+1e-6*(t1.tv_nsec-t0.tv_nsec));}
  puts("");}
 return 0;}
static int judge(const char*bank,const char*picks){
 FILE*f=fopen(picks,"r"),*g=fopen(bank,"rb");assert(f&&g);char line[4000];int deep=getenv("REFDEEP")?atoi(getenv("REFDEEP")):3;Shape ref;shapeOf(&ref,getenv("REF"),deep);ref.id=5;assert(fgets(line,4000,f));printf("board");int n=0;{char*s=strtok(line,",\n");for(int i=0;s;i++,s=strtok(0,",\n"))if(i>3&&i%2==0)printf(",%s",s),n++;}puts("");assert(n<64);
 while(fgets(line,4000,f)){int at[64],same=1;Taken t;char*s=strtok(line,",");long k=atol(s);for(int i=1;(s=strtok(0,","));i++)if(i>3&&i%2==0)at[i/2-2]=atoi(s);for(int i=1;i<n;i++)same&=at[i]==at[0];if(same)continue;
  assert(!fseek(g,k*sizeof t,SEEK_SET)&&fread(&t,sizeof t,1,g)==1);Board a[MAXC];int m=choices(&t.b,t.p,a);printf("%ld",k);for(int i=0;i<n;i++){assert(at[i]<m);printf(",%.7g",lookOn(a+at[i],t.h-1,deep,&ref)/TENPAY);}puts("");fflush(stdout);}
 return 0;}
static int scores(const char*bank,const char*settings){
 int part=0,parts=1;FILE*g=fopen(bank,"rb");assert(g);if(getenv("PART"))sscanf(getenv("PART"),"%d,%d",&part,&parts);settingsOf(settings);
 if(!getenv("REF")){Taken t;printf("board,left,count,chance");for(int i=0;i<sets;i++)printf(",%s,%s_ms",set[i].name,set[i].name);puts("");
  for(int k=0;fread(&t,sizeof t,1,g)==1;k++){if(k%parts!=part)continue;Board a[MAXC];float u[MAXC];int m=choices(&t.b,t.p,a),best=0;if(!m)continue;for(int j=0;j<m;j++){u[j]=value(a[j],t.h-1);if(u[j]>u[best])best=j;}if(u[best]<=0)continue;printf("%d,%d,%.4g,%.4g",k,t.h,t.v/t.take,t.v);
   for(int i=0;i<sets;i++){struct timespec t0,t1;clock_gettime(CLOCK_MONOTONIC,&t0);memcpy(shape,set[i].s,sizeof shape);int j=set[i].top?searched(a,u,m,t.h-1,set[i].top,set[i].within,set[i].near):best;clock_gettime(CLOCK_MONOTONIC,&t1);printf(",%d,%.3f",j,1e3*(t1.tv_sec-t0.tv_sec)+1e-6*(t1.tv_nsec-t0.tv_nsec));}puts("");}
  return 0;}
 Shape ref;shapeOf(&ref,getenv("REF"),3);ref.id=5;int most;float within;assert(sscanf(getenv("REFTOP"),"%d %f",&most,&within)==2);
 int more=getenv("MORE")&&atoi(getenv("MORE"));printf(more?"left,count,chance,take,gap,look_gap":"left,count");for(int i=0;i<sets;i++)printf(",%s,%s_ms",set[i].name,set[i].name);puts("");Taken t;
 for(int k=0;fread(&t,sizeof t,1,g)==1;k++){
  if(k%parts!=part)continue;Board a[MAXC];float u[MAXC],w[MAXC],top=0;int pick[256],m=choices(&t.b,t.p,a),best=0;double ms[256];float gaps[256];if(!m)continue;for(int j=0;j<m;j++){u[j]=value(a[j],t.h-1);w[j]=-1;if(u[j]>u[best])best=j;}if(u[best]<=0)continue;
  for(int i=0;i<sets;i++){struct timespec t0,t1;clock_gettime(CLOCK_MONOTONIC,&t0);memcpy(shape,set[i].s,sizeof shape);pick[i]=set[i].top?searched(a,u,m,t.h-1,set[i].top,set[i].within,set[i].near):best;clock_gettime(CLOCK_MONOTONIC,&t1);gaps[i]=lookGap;ms[i]=1e3*(t1.tv_sec-t0.tv_sec)+1e-6*(t1.tv_nsec-t0.tv_nsec);w[pick[i]]=0;}
  {float x[MAXC];memcpy(x,u,m*sizeof*u);for(int c=0;c<most&&c<m;c++){int i=0;for(int j=1;j<m;j++)if(x[j]>x[i])i=j;if(c&&x[i]<u[best]*expf(-within))break;x[i]=-1;w[i]=0;}}
  for(int j=0;j<m;j++)if(!w[j]){w[j]=lookOn(a+j,t.h-1,3,&ref);if(w[j]>top)top=w[j];}if(top<=0)continue;
  printf("%d,%.4g",t.h,t.v/t.take);if(more){float next=0;for(int j=0;j<m;j++)if(j!=best&&u[j]>next)next=u[j];printf(",%.4g,%.4g,%.4f,%.4f",t.v,t.take,next>0?logf(u[best]/next):99,gaps[1]);}for(int i=0;i<sets;i++)printf(",%.5f,%.3f",w[pick[i]]/top,ms[i]);puts("");fflush(stdout);}
 return 0;}
int main(int argc,char**argv){
 int scoring=argc==5&&!strcmp(argv[1],"scores"),judging=argc==5&&!strcmp(argv[1],"judge"),edging=argc==5&&!strcmp(argv[1],"edges");assert(argc==4||scoring||judging||edging);char*mine[66]={0};int models=0;for(char*s=strtok(strdup(argv[argc-1]),",");s;s=strtok(0,","))assert(models<64),mine[2+models++]=s;setup(2+models,mine);
 if(getenv("LATE")){ // LATE=n, built with -DONE_OF: the models are FIRST,SECOND, and SECOND is asked about boards with n to come or fewer, in the search too, as in src/tenlast.c
#ifdef ONE_OF
  lateFrom=atoi(getenv("LATE"));
#endif
  assert(lateFrom>0&&models==2);}
 tenSetup();searchSetup();tenDepth=getenv("TABLE")?atoi(getenv("TABLE")):8;countUpTo(16,20000);if(getenv("COUNTTO"))countFrom=atoi(getenv("COUNTTO"));if(getenv("COUNTMOST")){bigMost=atol(getenv("COUNTMOST"));int bits=16;while(bigMost>=(((1ull<<bits)-1)*3/4))bits++;bigMask=(1ull<<bits)-1;big=calloc(bigMask+1,sizeof*big);assert(big);}if(getenv("LASTDEEP"))lastDeep=atoi(getenv("LASTDEEP"));if(getenv("TURN"))turn=atoi(getenv("TURN"));if(getenv("COUNTS"))countLog=fopen(getenv("COUNTS"),"w");if(getenv("WORK"))lookMost=atol(getenv("WORK"));if(getenv("BELIEVE"))believeSetup(atof(getenv("BELIEVE")));held=calloc(1<<HeldBits,sizeof*held);if(scoring)return scores(argv[2],argv[3]);if(edging)return edges_(argv[2],argv[3]);if(judging)return judge(argv[2],argv[3]);int first=atoi(argv[1]),games=atoi(argv[2]),most=0,legacy=getenv("LEGACY")!=0;float within=0,near[2]={-1,-1},usual=massReplies;
 if(getenv("ONE"))assert(sscanf(getenv("ONE"),"%d %f",&most,&within)==2);if(getenv("TWO"))near[0]=atof(getenv("TWO"));if(getenv("THREE"))near[1]=atof(getenv("THREE"));if(getenv("KEEP"))pruneReplies=atoi(getenv("KEEP"));
 float deep=getenv("DEEP")?atof(getenv("DEEP")):0;
 for(int i=0;i<3;i++){char name[8];sprintf(name,"SHAPE%d",i+1);char*s=getenv(name);if(!s){assert(i?near[i-1]<0:!most);continue;}shapeOf(shape+i,s,i+1);shape[i].id=i+1;}
 const float least10=getenv("FLOOR")?atof(getenv("FLOOR"))*TENPAY:-1;
 const Set*by[RACE_H+1]={0};if(getenv("SPLIT")){most=1;settingsOf(getenv("SETTINGS"));char*s=strdup(getenv("SPLIT"));for(s=strtok(s,",");s;s=strtok(0,",")){int from,c;assert(sscanf(s,"%d:%n",&from,&c)==1);int i=0;while(i<sets&&strcmp(set[i].name,s+c))i++;assert(i<sets&&set[i].top);for(int h=from;h<=RACE_H;h++)by[h]=set+i;}assert(by[11]);}
 /* TWINSPLIT=split, with TWIN: the twin parts at 12 pieces to come instead, plays by this split with LASTDEEP and COUNTMOST, and the first player does without those two. Both have TABLE. */
 const Set*first_[RACE_H+1],*other[RACE_H+1]={0};int parts=20;uint64_t longest=bigMost;if(getenv("TWINSPLIT")){assert(getenv("SPLIT")&&getenv("TWIN")&&getenv("TABLE")&&lastDeep);parts=12;char*s=strdup(getenv("TWINSPLIT"));for(s=strtok(s,",");s;s=strtok(0,",")){int from,c;assert(sscanf(s,"%d:%n",&from,&c)==1);int i=0;while(i<sets&&strcmp(set[i].name,s+c))i++;assert(i<sets&&set[i].top);for(int h=from;h<=RACE_H;h++)other[h]=set+i;}for(int h=13;h<=RACE_H;h++)assert(other[h]==by[h]);assert(other[2]);memcpy(first_,by,sizeof by);}
 FILE*trace=getenv("TRACE")?fopen(getenv("TRACE"),"wb"):0;FILE*bank=getenv("BANK")?fopen(getenv("BANK"),"wb"):0;float over_=bank?atof(getenv("SHARE")):0,least_=getenv("LEAST")?atof(getenv("LEAST")):0;puts("game,left,made,chance,luck,moves,seconds");
 struct{int32_t pos,landing,n;Board b;}start={0,0,RACE_H,{0}};uint64_t deals=0;int each=getenv("EACH")?atoi(getenv("EACH")):0;FILE*spots=0;if(each){spots=fopen(getenv("FROM"),"rb");assert(spots&&each<1000&&!fseek(spots,first*(long)sizeof start,SEEK_SET));first*=1000;games*=1000;}else if(getenv("FROM")){FILE*f=fopen(getenv("FROM"),"rb");assert(f&&games<=1000&&first%1000==0&&!fseek(f,first/1000*(long)sizeof start,SEEK_SET)&&fread(&start,sizeof start,1,f)==1);fclose(f);deals=atoll(getenv("SEED"))-first;}
 FILE*edge=getenv("EDGE")?fopen(getenv("EDGE"),"wb"):0; /* EDGE=file: every position with 8 to 14 to come after the landing that isn't counted out, with the landing played */ FILE*spots20=getenv("SPOTS20")?fopen(getenv("SPOTS20"),"wb"):0;FILE*twin=getenv("TWIN")?fopen(getenv("TWIN"),"w"):0,*twinTrace=0;if(twin){char name[400];snprintf(name,400,"%s.trace",getenv("TWIN"));twinTrace=fopen(name,"wb");assert(twinTrace&&trace&&(getenv("TWINSPLIT")||!getenv("TABLE"))&&!getenv("FROM"));fputs("game,left,made,chance,luck,moves,seconds\n",twin);}
 for(int g=first;g<first+games;g++){
  if(each){if(g%1000==0){assert(fread(&start,sizeof start,1,spots)==1);deals=atoll(getenv("SEED"))+1000ull*start.pos-g;}else if(g%1000>=each){g+=999-g%1000;continue;}}
  Pieces r={mix64(deals+g+0x7e4ull)};Board b=start.b;int at=-1,made=0,moves=0;double chance=0,luck=0,spent=0;
  struct{Pieces r;Board b;int moves;double luck,spent;}fork={0};static float rows[RACE_H+2][4];int second=0,from=start.n;if(parts==12){memcpy(by,first_,sizeof by);lastDeep=0;bigMost=0;}again:
  for(int h=from;h>1&&!b.finished&&at<0;h--){
   if(twin&&h==parts&&!second){fork.r=r;fork.b=b;fork.moves=moves;fork.luck=luck;fork.spent=spent;}
   if(spots20&&h==20&&value(b,h)>0){start.pos=g;start.n=20;start.b=b;fwrite(&start,sizeof start,1,spots20);start.n=RACE_H;memset(&start.b,0,sizeof b);}
   int p=nextPiece(&r);float before=trace?value(b,h)/TENPAY:0,top[7]={0},mean=0;Board a[MAXC];float u[MAXC];int m=choices(&b,p,a),best=0;
   if(bank&&h>11){float v=value(b,h)/TENPAY,take=fminf(1,fmaxf(least_,v/over_));if((mix64(g*131ull+h+0xba4c)>>11)*0x1p-53<take){Taken x={h,p,v,take,b};fwrite(&x,sizeof x,1,bank);}}
   struct timespec t0,t1;clock_gettime(CLOCK_MONOTONIC,&t0);
   looked=cut=0;era+=lookMost>0;for(int j=0;j<m;j++){u[j]=value(a[j],h-1);if(u[j]>u[best])best=j;}float mine=m?u[best]:0;
   double all=-1;if(m){all=countedFar(a,m,h-1,u);if(all>=0){for(int j=best=0;j<m;j++)if(u[j]>u[best])best=j;}
    else if(h>10&&legacy&&deep)best=closest(a,u,m,h-1,deep);
    else if(legacy||(h<=10&&most&&!lastDeep)){ // with 10 pieces or fewer left that can't be counted, the counting player's search, as in tenplay.c
     massReplies=usual;float high=-1,least=u[best]*expf(-margin);int pick=best,close=0;for(int j=0;j<m;j++)close+=u[j]>=least;
     if(close>1&&u[best]>0)for(int k=0;k<3&&k<m;k++){int i=0;for(int j=1;j<m;j++)if(u[j]>u[i])i=j;if(u[i]==-INFINITY||(k&&u[i]<least))break;u[i]=-INFINITY;float v=reply(a+i,h-1,1);if(v>high){high=v;pick=i;}}best=pick;}
    else if(u[best]<=least10);
    else if(by[h]){memcpy(shape,by[h]->s,sizeof shape);best=searched(a,u,m,h-1,by[h]->top,by[h]->within,by[h]->near);}
    else if(most)best=searched(a,u,m,h-1,most,within,near);}
   clock_gettime(CLOCK_MONOTONIC,&t1);double took=t1.tv_sec-t0.tv_sec+1e-9*(t1.tv_nsec-t0.tv_nsec);spent+=took;moves++;
   for(int q=0;q<7;q++){if(q==p)top[q]=mine;else{Board c[MAXC];int k=choices(&b,q,c);for(int j=0;j<k;j++){float v=value(c[j],h-1);if(v>top[q])top[q]=v;}}mean+=top[q]/7;}
   float l=(mine-mean)/TENPAY;luck+=l;if(trace){float x[4]={h,before,l,took};memcpy(rows[moves-1],x,16);if(!second)fwrite(x,16,1,trace);}
   if(!m){at=h-1;made=b.tetrises;break;}
   if(edge&&m&&all<0&&h-1>=8&&h-1<=14&&mine>0){struct{int32_t game,n,piece,pick;float claim,luck;Board b;}x={g,h-1,p,best,mine/TENPAY,(float)chance,b};fwrite(&x,sizeof x,1,edge);}
   b=a[best];float known;if(all>=0||tenKnown(&b,h-1,&known)||h<=4){at=h-1;made=b.tetrises;chance=all>=0?all:exact(&b,h-1);}
  }
  if(second)fwrite(rows,16,moves,twinTrace);
  if(trace){float x[4]={0,chance,0,0};fwrite(x,16,1,second?twinTrace:trace);}
  fprintf(second?twin:stdout,"%d,%d,%d,%.7g,%.7g,%d,%.5f\n",g,at,made,chance,luck,moves,spent);fflush(second?twin:stdout);
  if(second){second=0;if(parts==20)tenDepth=8;era++;}
  else if(twin){second=1;if(fork.moves){r=fork.r;b=fork.b;moves=fork.moves;luck=fork.luck;spent=fork.spent;at=-1;made=0;chance=0;from=parts;if(parts==12){memcpy(by,other,sizeof by);lastDeep=1;bigMost=longest;}else tenDepth=10;era++;goto again;}
   fwrite(rows,16,moves,twinTrace);float x[4]={0,chance,0,0};fwrite(x,16,1,twinTrace);fprintf(twin,"%d,%d,%d,%.7g,%.7g,%d,%.5f\n",g,at,made,chance,luck,moves,spent);fflush(twin);second=0;}
 }
 if(spots20)assert(!fclose(spots20));if(edge)assert(!fclose(edge));if(countLog)fclose(countLog);assert(!twin||(!fclose(twin)&&!fclose(twinTrace)));assert(!trace||!fclose(trace));assert(!bank||!fclose(bank));
}
