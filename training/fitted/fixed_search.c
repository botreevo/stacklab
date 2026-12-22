// Continue the generator network on a fixed set of boards labelled once by search, passed over several times.
// usage: fixed_search label WEAKEN SEED SECONDS TEACHER.weights OUT.set
//        fixed_search fit SET.set ORDER SECONDS TEACHER.weights OUT.weights [LEARNING_RATE [LEVEL_WEIGHT]]
//        fixed_search eval SET.set - - NETWORK.weights OUT   points lost to the labels' choices, by game
//          For a network of the generator's size OUT is -. A wider one is OUT, with any generator file before it.
//   WEAKEN 0: every move is the teacher's or the search's
//          1: 5% random moves in the weak stretches
//          2: in the weak stretches of each game, 10-50% random moves or a draw among the better landings
//   ORDER seeds the order of the boards, so fits to one set that differ only in ORDER show the luck of a fit.
// Games alternate a weak stretch of 1-20 moves with a normal stretch of 1-40. Only boards from normal
// stretches are kept, so some come just after the mistakes and some after a recovery. The moves themselves
// are never a target: a board is learned from the search's values for all its landings.
// SECONDS is CPU time. fit also reads HELD, a list of sets it must not learn from, and reports on each.
// FALLOFF=f,floor and REGRET=weight,softness and SHORTLIST=k change the loss: see distil_search.c.
// RACES=file races the result greedily on blocks 0-3. Needed for a wider network, which race can't load.
// STATE=file saves the fit there every minute, and carries on from it if it exists.
// A set is the same every time for the same arguments, but for how many games fit in SECONDS.
// BOARDS=n uses only the first n boards of the set.
// When labelling, DEEPEST=k values the best k landings one piece deeper. Build with -DREPLIES=2 or 3 for that.
// Set PRUNER_NET and PRUNE as for race when labelling.
#define DISTIL_MAIN distil_main
#include "distil_search.c"
typedef struct { Board b; int left,piece,n; size_t at; } Sample; // left: pieces after this one
typedef struct { Sample *s; float *y; int n,room; size_t used,space; int deaths,games; } Set;

