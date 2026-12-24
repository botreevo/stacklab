/* One network for every strength. A landing is picked by its log odds plus WEIGHT times those of an opinion: a copy of such a network from very early in its
   training, which never changes. The network learns the chance of each goal when landings are picked that way, so it plays as well as it can with that handicap.
   The opinion only picks. If it were part of the chance being learned, the network would learn to cancel it.
     strengths begin START STATE SEED                       START: a goals network, all its units kept
     strengths train STATE OPINION UPDATES TOTAL SECONDS DIR   on to UPDATES updates or for SECONDS, saving STATE every 5 minutes. The rate falls from PEAK (.001) to a
                                                            thirtieth on a cosine over TOTAL. Then writes DIR/WEIGHT.bin, a plain goals network for each weight
     strengths play FIRST GAMES GOAL WEIGHT MODEL OPINION   a line a game: game,goal,made,won,final,topped, by dropplay.c's rules
     strengths spread SPOTS MODEL OPINION                   how far apart a board's landings are, by the network and by the opinion at weight 1. SPOTS=file in play writes the boards
     TRAIL=file in play writes the board after every landing
   An update is goals.c's, for one weight: FULL of the time (1/3) for 0, else any other evenly. Each weight has its own games and its own biases, of the hidden
   units and of the outputs, which is how the network knows its handicap. Everything else is shared.
   CORRECT=1 in the environment for begin: START stays as it is and is what plays at weight 0. Every other weight plays with START's weights + the opinion's share of the
   say x one correction of the same shape, and its own biases. No updates go to weight 0.
   Build as goals.c with KNOWNI=1, EVENLY=1, CACHES=2, SWIFT=1. */
