// Fit the Zen trainer's network to a frozen set of decisions, valued once by a teacher, with distil_zen.c's loss and
// schedule. The same average teacher and flags as `make distil-average`.
// usage: frozen make SEED DECISIONS TEACHER.bin OUT.set [PLAYER.bin]   value decisions and store them
//        frozen fit SEED STEPS OUT.bin SET [SET ...]                   64 decisions a step, in a new order each pass
//                                                                 RAMP=500: steps for the learning rate to rise
//                                                                 EASY=0: start with this many steps of decisions
//                                                                 in order of filled cells, emptiest first
//        frozen fresh SEED STEPS TEACHER.bin OUT.bin                   the control: as `make`, but never reusing a decision
// Boards come from 4,096 races: half the teacher's play, half the teacher's with 5% random moves. With PLAYER, all
// come from that network's greedy play: added to a first set of equal size, that gives distil_zen.c's mixture.
// A record is a decision: rows, pieces left, piece, count, the largest value as a float, then each landing's
// value below it as a half float, in the order of choices().
#include "../src/zen.c"
#ifndef RACE_H
#define RACE_H CAP
#endif
#if AVERAGE
void average_load(char *); float average_value(const void *,int);
#endif
int gen_load(const char *); float gen_value(const uint32_t *,const uint16_t *,int);
enum { Decisions=64, Slots=4096, LEFTOVER=4*RACE_H>1300?4*RACE_H-1300:0 };
static float teach(const Board *b,int n){ // pieces left to lines left as in src/race.c
  if(b->finished||!n) return 0;
#if AVERAGE
  return average_value(b,n);
#endif
#if !COHORT
  int c=4*n-LEFTOVER; for(int i=0;i<20;i++) c+=__builtin_popcount(b->rows[i]);
  c/=10; return .001f*gen_value(b->cols,b->rows,c>130?130:c<1?1:c);
#endif
}
typedef struct { Board b; int n; Pieces p; int by; } Slot; // by: 0 teacher, 1 teacher with random moves, 2 the player
typedef struct { uint16_t rows[20],left; uint8_t piece,count; float top; } Head;
enum { Most=128 };
typedef struct { Head h; float y[Most]; } Decision;
static Slot slot[Slots]; static Net player; static Table playerTable; static int own; static long at;
static void begin(unsigned seed){
  Pieces g={seed*7919u+17};
  for(int i=0;i<Slots;i++) slot[i]=(Slot){.n=1+(int)(uniform(&g)*RACE_H),.p={seed*100003u+7*i+1},.by=own?2:i%2};
}
// The next decision with at least one landing that survives, and a move onwards in its race.
static void next(Decision *d){
  for(;;){
    Slot *z=slot+at++%Slots; Pieces *p=&z->p; Board a[MAXC]; int piece=nextPiece(p),n=choices(&z->b,piece,a),bt=0,bs=0,alive=0;
    float ut=-INFINITY,us=-INFINITY,top=-INFINITY; assert(n<=Most);
    memcpy(d->h.rows,z->b.rows,sizeof z->b.rows); d->h.left=z->n; d->h.piece=piece; d->h.count=n;
    for(int i=0;i<n;i++){
      float r=.001f*(a[i].score-z->b.score),y=0,v=0;
      if(!a[i].finished&&z->n>1){ y=teach(a+i,z->n-1); alive=1; if(y>top) top=y; if(z->by>=2){ Cache c; a[i].horizon=z->n-1; v=forward(a+i,&player,&playerTable,&c); } }
      d->y[i]=y; if(r+y>ut){ ut=r+y; bt=i; } if(r+v>us){ us=r+v; bs=i; }
    }
    d->h.top=alive?top:0;
    int k=z->by>=2?bs:bt; if(z->by==1&&uniform(p)<.05) k=(int)(uniform(p)*n);
    if(!n||a[k].finished||--z->n==0){ z->b=(Board){0}; z->n=RACE_H; } else z->b=a[k];
    if(alive) return;
  }
}
static double lc,ll,lr; static long count;
static void learn(const Decision *d,Pieces *p,Net *grad,Table *dt){
  Board b={0},a[MAXC]; for(int i=0;i<20;i++) for(int j=0;j<10;j++) if(d->h.rows[i]>>(9-j)&1) flip(&b,i,j);
  int n=choices(&b,d->h.piece,a); assert(n==d->h.count); static Cache c[Most]; float e[Most],w[Most]={0},ut=-INFINITY,us=-INFINITY,ub=0; double W=0,mean=0;
  for(int i=0;i<n;i++){
    float y=d->y[i],r=.001f*a[i].score; e[i]=0;
    if(!a[i].finished&&d->h.left>1){ a[i].horizon=d->h.left-1; e[i]=forward(a+i,&s.net,&online,c+i)-y; w[i]=1; }
    float u=r+y; if(u>ut) ut=u; if(u+e[i]>us){ us=u+e[i]; ub=u; }
  }
  for(int i=0;i<n;i++) if(w[i]>0){ w[i]=.05f+expf((.001f*a[i].score+d->y[i]-ut)/.3f); W+=w[i]; mean+=w[i]*e[i]; }
  if(W>0){ mean/=W; ll+=mean*mean; for(int i=0;i<n;i++) if(w[i]>0){
    float g=e[i]-mean,keep=w[i]>.25f?1:w[i]/.25f; lc+=w[i]/W*g*g;
    if(uniform(p)<keep) back(c+i,(float)(w[i]/W*(g+.1*mean)/Decisions/keep),probability(&s.net,c+i),grad,dt,a+i); } }
  lr+=ut-ub; count++;
}
static void store(const Decision *d,FILE *f){
  _Float16 below[Most]; for(int i=0;i<d->h.count;i++) below[i]=d->h.top-d->y[i];
  assert(fwrite(&d->h,sizeof d->h,1,f)==1&&fwrite(below,2,d->h.count,f)==d->h.count);
}
static void load(const uint8_t *q,Decision *d){
  memcpy(&d->h,q,sizeof d->h); _Float16 below[Most]; memcpy(below,q+sizeof d->h,2*d->h.count);
  for(int i=0;i<d->h.count;i++) d->y[i]=d->h.top-below[i];
}
static const uint8_t *sorting;
static int cells(size_t q){ const Head *h=(const Head *)(sorting+q); int c=0; for(int i=0;i<20;i++) c+=__builtin_popcount(h->rows[i]); return c; }
static int emptier(const void *a,const void *b){ return cells(*(const size_t *)a)-cells(*(const size_t *)b); }
static void fit(unsigned seed,int steps,const uint8_t *data,size_t *where,long sets,const char *out){
  init(seed);
 // Hidden unit 0 starts as pieces left, worth about 27,500 over a race, so the level needn't be learned.
  for(int i=0;i<=F-1;i++) s.net.dense[i][0]=0;
  for(int i=0;i<=D;i++) s.net.residual[i][0]=0;
  for(int j=0;j<D;j++) s.net.residual[0][j]=0;
  s.net.dense[Spatial+14][0]=5; s.net.out[0]=5.5f*CAP/340; build(&s.net,&online);
  Pieces g={seed*7919u+18}; static Net grad; static Table dt; double t0=now(); long k=0;
  float ramp=getenv("RAMP")?atof(getenv("RAMP")):500; long easy=getenv("EASY")?atol(getenv("EASY"))*Decisions:0; assert(easy<=sets);
  if(easy){
    for(long i=0;i<easy;i++){ long m=i+(long)(uniform(&g)*(sets-i)); size_t t=where[i]; where[i]=where[m]; where[m]=t; }
    sorting=data; qsort(where,easy,sizeof *where,emptier);
  }
  for(int step=1;step<=steps;step++){
    memset(&grad,0,sizeof grad); memset(&dt,0,sizeof dt);
    for(int j=0;j<Decisions;j++){
      Decision d;
      if(data){
        if(k==sets) k=0;
        long m=(step-1)*(long)Decisions+j<easy?k:k+(long)(uniform(&g)*(sets-k)); size_t t=where[k]; where[k]=where[m]; where[m]=t; load(data+where[k++],&d);
      } else next(&d);
      learn(&d,&g,&grad,&dt);
    }
    kernelGradient(&grad,&dt);
    learningRate=.002f*(step<ramp?step/ramp:1)*(.02f+.98f*.5f*(1+cosf((float)M_PI*step/steps)));
    update(&grad);
    if(step%(steps/10)==0){ printf("step %d %.0fs centred %.1f level %.1f regret %.2f\n",step,now()-t0,1000*sqrt(lc/count),1000*sqrt(ll/count),1000*lr/count); fflush(stdout); lc=ll=lr=count=0; }
  }
  FILE *f=fopen(out,"wb"); assert(f&&fwrite(&s.net,sizeof(Net),1,f)==1); fclose(f);
}
int main(int argc,char **argv){
  assert(argc>=6); unsigned seed=atoi(argv[2]); long n=atol(argv[3]); initTables(); initBasis();
  if(!strcmp(argv[1],"fit")){
    uint8_t *data=0; size_t size=0;
    for(int i=5;i<argc;i++){ FILE *f=fopen(argv[i],"rb"); assert(f); fseek(f,0,SEEK_END); size_t m=ftell(f); rewind(f); data=realloc(data,size+m); assert(data&&fread(data+size,1,m,f)==m); size+=m; fclose(f); }
    long sets=0; size_t *where=malloc(sizeof *where*(size/sizeof(Head)+1));
    for(size_t q=0;q<size;){ where[sets++]=q; q+=sizeof(Head)+2*((Head *)(data+q))->count; }
    printf("%ld decisions, %.1f bytes each, %.2f passes\n",sets,(double)size/sets,n*(double)Decisions/sets);
    fit(seed,n,data,where,sets,argv[4]); return 0;
  }
  average_load(argv[4]);
  if(!strcmp(argv[1],"fresh")){ begin(seed); fit(seed,n,0,0,0,argv[5]); return 0; }
  assert(!strcmp(argv[1],"make"));
  if(argc>6){ FILE *f=fopen(argv[6],"rb"); assert(f&&fread(&player,sizeof player,1,f)==1); fclose(f); build(&player,&playerTable); own=1; }
  begin(seed); FILE *f=fopen(argv[5],"wb"); assert(f); double t0=now(); long values=0; Decision d;
  for(int warm=0;warm<Slots*40;warm++) next(&d); // races start from empty boards at random clocks: let them grow first
  t0=now(); for(long i=0;i<n;i++){ next(&d); store(&d,f); values+=d.h.count; }
  printf("%ld decisions, %.1f values each, %.1f s, %.1f bytes each\n",n,(double)values/n,now()-t0,(double)ftell(f)/n); fclose(f);
}