static int weakMove(const Board *b,const Board *a,int n,int left,double random,double heat,Pieces *p){
  if(random>0&&uniform(p)<random) return (int)(uniform(p)*n);
  float u[MAXC],top=-INFINITY; int best=0;
  for(int i=0;i<n;i++){ u[i]=a[i].score-b->score+(a[i].finished||!left?0:value(a[i],left)); if(u[i]>top){ top=u[i]; best=i; } }
  if(heat<=0) return best;
  double sum=0; for(int i=0;i<n;i++) sum+=exp((u[i]-top)/heat);
  double r=uniform(p)*sum; for(int i=0;i<n;i++) if((r-=exp((u[i]-top)/heat))<0) return i;
  return best;
}
// Value the best few landings again, one piece deeper. The rest move by the same average amount, so that a
// deeper search's higher values do not themselves favour the landings that got one.
static int deepest=0;
static void deepen(const Board *b,const Board *a,int n,int left,float *y){
  int best[16],k=0; float old[16],shift=0; if(left<2) return;
  for(;k<deepest&&k<n;k++){ int top=-1; float u=-INFINITY;
    for(int i=0;i<n;i++){ int seen=a[i].finished; for(int j=0;j<k;j++) seen|=best[j]==i; float v=.001f*(a[i].score-b->score)+y[i]; if(!seen&&v>u){ u=v; top=i; } }
    if(top<0) break; best[k]=top; }
  for(int j=0;j<k;j++){ int i=best[j]; old[j]=y[i]; y[i]=.001f*ahead(a[i],left,1); shift+=(y[i]-old[j])/k; }
  for(int i=0;i<n;i++){ int seen=a[i].finished; for(int j=0;j<k;j++) seen|=best[j]==i; if(!seen) y[i]+=shift; }
}
// Whole games until the CPU time or the number of boards runs out. After a top-out the board is cleared and
// the count of pieces left carries on, so weak play does not leave the ends of races unseen.
static Set collect(int weaken,unsigned seed,double seconds){
  Set q={.room=1<<16,.space=1<<21}; q.s=malloc(q.room*sizeof*q.s); q.y=malloc(q.space*sizeof*q.y);
  double end=cpu()+seconds;
  for(unsigned game=0;cpu()<end;game++){
    Pieces p={seed+7919u*game}; Board b={0}; double random=0,heat=0; q.games++;
    if(weaken==1) random=.05;
    if(weaken==2){ int k=(int)(uniform(&p)*6); if(k<3) random=(double[]){.1,.25,.5}[k]; else heat=(double[]){100,300,1000}[k-3]; }
    int weak=1+(int)(uniform(&p)*20),normal=1+(int)(uniform(&p)*40);
    for(int left=RACE_H-1;left>=0;left--){
      Board a[MAXC]; int piece=nextPiece(&p),n=choices(&b,piece,a),k=0;
      if(!n){ b=(Board){0}; q.deaths++; continue; }
      if(weak){ weak--; k=weakMove(&b,a,n,left,random,heat,&p); }
      else{
        if(q.n==q.room) q.s=realloc(q.s,(q.room*=2)*sizeof*q.s);
        if(q.used+n>q.space) q.y=realloc(q.y,(q.space*=2)*sizeof*q.y);
        assert(q.s&&q.y); float *y=q.y+q.used,top=-INFINITY; label(a,n,left,0,y); if(deepest) deepen(&b,a,n,left,y);
        for(int i=0;i<n;i++){ float u=.001f*(a[i].score-b.score)+y[i]; if(u>top){ top=u; k=i; } }
        q.s[q.n++]=(Sample){b,left,piece,n,q.used}; q.used+=n;
        if(!--normal){ weak=1+(int)(uniform(&p)*20); normal=1+(int)(uniform(&p)*40); }
      }
      if(a[k].finished){ b=(Board){0}; q.deaths++; } else b=a[k];
    }
  }
  return q;
}
static void learn(const Set *q,int i,Net *grad,Table *dt,Pieces *p){
  const Sample *z=q->s+i; Board a[MAXC]; int n=choices(&z->b,z->piece,a),bt,bs; assert(n==z->n);
  decision(&z->b,a,n,z->left,q->y+z->at,grad,dt,p,&bt,&bs);
}
static void store(const Set *q,const char *path){
  FILE *f=fopen(path,"wb"); assert(f&&fwrite(q,sizeof*q,1,f)==1&&fwrite(q->s,sizeof*q->s,q->n,f)==(size_t)q->n&&fwrite(q->y,sizeof*q->y,q->used,f)==q->used&&!fclose(f));
}
static Set fetch(const char *path){
  Set q; FILE *f=fopen(path,"rb"); if(!f){ perror(path); exit(1); } assert(fread(&q,sizeof q,1,f)==1);
  q.s=malloc(q.n*sizeof*q.s); q.y=malloc(q.used*sizeof*q.y); assert(q.s&&q.y);
  assert(fread(q.s,sizeof*q.s,q.n,f)==(size_t)q.n&&fread(q.y,sizeof*q.y,q.used,f)==q.used); fclose(f); return q;
}
// Greedy races with the network being fitted, printed as race prints them.
static void raceOurs(const char *path){
  FILE *f=fopen(path,"w"); assert(f); fprintf(f,"block,race,points,topped,tetrises,lines,pieces\n"); static Cache k;
  for(int block=0;block<4;block++) for(int i=0;i<256;i++){
    Pieces p={47319980+block*256+i}; Board b={0}; int left=RACE_H;
    for(;left>0&&!b.finished;left--){
      Board a[MAXC]; int n=choices(&b,nextPiece(&p),a),best=0; float top=-INFINITY; if(!n){ b.finished=1; break; }
      for(int j=0;j<n;j++){ float u=.001f*(a[j].score-b.score); if(!a[j].finished&&left>1){ a[j].horizon=ourTime(a+j,left-1); u+=forward(a+j,&s.net,&online,&k); } if(u>top){ top=u; best=j; } }
      b=a[best];
    }
    fprintf(f,"%d,%d,%d,%d,%d,%d,%d\n",block,i,b.score,b.finished,b.tetrises,b.linesCleared,RACE_H-left);
  }
  fclose(f);
}
// Everything a fit needs to carry on after the machine restarts, written once a minute of CPU time.
typedef struct { int step,mark,at; long seen; double spent; Pieces g; } Progress;
static int checkpoint(const char *path,Progress *z,int *order,int n,int out){
  char part[600]; snprintf(part,sizeof part,"%s.part",path); FILE *f=fopen(out?part:path,out?"wb":"rb"); if(!f) return 0;
#define PASS(p,size,k) assert((out?fwrite(p,size,k,f):fread(p,size,k,f))==(size_t)(k))
  PASS(z,sizeof*z,1); PASS(&s,sizeof s,1); PASS(order,sizeof*order,n);
  fclose(f); if(out) assert(!rename(part,path)); return 1;
}
static Set held[8]; static char *name[8]; static int sets;
static void test(Pieces *p){
  for(int k=0;k<sets;k++){ for(int i=0;i<held[k].n;i++) learn(held+k,i,0,0,p); printf("  held out %s: ",name[k]); report(); puts(""); }
  fflush(stdout);
}
int main(int argc,char **argv){
  assert(argc>=7); setup(argv[5]);
  if(!strcmp(argv[1],"label")){
    int weaken=atoi(argv[2]); if(getenv("DEEPEST")) deepest=atoi(getenv("DEEPEST")); assert(deepest<=16&&(!deepest||REPLIES)); assert(pruneReplies&&weaken>=0&&weaken<3); Set q=collect(weaken,atoi(argv[3])*100000007u,atof(argv[4])); store(&q,argv[6]);
    double height=0; for(int i=0;i<q.n;i++) height+=maxHeight(&q.s[i].b);
    printf("%d boards, %.1f labels each, %d games, %d top-outs, mean height %.2f\n",q.n,(double)q.used/q.n,q.games,q.deaths,height/q.n); return 0;
  }
  if(!strcmp(argv[1],"eval")){
    load(); FILE *f; Set q=fetch(argv[2]); if(getenv("BOARDS")&&atoi(getenv("BOARDS"))<q.n) q.n=atoi(getenv("BOARDS"));
    if(WIDE&&strcmp(argv[6],"-")){ f=fopen(argv[6],"rb"); assert(f&&fread(&s.net,sizeof s.net,1,f)==1&&fgetc(f)==EOF); fclose(f); build(&s.net,&online); }
    Pieces p={1}; puts("game,decisions,regret"); int game=0;
    for(int i=0;i<q.n;i++){ learn(&q,i,0,0,&p); // pieces left only goes up between games
      if(i+1==q.n||q.s[i+1].left>q.s[i].left){ printf("%d,%ld,%.4f\n",game++,count,1000*regret); count=regret=0; } }
    if(getenv("RACES")) raceOurs(getenv("RACES")); return 0;
  }
  assert(!strcmp(argv[1],"fit")); load(); unsigned seed=atoi(argv[3]); Pieces g={seed*7919u+17}; double budget=atof(argv[4]);
  float rate=argc>7?atof(argv[7]):.0003f; if(argc>8) levelWeight=atof(argv[8]);
  char *t; if((t=getenv("FALLOFF"))) sscanf(t,"%f,%f",&falloff,&floorWeight); if((t=getenv("SHORTLIST"))) shortlist=atoi(t); if((t=getenv("REGRET"))) sscanf(t,"%f,%f",&regretWeight,&softness);
  Set q=fetch(argv[2]); if((t=getenv("BOARDS"))&&atoi(t)<q.n) q.n=atoi(t); // whole games in order, but for the last
  char *list=getenv("HELD"); if(list) for(char *t=strtok(strdup(list)," ");t;t=strtok(0," ")){ assert(sets<8); name[sets]=t; held[sets++]=fetch(t); }
  puts("before"); test(&g);
  int *order=malloc(q.n*sizeof*order); for(int i=0;i<q.n;i++) order[i]=i;
  static Net grad; static Table dt; double spent=0,saved=0; int mark=0,at=q.n,first=1; long seen=0; float done=0;
  const char *state=getenv("STATE"); Progress z;
  if(state&&checkpoint(state,&z,order,q.n,0)){ first=z.step+1; mark=z.mark; at=z.at; seen=z.seen; saved=spent=z.spent; g=z.g; done=fmin(1,spent/budget); build(&s.net,&online); printf("carrying on from step %d\n",z.step); }
  for(int step=first;done<1;step++){
    double t=cpu(); memset(&grad,0,sizeof grad); memset(&dt,0,sizeof dt);
    for(int j=0;j<Decisions;j++){
      if(at==q.n){ at=0; for(int i=q.n-1;i>0;i--){ int k=(int)(uniform(&g)*(i+1)),o=order[i]; order[i]=order[k]; order[k]=o; } }
      learn(&q,order[at++],&grad,&dt,&g); seen++;
    }
    update(&grad,&dt,step,rate,done); spent+=cpu()-t; done=fmin(1,spent/budget);
    if((int)(done*5)>mark){ mark=done*5; printf("step %d, %.2f passes, ",step,(double)seen/q.n); report(); puts(""); test(&g); }
    if(state&&spent-saved>60){ saved=spent; z=(Progress){step,mark,at,seen,spent,g}; checkpoint(state,&z,order,q.n,1); }
  }
  save(&s.net,argv[5],argv[6]); if(getenv("RACES")) raceOurs(getenv("RACES"));
}