#define main goalsMain
#define OPINION
#include "goals.c"
#undef main
static const float weight[]={0,8,16,24,32,40,52,64,80,100,130,170};
enum{Settings=sizeof weight/4,Weights=sizeof(Net)/4,Tops=sizeof(Head)/4,Constant=Spatial+15}; // the 16th input is always 1
typedef struct {float net[Weights],head[Tops],bias[Settings][D],last[Settings][K];} All;
static struct {
 All base,follows,first,second,mean; // the learner, the playing network, Adam's two averages, and the slow average that is written
 struct {Board live[Streams];Pieces stream[Streams];int left[Streams],goal[Streams],cursor;} own[Settings];
 Pieces r,shuffle,donors;long done;
 int correct;All start; // CORRECT=1: START never changes, and base, follows and mean hold a correction to it
} w;
// The correction's strength: the opinion's share of the say by START's and the opinion's spread (the spread mode), so 0 at weight 0.
static float scale(int k){float o=weight[k]*.09787f;return o/(o+1.44566f);}
static Net early;static Head earlyHead;static Table earlyTable;static float handicap;
static void whole(const char *f,Net *n,Head *h){FILE *x=fopen(f,"rb");assert(x&&fread(n,sizeof *n,1,x)==1&&fread(h,sizeof *h,1,x)==1&&fgetc(x)==EOF);fclose(x);}
static void opinion(const char *f){whole(f,&early,&earlyHead);cacheAt=1;build(&early,&earlyTable);tabulate(&early,&earlyTable);cacheAt=0;}
static void odds(const Head *h,const Cache *c,float *z){memcpy(z,h->w[D],K*sizeof *z);mul(D,K,1,c->sum,(const float*)(h->w+0),z);}
// After landing a with n-1 pieces to come: the chances of k more counted from b, and what the landing is picked by.
static void landed(const Board *b,const Board *a,int n,float *q,float *say){
 float p[K],z[K];int most=known(a,n-1,p),t=a->tetrises>b->tetrises;for(int k=0;k<K;k++)z[k]=a->finished&&n>1?-1e9f:0;
 if(!a->finished&&n>1){
  Board x=*a;x.horizon=n-1;Cache c;cached(&x,&s.target,&c);odds(&head.target,&c,z);for(int k=0;k<most;k++)p[k]=squash(z[k]);
  if(handicap){float o[K];cacheAt=1;cached(&x,&early,&c);cacheAt=0;odds(&earlyHead,&c,o);for(int k=0;k<K;k++)z[k]+=handicap*o[k];}
 }
 if(t){q[0]=1;say[0]=1e9f;}memcpy(q+t,p,(K-t)*sizeof *q);memcpy(say+t,z,(K-t)*sizeof *say);
}
static void get(const All *a,int k,Net *n,Head *h){memcpy(n,a->net,sizeof *n);memcpy(h,a->head,sizeof *h);memcpy(n->dense[Constant],a->bias[k],sizeof a->bias[k]);memcpy(h->w[D],a->last[k],sizeof a->last[k]);}
static void put(All *a,int k,const Net *n,const Head *h){memcpy(a->net,n,sizeof *n);memcpy(a->head,h,sizeof *h);memcpy(a->bias[k],n->dense[Constant],sizeof a->bias[k]);memcpy(a->last[k],h->w[D],sizeof a->last[k]);}
static void getNet(const All *a,int k,Net *n,Head *h){
 get(a,k,n,h);if(!w.correct)return;
 float g=scale(k);for(int i=0;i<Weights;i++)((float*)n)[i]=w.start.net[i]+g*a->net[i];for(int i=0;i<Tops;i++)((float*)h)[i]=w.start.head[i]+g*a->head[i];
 memcpy(n->dense[Constant],a->bias[k],sizeof a->bias[k]);memcpy(h->w[D],a->last[k],sizeof a->last[k]);
}
static void putNet(All *a,int k,const Net *n,const Head *h){
 put(a,k,n,h);if(!w.correct)return;
 float g=1/scale(k);assert(k);for(int i=0;i<Weights;i++)a->net[i]=g*(((const float*)n)[i]-w.start.net[i]);for(int i=0;i<Tops;i++)a->head[i]=g*(((const float*)h)[i]-w.start.head[i]);
}
static void swapIn(int k){memcpy(live,w.own[k].live,sizeof live);memcpy(stream,w.own[k].stream,sizeof stream);memcpy(left,w.own[k].left,sizeof left);memcpy(goal,w.own[k].goal,sizeof goal);cursor=w.own[k].cursor;}
static void swapOut(int k){memcpy(w.own[k].live,live,sizeof live);memcpy(w.own[k].stream,stream,sizeof stream);memcpy(w.own[k].left,left,sizeof left);memcpy(w.own[k].goal,goal,sizeof goal);w.own[k].cursor=cursor;}
static void store(const char *f){char t[600];snprintf(t,sizeof t,"%s.new",f);FILE *h=fopen(t,"wb");assert(h&&fwrite(&w,sizeof w,1,h)==1);assert(!fclose(h)&&!rename(t,f));}
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+1e-9*t.tv_nsec;}
typedef struct {Board b;int left,aim;} Spot;static FILE *spots,*trail;
static void spread(const char *f){ // over all pieces: how far landings are from their board's mean, in log odds of what is aimed at. Not those that end the game or make a Tetris
 FILE *x=fopen(f,"rb");assert(x);Spot t;double own=0,other=0;long n=0;
 while(fread(&t,sizeof t,1,x)==1)for(int q=0;q<7;q++){
  Board a[MAXC];int m=choices(&t.b,q,a),c=0;double u[MAXC],v[MAXC],su=0,sv=0;
  for(int j=0;j<m;j++)if(!a[j].finished&&a[j].tetrises==t.b.tetrises){float p[K],z[K],y[K];handicap=0;landed(&t.b,a+j,t.left,p,z);handicap=1;landed(&t.b,a+j,t.left,p,y);u[c]=z[t.aim-1];v[c]=y[t.aim-1]-z[t.aim-1];su+=u[c];sv+=v[c++];}
  for(int j=0;j<c;j++){own+=(u[j]-su/c)*(u[j]-su/c);other+=(v[j]-sv/c)*(v[j]-sv/c);}n+=c;
 }
 fclose(x);printf("%.5f,%.5f,%ld\n",sqrt(own/n),sqrt(other/n),n);
}
static void plays(int first,int games,int want){
 for(int g=first;g<first+games;g++){
  Pieces r={mix64(g+0x7e4ull)};Board b={0};int over=0,won=0,made=0;
  for(int h=CAP;h>0;h--){
   int k=want-b.tetrises,most=4*h;for(int y=0;y<20;y++)most+=__builtin_popcount(b.rows[y]);most=most/40<h?most/40:h;
   if(!over&&k<=0){over=won=1;made=want;}
   if(!over&&k>most){over=1;made=b.tetrises;}
   int q=nextPiece(&r);if(h==1)q=0;Board a[MAXC];int m=choices(&b,q,a),best=0;if(!m){b.finished=1;break;}
   if(over)k=won||!most?1:most;
   if(spots&&h>1&&h%10==g%10){Spot t={b,h,k};assert(fwrite(&t,sizeof t,1,spots)==1);}
   float top=-INFINITY;for(int j=0;j<m;j++){float p[K],z[K];landed(&b,a+j,h,p,z);if(z[k-1]>top)top=z[k-1],best=j;}
   b=a[best];if(trail){fprintf(trail,"%d,%d,%d,%d,%d,",g,h,q,k,b.tetrises);for(int y=0;y<20;y++)fprintf(trail,"%03x",b.rows[y]);fputc(10,trail);}if(b.finished)break;
  }
  if(!over){won=b.tetrises>=want;made=won?want:b.tetrises;}
  printf("%d,%d,%d,%d,%d,%d\n",g,want,made,won,b.tetrises,b.finished);
 }
}
int main(int argc,char **argv){
 assert(argc>1);initTables();initBasis();tableSetup();
 if(!strcmp(argv[1],"play")){assert(argc==8);if(getenv("TRAIL")){assert(trail=fopen(getenv("TRAIL"),"w"));fputs("game,pieces_left_before,piece,aim,tetrises_after,rows_after\n",trail);}if(getenv("SPOTS"))assert(spots=fopen(getenv("SPOTS"),"wb"));model(argv[6]);build(&s.target,&slow);opinion(argv[7]);handicap=atof(argv[5]);assert(atoi(argv[4])>0&&atoi(argv[4])<=K);plays(atoi(argv[2]),atoi(argv[3]),atoi(argv[4]));return 0;}
 if(!strcmp(argv[1],"spread")){assert(argc==5);model(argv[3]);build(&s.target,&slow);opinion(argv[4]);spread(argv[2]);return 0;}
 if(!strcmp(argv[1],"begin")){
  assert(argc==5);static Net n;static Head h;whole(argv[2],&n,&h);uint32_t seed=strtoul(argv[4],0,10);memcpy(w.base.net,&n,sizeof n);memcpy(w.base.head,&h,sizeof h);
  for(int k=0;k<Settings;k++){memcpy(w.base.bias[k],n.dense[Constant],sizeof w.base.bias[k]);memcpy(w.base.last[k],h.w[D],sizeof w.base.last[k]);}
  w.start=w.base;w.correct=getenv("CORRECT")&&atoi(getenv("CORRECT"));if(w.correct){memset(w.base.net,0,sizeof w.base.net);memset(w.base.head,0,sizeof w.base.head);}
  w.follows=w.mean=w.base;w.r.state=seed*7919u+5;shuffle.state=seed^0xd7b82ae1u;donors.state=seed^0xa3cf7125u;
  for(int k=0;k<Settings;k++){for(int j=0;j<Streams;j++){stream[j].state=seed+11111111u*(k*Streams+j+1);begin(j);}swapOut(k);}
  w.shuffle=shuffle;w.donors=donors;store(argv[3]);return 0;
 }
 assert(argc==8&&!strcmp(argv[1],"train"));FILE *f=fopen(argv[2],"rb");assert(f&&fread(&w,sizeof w,1,f)==1&&fgetc(f)==EOF);fclose(f);opinion(argv[3]);
 long until=atol(argv[4]),total=atol(argv[5]);if(w.correct)assert(!getenv("FULL"));double limit=atof(argv[6]),start=now(),saved=start;float peak=getenv("PEAK")?atof(getenv("PEAK")):.001f,full=getenv("FULL")?atof(getenv("FULL")):1/3.f;assert(until<=total);
 int off=getenv("OPINION_OFF")!=0; // a control: everything else the same
 shuffle=w.shuffle;donors=w.donors;char name[600];snprintf(name,sizeof name,"%s/log.csv",argv[7]);FILE *log=fopen(name,"a");assert(log);
 for(;w.done<until&&now()-start<limit;){
  if(w.correct)full=0;int k=uniform(&w.r)<full?0:1+(int)(uniform(&w.r)*(Settings-1));learningRate=peak*(.033f+.967f*.5f*(1+cosf((float)M_PI*w.done/total)));handicap=off?0:weight[k];if(w.correct)learningRate*=scale(k); // so that every setting moves the correction alike
  getNet(&w.base,k,&s.net,&head.net);getNet(&w.follows,k,&s.target,&head.target);get(&w.first,k,&s.m,&head.m);get(&w.second,k,&s.v,&head.v);build(&s.net,&online);build(&s.target,&slow);
  swapIn(k);games=wins=0;train();swapOut(k);
  putNet(&w.base,k,&s.net,&head.net);putNet(&w.follows,k,&s.target,&head.target);put(&w.first,k,&s.m,&head.m);put(&w.second,k,&s.v,&head.v);w.done++;
  float e=1.f/(w.done<1000?w.done:1000);for(long i=0;i<(long)(sizeof w.mean/4);i++)((float*)&w.mean)[i]+=e*(((float*)&w.follows)[i]-((float*)&w.mean)[i]);
  fprintf(log,"%ld,%.1f,%g,%lld,%lld,%.4f\n",w.done,now()-start,weight[k],games,wins,loss);w.shuffle=shuffle;w.donors=donors;
  if(now()-saved>300){fflush(log);store(argv[2]);saved=now();}
 }
 fclose(log);store(argv[2]);static Net n;static Head h;
 for(int k=0;k<Settings;k++){getNet(&w.mean,k,&n,&h);snprintf(name,sizeof name,"%s/%g.bin",argv[7],weight[k]);f=fopen(name,"wb");assert(f&&fwrite(&n,sizeof n,1,f)==1&&fwrite(&h,sizeof h,1,f)==1);assert(!fclose(f));}
}
