/* One stretch of a perfect-ten game at a time: players compared on the last pieces only, from saved boards (PLAN.md, "What's left for target A")
     tenlast save FIRST GAMES SETTINGS PLAYER MODEL > BOARDS     games of that player (its line in SETTINGS is from:setting,from:setting, as tools/tentime.txt), until AT (25) pieces are to come: int32 game, to come, float32 the network's chance, the board. Lost games aren't written.
     tenlast play BOARDS DRAWS SETTINGS MODEL PLAYER...          DRAWS games (PART=i,n takes every n-th) from boards drawn by that chance, evenly spaced, so a game counts as its chance over the board's. Every player gets the same pieces.
   A line a game: draw,board,to come,the board's chance, then for each player its exact chance at the end, the luck of its pieces with over 12 to come and after (by the network, as src/tentime.c), and seconds.
     tenlast stretch BOARDS DRAWS SETTINGS MODEL PLAYER OTHER END AGAIN   both play from the boards until END are to come. Where their boards differ, PLAYER goes on from both, AGAIN times with the same pieces. Where they're the same so is the rest, and it's played, once, in every fourth draw only, for the mean.
   A line a game: draw,board,to come,the board's chance,0 the same/1 not, then for PLAYER and OTHER the mean chance (-1: not played), the luck of the stretch, the mean luck after with over 12 to come and from there; then seconds of PLAYER's stretch, OTHER's, and all after.
   Built as src/tentime.c, with its variables BELIEVE, FLOOR, PRUNE, PRUNER_NET, TEN_TABLE, MARGIN. TABLE=10 and LASTDEEP=1 are fixed.
   STOP=n: games end with n to come, to time a stretch; the chance is then 1 for a game that got there.
   TENTIME=seed deals as src/tentime.c does with FROM, EACH=1 and SEED, to check one against the other.
   LATE=n: MODEL is two networks, FIRST,SECOND, and SECOND is asked about boards with n to come or fewer, in the search too.
   SETTINGS lines: name top within SHAPE1 [TWO SHAPE2 [THREE SHAPE3 [FOUR SHAPE4]]], a fourth round looking a piece further, and keep=n after them: landings kept a piece at most (8). count=n: boards counted out where 20,000 don't do. */
#define main tentimeMain
#include "tentime.c"
#undef main
typedef struct{char name[32];int top,rounds,keep;long count;float within,near[4];Shape s[4];}Way;static Way path[64];static int ways;
typedef struct{int32_t game,n;float v;Board b;}Start;
static void waysOf(const char*file){FILE*f=fopen(file,"r");assert(f);char line[900];uint64_t id=100;
 while(fgets(line,900,f)){if(line[0]=='#'||line[0]=='\n'||strchr(line,':'))continue;assert(ways<64);Way*x=path+ways++;memset(x,0,sizeof*x);x->keep=8;char*s=strtok(line," \n");snprintf(x->name,32,"%s",s);x->top=atoi(strtok(0," \n"));char*t=strtok(0," \n");if(!t)continue;x->within=atof(t);
  while((s=strtok(0," \n"))){if(!strncmp(s,"keep=",5)){x->keep=atoi(s+5);continue;}if(!strncmp(s,"count=",6)){x->count=atol(s+6);continue;}if(x->rounds)x->near[x->rounds-1]=atof(s),s=strtok(0," \n");assert(x->rounds<4&&s);shapeOf(x->s+x->rounds,s,x->rounds+1);x->s[x->rounds].id=id++;x->rounds++;}}
 fclose(f);}
static void playerOf(const char*file,const char*name,const Way*by[RACE_H+1]){FILE*f=fopen(file,"r");assert(f);char line[900];size_t n=strlen(name);int found=0;
 while(!found&&fgets(line,900,f))if(!strncmp(line,name,n)&&line[n]==' '&&strchr(line,':')){found=1;char*s=strtok(line+n+1,",\n");for(;s;s=strtok(0,",\n")){int from,c,i=0;assert(sscanf(s,"%d:%n",&from,&c)==1);while(i<ways&&strcmp(path[i].name,s+c))i++;assert(i<ways&&path[i].top);for(int h=from;h<=RACE_H;h++)by[h]=path+i;}}
 assert(found&&by[2]);fclose(f);}
