/* A player of any skill that goes for n or more Tetrises in 100 pieces, and the chance of each of its final counts: PLAN.md, "Players of any skill".
   Each landing is played with odds in proportion to exp(skill x worth). Worth is the logarithm of the odds, p/(1-p), of making the goal after it, for
   this player, at this skill. For each number of Tetrises still wanted, 1 to 10, the network says the chance of at least 1, 2, ... 10 more.
     skill init GOALS_MODEL SEED STATE LOG      a first state from a network of src/goals.c: at every skill it says what that one did
     skill --resume STATE UPDATES               trains on to that many updates (for tools/carry.py; TRAIN_RATE in the environment)
     skill play FIRST GAMES T GOAL MODEL        games on the deals of src/goals.c. A line a game: game,goal,t,final,topped, then, with 100, 90, ... 10
       pieces to come and before the piece is seen, the chance that the final count is at least 1, 2, ... 10 (empty once topped out)
   T is the skill from 0 to 1: skill = 12 T/(1-T). 0 is even odds, 1 is best play. 12 only sets where on the scale a player falls.
   Once the goal is made the player wants one more. Once it can't be made it goes for the goal with the most Tetrises on average from there.
   Known without the network: what can't be reached by count, the last piece (an I), and for best play what src/goals.c knows.
   JUDGE=1 with CACHES=2: worth comes from a network of src/goals.c that never changes, the file in JUDGE_NET, as its best player sees the board. The
   player then knows nothing of its own weakness; only the chances it states do. Landings with odds under 1e-7 are never played.
   Build as goals.c with KNOWNI=1 and BUDGETS=65: the skill takes the place of the dealer's budget among the inputs, all 0 at T = 1. */
#ifndef JUDGE
#define JUDGE 0
#endif
#define main goals_main
#include "goals.c"
#undef main
#if !KNOWNI || BUDGETS<2
#error "build with -DKNOWNI=1 -DBUDGETS=65"
#endif
#ifndef GOALWEIGHT // how much more the chance of the goal itself counts than the other outputs
#define GOALWEIGHT 1
#endif
#if JUDGE && CACHES<2
#error "build with -DCACHES=2"
#endif
enum {O=K*K};
typedef struct {float w[D+1][O];} Heads;
static struct {Heads net,target,m,v;} heads;
static float skillOf[BUDGETS+2];
static void setSkill(int i,double t){skillOf[i]=t<1?12*t/(1-t):INFINITY;for(int j=0;j<Lean;j++)leaning[i][j]=fmax(0,1-t-j/(double)Lean);}
static void initSkills(void){for(int i=0;i<BUDGETS;i++)setSkill(i+2,i/(BUDGETS-1.));}
// What the player says of a board with n pieces to come. more[k][j]: the chance of at least j+1 more, wanting k+1 more. odds[k]: the logarithm of the
// odds of making those k+1, INFINITY if certain and -INFINITY if it can't be. Rows that can't be are a copy of row `instead`, the goal it turns to.
typedef struct {float more[K][K],odds[K];int most,instead;
#if JUDGE
 Board at;int left; // more isn't filled in yet, if left
#endif
} View;
static void turnTo(View *v){
 float top=-1;v->instead=0;
 for(int k=0;k<K;k++)if(v->odds[k]>-INFINITY){float sum=0;for(int j=0;j<K;j++)sum+=v->more[k][j];if(sum>top){top=sum;v->instead=k;}}
 if(top<0)return;
 for(int k=0;k<K;k++)if(v->odds[k]==-INFINITY)memcpy(v->more[k],v->more[v->instead],sizeof v->more[k]);
}
#if JUDGE
static Net judgeNet;static Head judgeHead;static Table judgeTable;
#endif
static void answer(const Board *b,int n,View *v){ // more, from the playing network
 float skill=skillOf[b->budget];int most=v->most;Board x=*b;x.horizon=n;Cache c;cached(&x,&s.target,&c);
 float z[O];memcpy(z,heads.target.w[D],sizeof z);mul(D,O,1,c.sum,(const float*)(heads.target.w+0),z);
 for(int k=0;k<most;k++){if(!JUDGE)v->odds[k]=z[k*K+k];for(int j=0;j<most;j++)v->more[k][j]=squash(z[k*K+j]);}
 if(skill==INFINITY){float p[K];for(int k=known(b,n,p);k<most;k++){v->more[k][k]=p[k];v->odds[k]=logOdds(p[k]);}}
 turnTo(v);
}
static void fill(View *v){
#if JUDGE
 if(v->left){int n=v->left;v->left=0;answer(&v->at,n,v);}
#endif
}
// The odds at least; place() fills in the rest where it's needed.
static void glance(const Board *b,int n,View *v){
#if JUDGE
 v->left=0;
#endif
 memset(v->more,0,sizeof v->more);for(int k=0;k<K;k++)v->odds[k]=-INFINITY;
 v->most=v->instead=0;if(b->finished||n<=0)return;
 float skill=skillOf[b->budget];
 if(n==1){ // an I. At skill 0 it lands anywhere
  Board a[MAXC];int m=choices(b,0,a),hits=0;for(int j=0;j<m;j++)hits+=a[j].tetrises>b->tetrises;
  if(!hits)return;
  float p=skill>0?1:hits/(float)m;v->odds[0]=logOdds(p);for(int k=0;k<K;k++)v->more[k][0]=p;return;
 }
 int cells=0;for(int i=0;i<20;i++)cells+=__builtin_popcount(b->rows[i]);
 int most=(cells+4*n)/40;if(most>n)most=n;if(most>K)most=K;
 v->most=most;if(!most)return;
#if JUDGE
 float p[K],z[K];int open=known(b,n,p);Board x=*b;x.horizon=n;x.budget=0;Cache c;cacheAt=1;cached(&x,&judgeNet,&c);cacheAt=0;
 memcpy(z,judgeHead.w[D],sizeof z);mul(D,K,1,c.sum,(const float*)(judgeHead.w+0),z);
 for(int k=0;k<most;k++)v->odds[k]=k<open?z[k]:logOdds(p[k]);
 v->at=*b;v->left=n;
#else
 answer(b,n,v);
#endif
}
static void view(const Board *b,int n,View *v){glance(b,n,v);fill(v);}
typedef void Sees(const Board *,int,View *);
// The odds of each of the m landings of one piece, for every goal, and the chances that follow. after: what the player says after each.
static void place(const Board *b,const Board *a,View *after,int m,float part[K][MAXC],View *v){
 float skill=skillOf[b->budget];memset(v,0,sizeof *v);
 for(int k=0;k<K;k++){
  float w[MAXC],top=-INFINITY,sum=0;
  for(int c=0;c<m;c++){int t=a[c].tetrises-b->tetrises;w[c]=t>k?INFINITY:after[c].odds[k-t];if(w[c]>top)top=w[c];}
  v->odds[k]=top; // for turnTo: only whether it can be
  if(top==-INFINITY&&skill>0)continue;
  for(int c=0;c<m;c++)sum+=part[k][c]=skill==0?1:w[c]==top?1:skill==INFINITY||top==INFINITY||w[c]==-INFINITY?0:expf(skill*(w[c]-top));
  if(JUDGE&&skill<INFINITY){sum=0;for(int c=0;c<m;c++){if(part[k][c]<1e-7f)part[k][c]=0;sum+=part[k][c];}}
  if(skill==INFINITY){int one=0;for(int c=0;c<m;c++){part[k][c]=part[k][c]&&!one;one|=part[k][c]>0;}sum=1;}
  for(int c=0;c<m;c++)if((part[k][c]/=sum)>0){
   fill(after+c);int t=a[c].tetrises-b->tetrises;const float *f=after[c].more[k<t?0:k-t];
   for(int j=0;j<K;j++)v->more[k][j]+=part[k][c]*(j<t?1:f[j-t]);
  }
 }
 if(skill>0){turnTo(v);for(int k=0;k<K;k++)if(v->odds[k]==-INFINITY){
  if(v->odds[v->instead]>-INFINITY)memcpy(part[k],part[v->instead],m*sizeof(float));else for(int c=0;c<m;c++)part[k][c]=1.f/m;}}
}
static int pickBy(const float *part,int m,Pieces *r){float x=uniform(r);int c=0;while(c<m-1&&(x-=part[c])>=0)c++;while(c&&part[c]==0)c--;return c;}
// The mean over the seven pieces of what follows, for every goal, one step further than the network says. For piece q also its landings and their odds.
static void oneStep(const Board *b,int n,Sees *sees,int q,float y[K][K],Board *landed,float part[K][MAXC],int *landings){
 memset(y,0,K*K*sizeof(float));int pieces=n==1?1:7;if(landings)*landings=0;
 for(int t=0;t<pieces;t++){
  Board a[MAXC];static View after[MAXC*4];View *mine=n<4?after+MAXC*n:after,v;float own[K][MAXC];int m=choices(b,t,a);if(!m)continue;
  for(int c=0;c<m;c++)sees(a+c,n-1,mine+c);
  place(b,a,mine,m,own,&v);
  for(int k=0;k<K;k++)for(int j=0;j<K;j++)y[k][j]+=v.more[k][j]/pieces;
  if(t==q&&landings){memcpy(landed,a,m*sizeof *a);memcpy(part,own,sizeof own);*landings=m;}
 }
}
typedef struct {Board b;int most,instead;float y[K][K],v[K][K];} Lesson;
static Lesson lesson[N];static int wants[Streams];
static void start(int j){
 live[j]=(Board){0};live[j].budget=2+(int)(uniform(&donors)*BUDGETS);left[j]=uniform(&donors)<.5?CAP:10*(2+(int)(8*uniform(&donors)));
 int g=1+(int)(uniform(&donors)*K);wants[j]=g<left[j]/10?g:left[j]/10;games++;
}
static void gather100(void){
 static int next[N],made[N];static float carry[N][K];
 for(int i=0;i<N;i++){
  int j=cursor;cursor=(cursor+1)%Streams;Board b=live[j];int n=left[j],piece=nextPiece(&stream[j]);Lesson *e=lesson+i;View v;
  view(&b,n,&v);e->b=b;e->b.horizon=n;e->most=v.most;e->instead=v.instead;memcpy(e->v,v.more,sizeof e->v);
  Board a[MAXC];float part[K][MAXC];int m;oneStep(&b,n,glance,piece,e->y,a,part,&m);
  Board go=b;go.finished=1;int g=wants[j]-1;made[i]=0;memset(carry[i],0,sizeof carry[i]);
  if(m){int c=pickBy(part[g],m,&shuffle);go=a[c];made[i]=go.tetrises>b.tetrises;for(int k=0;k<K;k++){float x=part[k][c]/part[g][c];carry[i][k]=TRACE*(x<1?x:1);}}
  wants[j]-=made[i];if(wants[j]<1){wants[j]=1;wins++;}
  left[j]--;go.score=go.linesCleared=go.tetrises=0;live[j]=go;next[i]=!go.finished&&left[j]>1;if(!next[i])start(j);
 }
 for(int i=N-1;i>=0;i--){
  int h=i+Streams,t=made[i];if(!next[i]||h>=N)continue;
  for(int k=0;k<K;k++){int r=k<t?0:k-t;if(r>=lesson[h].most)r=lesson[h].instead;for(int j=t;j<K;j++)lesson[i].y[k][j]+=carry[i][k]*(lesson[h].y[r][j-t]-lesson[h].v[r][j-t]);}
 }
}
static void learn(void){
 gather100();loss=0;
 for(int epoch=0;epoch<Epochs;epoch++){
  static int order[N];for(int i=0;i<N;i++)order[i]=i;
  for(int i=0;i<N;i++){int k=i+(int)(uniform(&shuffle)*(N-i)),t=order[i];order[i]=order[k];order[k]=t;}
  for(int i=0;i<N;i+=Mini){
   static Table dt;static Net g;static Heads gh;memset(&dt,0,sizeof dt);memset(&g,0,sizeof g);memset(&gh,0,sizeof gh);
   for(int at=i;at<i+Mini;at++){
    Lesson *e=lesson+order[at];if(!e->most)continue;
    Cache c;forward(&e->b,&s.net,&online,&c);float z[O],d[O]={0};memcpy(z,heads.net.w[D],sizeof z);mul(D,O,1,c.sum,(const float*)(heads.net.w+0),z);
    for(int k=0;k<e->most;k++)for(int j=0;j<e->most;j++){ // as in goals.c
     float v=e->v[k][j],w=(v>1e-6f?v:1e-6f)*(1-v>.01f?1-v:.01f),x=(squash(z[k*K+j])-e->y[k][j])/WEIGH(w);
     x=x>5?5:x<-5?-5:x;if(j==k)x*=GOALWEIGHT;d[k*K+j]=x;if(!epoch)loss+=fabsf(x)/N;
    }
    for(int k=0;k<O;k++)gh.w[D][k]+=d[k];
    for(int h=0;h<D;h++){
     float sum=0,x=c.sum[h];const float *w=heads.net.w[h];float *to=gh.w[h];
#pragma omp simd reduction(+:sum)
     for(int k=0;k<O;k++){sum+=d[k]*w[k];to[k]+=d[k]*x;}
     pull[h]=sum;
    }
    backBoth(&c,0,0,&g,&dt,&e->b);
   }
   kernelGradient(&g,&dt);update(&g);
   for(int h=0;h<=D;h++)for(int k=0;k<O;k++)step(&heads.net.w[h][k],&heads.m.w[h][k],&heads.v.w[h][k],gh.w[h][k]);
  }
 }
 ema();for(int h=0;h<=D;h++)for(int k=0;k<O;k++)heads.target.w[h][k]+=(FOLLOW)*(heads.net.w[h][k]-heads.target.w[h][k]);
}
#define ALL(f) (EACH(f,s.net)&&EACH(f,heads.net)&&EACH(f,s.target)&&EACH(f,heads.target)&&EACH(f,s.m)&&EACH(f,s.v)&&EACH(f,heads.m)&&EACH(f,heads.v)&&EACH(f,live)&&EACH(f,stream)&&EACH(f,shuffle)&&EACH(f,donors)&&EACH(f,left)&&EACH(f,wants)&&EACH(f,cursor)&&EACH(f,done))
static void keep(const char *name){FILE *h=fopen(name,"wb");assert(h&&ALL(fwrite));assert(!fclose(h));}
static void skillModel(const char *name){FILE *h=fopen(name,"rb");assert(h&&EACH(fread,s.target)&&EACH(fread,heads.target)&&fgetc(h)==EOF);fclose(h);build(&s.target,&slow);}
static void fromGoals(const char *name){ // a model of src/goals.c, whose network lacks the inputs for skill
 enum {New=Extra*sizeof s.net.dense[0],Before=offsetof(Net,dense)+sizeof s.net.dense-New,After=sizeof(Net)-Before-New};
 FILE *h=fopen(name,"rb");Head one;assert(h);memset(&s.net,0,sizeof s.net);
 assert(fread(&s.net,Before,1,h)==1&&fread((char*)&s.net+Before+New,After,1,h)==1&&EACH(fread,one)&&fgetc(h)==EOF);fclose(h);
 for(int i=0;i<=D;i++)for(int k=0;k<K;k++)for(int j=0;j<K;j++)heads.net.w[i][k*K+j]=one.w[i][j];
 s.target=s.net;heads.target=heads.net;
}
static void ready(void){
 initTables();initBasis();initSkills();tableSetup();
#if JUDGE
 const char *name=getenv("JUDGE_NET");assert(name);fromGoals(name);judgeNet=s.net;for(int i=0;i<=D;i++)for(int k=0;k<K;k++)judgeHead.w[i][k]=heads.net.w[i][k];
 cacheAt=1;build(&judgeNet,&judgeTable);tabulate(&judgeNet,&judgeTable);cacheAt=0;memset(&s,0,sizeof s);memset(&heads,0,sizeof heads);
#endif
}
#ifndef SKILL_TEST
int main(int argc,char **argv){
 if(argc==7&&!strcmp(argv[1],"play")){
  int first=atoi(argv[2]),count=atoi(argv[3]),goal=atoi(argv[5]);double t=atof(argv[4]);assert(goal>0&&goal<=K&&t>=0&&t<=1);ready();setSkill(1,t);skillModel(argv[6]);
  printf("game,goal,t,final,topped");for(int h=CAP;h>0;h-=10)for(int k=1;k<=K;k++)printf(",at%d_%d",h,k);putchar('\n');
  for(int g=first;g<first+count;g++){
   Pieces r={mix64(g+0x7e4ull)},luck={mix64(g+0x51aull)};Board b={0};b.budget=1;int want=goal;static float says[10][K];for(int i=0;i<10;i++)says[i][0]=-1;
   for(int h=CAP;h>0&&!b.finished;h--){
    if(h%10==0){View v;view(&b,h,&v);for(int k=0;k<K;k++)says[10-h/10][k]=k<b.tetrises?1:v.more[want-1][k-b.tetrises];}
    int q=nextPiece(&r);if(h==1)q=0;
    Board a[MAXC];static View after[MAXC];View v;float part[K][MAXC];int m=choices(&b,q,a);if(!m){b.finished=1;break;}
    for(int c=0;c<m;c++)glance(a+c,h-1,after+c);
    place(&b,a,after,m,part,&v);
    if(h==1&&skillOf[1]>0){int c=0;for(int i=0;i<m;i++)if(a[i].tetrises>b.tetrises)c=i;b=a[c];break;}
    int made=b.tetrises;b=a[pickBy(part[want-1],m,&luck)];want-=b.tetrises-made;if(want<1)want=1;
   }
   printf("%d,%d,%g,%d,%d",g,goal,t,b.tetrises,b.finished);for(int i=0;i<10;i++)for(int k=0;k<K;k++)if(says[i][0]<0)putchar(',');else printf(",%.5g",says[i][k]);putchar('\n');
  }
  return 0;
 }
 if(argc==6&&!strcmp(argv[1],"init")){
  ready();fromGoals(argv[2]);uint32_t seed=strtoul(argv[3],0,10);shuffle.state=seed^0xd7b82ae1u;donors.state=seed^0xa3cf7125u;
  for(int j=0;j<Streams;j++){stream[j].state=seed+11111111u*(j+1);start(j);}
  keep(argv[4]);FILE *f=fopen(argv[5],"w");assert(f);fputs("update,seconds,games,wins,loss\n",f);fclose(f);
  return 0;
 }
 assert(argc==4&&!strcmp(argv[1],"--resume"));int end=atoi(argv[3]);ready();
 FILE *h=fopen(argv[2],"rb");assert(h&&ALL(fread)&&fgetc(h)==EOF);fclose(h);assert(done<end);build(&s.net,&online);build(&s.target,&slow);
 FILE *log=fopen("training.csv","a");assert(log);struct timespec a,b;clock_gettime(CLOCK_MONOTONIC,&a);
 learningRate=getenv("TRAIN_RATE")?strtof(getenv("TRAIN_RATE"),0):baseRate;assert(learningRate>0);
 while(done<end){
  adamStep=done*(long)Epochs*(N/Mini);learn();done++;
  if(done%10==0){clock_gettime(CLOCK_MONOTONIC,&b);fprintf(log,"%d,%.1f,%lld,%lld,%.4f\n",done,b.tv_sec-a.tv_sec+1e-9*(b.tv_nsec-a.tv_nsec),games,wins,loss);games=wins=0;}
 }
 fclose(log);char name[40];sprintf(name,"model-%d.bin",done);h=fopen(name,"wb");assert(h&&EACH(fwrite,s.target)&&EACH(fwrite,heads.target));assert(!fclose(h));keep("state.bin");
}
#endif