static int pickBy(const Way*x,const Board*a,const float*v,int m,int n){ // tentime.c's searched(), with as many rounds as the way has
 float u[MAXC],w[MAXC];int at[MAXC],k=0,pick;memcpy(u,v,m*sizeof*u);pruneReplies=x->keep;
 for(;k<x->top&&k<m;k++){int i=0;for(int j=1;j<m;j++)if(u[j]>u[i])i=j;if(k&&u[i]<v[at[0]]*expf(-x->within))break;at[k]=i;u[i]=-1;}
 pick=at[0];if(k<2||v[pick]<=0)return pick;
 for(int d=0;d<x->rounds;d++){float top=0;for(int i=0;i<k;i++){w[i]=lookOn(a+at[i],n,d+1,x->s+d);if(w[i]>top)top=w[i],pick=at[i];}if(d+1==x->rounds||top<=0)break;int l=0;for(int i=0;i<k;i++)if(w[i]>=top*expf(-x->near[d]))at[l++]=at[i];k=l;if(k<2)break;}
 return pick;}
static float least10;static double clocked(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+1e-9*t.tv_nsec;}
static double game(Board b,int h,Pieces r,const Way**by,int stop,double*luck,Board*out){ // the exact chance at the end, or 0; or stops with `stop` to come and gives the board
 for(;h>1&&!b.finished;h--){if(h==stop){*out=b;return 1;}
  int p=nextPiece(&r),m,best=0;Board a[MAXC];float u[MAXC];m=choices(&b,p,a);if(!m)return 0;for(int j=0;j<m;j++){u[j]=value(a[j],h-1);if(u[j]>u[best])best=j;}float mine=u[best];
  if(luck){double mean=mine;for(int q=0;q<7;q++)if(q!=p){Board c[MAXC];float top=0;int k=choices(&b,q,c);for(int j=0;j<k;j++){float v=value(c[j],h-1);if(v>top)top=v;}mean+=top;}luck[h<13]+=(mine-mean/7)/TENPAY;}
  bigMost=by[h]->count;double all=countedFar(a,m,h-1,u);if(all>=0){for(int j=best=0;j<m;j++)if(u[j]>u[best])best=j;}else if(u[best]>least10)best=pickBy(by[h],a,u,m,h-1);
  b=a[best];float known;if(all>=0||tenKnown(&b,h-1,&known)||h<=4)return all>=0?all:exact(&b,h-1);}
 return 0;}
static void stretch(const Start*s,long i,long d,const Way**one,const Way**two,const Way**on,int end,int again){
 Board to[2]={{0}};double l[2][2]={{0}},r[2][3]={{0}},spent[3];uint64_t deal=mix64(d+0x1a57ull*(1+(getenv("SEED")?atol(getenv("SEED")):0)));int lives[2];Pieces p={deal};
 for(int k=0;k<2;k++){double t=clocked();lives[k]=game(s[i].b,s[i].n,p,k?two:one,end,l[k],to+k)>0;spent[k]=clocked()-t;}
 int differ=lives[0]!=lives[1]||(lives[0]&&memcmp(to[0].rows,to[1].rows,sizeof to[0].rows)),many=differ?again:d%4==0;double t=clocked();
 for(int q=0;q<many;q++)for(int k=0;k<2;k++){if(k&&!differ){memcpy(r[1],r[0],sizeof*r);continue;}double u[2]={0};if(lives[k])r[k][0]+=game(to[k],end,(Pieces){mix64(deal+q+1)},on,0,u,0)/many;r[k][1]+=u[0]/many;r[k][2]+=u[1]/many;}
 spent[2]=clocked()-t;printf("%ld,%ld,%d,%.6g,%d",d,i,s[i].n,s[i].v,differ);for(int k=0;k<2;k++)printf(",%.7g,%.6g,%.6g,%.6g",many?r[k][0]:-1,l[k][0]+l[k][1],r[k][1],r[k][2]);printf(",%.4f,%.4f,%.4f\n",spent[0],spent[1],spent[2]);fflush(stdout);}
int main(int argc,char**argv){
 int save=!strcmp(argv[1],"save");assert(argc>=7);char*mine[4]={0,0,argv[save?6:5]};if(getenv("LATE")){lateFrom=atoi(getenv("LATE"));mine[3]=strchr(mine[2],',');assert(mine[3]);*mine[3]++=0;}setup(3+(lateFrom>0),mine);tenSetup();searchSetup();tenDepth=10;countUpTo(16,20000);lastDeep=1;if(getenv("BELIEVE"))believeSetup(atof(getenv("BELIEVE")));held=calloc(1<<HeldBits,sizeof*held);least10=getenv("FLOOR")?atof(getenv("FLOOR"))*TENPAY:-1;waysOf(argv[4]);
 long most_=0;for(int i=0;i<ways;i++)if(path[i].count>most_)most_=path[i].count;if(most_){int bits=16;while(most_>=(long)(((1ull<<bits)-1)*3/4))bits++;bigMask=(1ull<<bits)-1;big=calloc(bigMask+1,sizeof*big);assert(big);}
 if(save){const Way*by[RACE_H+1]={0};playerOf(argv[4],argv[5],by);int at=getenv("AT")?atoi(getenv("AT")):25,first=atoi(argv[2]);for(int g=first;g<first+atoi(argv[3]);g++){Start s={g,at,0,{0}};Board zero={0};if(game(zero,RACE_H,(Pieces){mix64((uint64_t)g+0x7e4ull)},by,at,0,&s.b)&&(s.v=value(s.b,at)/TENPAY)>0)fwrite(&s,sizeof s,1,stdout);}return ferror(stdout)||fflush(stdout);}
 const Way*by[16][RACE_H+1]={{0}};int apart=!strcmp(argv[1],"stretch"),players=apart?2:argc-6;assert(players<=16&&(!apart||argc==10));for(int i=0;i<players;i++)playerOf(argv[4],argv[6+i],by[i]);
 FILE*f=fopen(argv[2],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f)/sizeof(Start);rewind(f);Start*s=malloc(n*sizeof*s);assert(fread(s,sizeof*s,n,f)==(size_t)n);fclose(f);
 double sum=0,to=0;for(long i=0;i<n;i++)sum+=s[i].v;int stop=getenv("STOP")?atoi(getenv("STOP")):0;Board end;long draws=atol(argv[3]),i=-1;int part=0,parts=1;if(getenv("PART"))sscanf(getenv("PART"),"%d,%d",&part,&parts);
 for(long d=0;d<draws;d++){double x=(d+.5)/draws*sum;while(to<=x)to+=s[++i].v;if(d%parts!=part)continue;if(apart){stretch(s,i,d,by[0],by[1],by[0],atoi(argv[8]),atoi(argv[9]));continue;}printf("%ld,%ld,%d,%.6g",d,i,s[i].n,s[i].v);
  for(int k=0;k<players;k++){double l[2]={0},t=clocked(),c=game(s[i].b,s[i].n,(Pieces){getenv("TENTIME")?mix64(1000ull*s[i].game+atol(getenv("TENTIME"))+0x7e4):mix64(d+0x1a57ull*(1+(getenv("SEED")?atol(getenv("SEED")):0)))},by[k],stop,l,&end);printf(",%.7g,%.6g,%.6g,%.4f",c,l[0],l[1],clocked()-t);}puts("");fflush(stdout);}
 return 0;}
