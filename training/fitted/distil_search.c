// Distil the generator network, or a search on top of it, into a network of the generator's own shape.
// usage: distil_search ARM SEED SECONDS TEACHER.weights OUT.weights [LEARNING_RATE]
//   ARM greedy: labels are the teacher's values, random start
//       search: labels are a one-piece search on every landing, random start
//       tune:   the search labels, starting from the teacher's own weights
//       check:  test the conversion both ways and exit
// With STUDENT=1 the teacher and the result are both Zen row-and-column networks, as in src/student.h.
// SECONDS is CPU time for labels and training together. The search uses the pruner: set PRUNER_NET and
// PRUNE as for race. OUT is a generator weights file, so race.c plays it as it does the teacher.
// race.c would otherwise plan at most CAP (100) pieces ahead inside a search, which is wrong for labels.
#define PLAY_H 340
#ifndef STUDENT
#define STUDENT 0
#endif
#define main race_main
#include "../src/race.c"
#undef main
#undef CAP
#if STUDENT
#define CAP 340 // our network reads pieces left, not lines left
#else
#define CAP 130
#endif
#undef WIDTH
#ifndef WIDE_H
#define WIDE_H 16
#endif
#define WIDTH WIDE_H
#if !STUDENT
#define LEAK .01f
#endif
#define DEEP 0
#include "../src/spatial.h"
enum { Decisions=64, Slots=4096, Params=sizeof(Net)/sizeof(float) };
static int ourTime(const Board *b,int left){ return STUDENT?left:linesFor(b,left); }
static double cpu(void){ struct timespec t; clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t); return t.tv_sec+1e-9*t.tv_nsec; }

// Copy weights between the generator's arrays and Zen's struct, which counts columns from the right.
// Ours may be wider (WIDE_H, ROWF, COLF, HID): these are the generator's sizes, and its weights fill the first units of each layer.
enum { h=16,r=24,c=16,d=64,WIDE=H!=h||R!=r||C!=c||D!=d };
static void convert(Net *n,float *w[12],int out){
#define SWAP(a,b) do{ if(out) (b)=(a); else (a)=(b); }while(0)
  for(int j=0;j<h;j++){ SWAP(n->kernel[12][j],w[1][j]); for(int i=0;i<12;i++) SWAP(n->kernel[i][j],w[0][(i/3*3+2-i%3)*h+j]); }
  for(int j=0;j<r;j++){ SWAP(n->rows[10*H][j],w[3][j]); for(int x=0;x<10;x++) for(int k=0;k<h;k++) SWAP(n->rows[x*H+k][j],w[2][((9-x)*h+k)*r+j]); }
  for(int j=0;j<c;j++){ SWAP(n->cols[18*H][j],w[5][j]); for(int y=0;y<18;y++) for(int k=0;k<h;k++) SWAP(n->cols[y*H+k][j],w[4][(y*h+k)*c+j]); }
  for(int j=0;j<d;j++){
    for(int y=0;y<18;y++) for(int k=0;k<r;k++) SWAP(n->dense[y*R+k][j],w[6][(y*r+k)*d+j]);
    for(int x=0;x<10;x++) for(int k=0;k<c;k++) SWAP(n->dense[18*R+x*C+k][j],w[6][(18*r+(9-x)*c+k)*d+j]);
    for(int i=0;i<3;i++) SWAP(n->dense[Spatial+i][j],w[6][(18*r+10*c+i)*d+j]);
    SWAP(n->dense[Spatial+15][j],w[7][j]); // the constant input stands in for the biases
    for(int i=0;i<d;i++) SWAP(n->residual[i][j],w[8][i*d+j]);
    SWAP(n->residual[D][j],w[9][j]); SWAP(n->out[j],w[10][2*j]);
  }
  SWAP(n->out[D],w[11][0]);
}
// Random weights into the extra units and none out of them, so that the wider network starts out equal to the teacher.
static void widen(Net *n){
  Pieces p={12345}; initNet(n,&p);
  for(int i=0;i<=10*H;i++) for(int j=0;j<r;j++) n->rows[i][j]=0;
  for(int i=0;i<=18*H;i++) for(int j=0;j<c;j++) n->cols[i][j]=0;
  for(int i=0;i<F;i++) for(int j=0;j<d;j++) n->dense[i][j]=0;
  for(int i=0;i<=D;i++) for(int j=0;j<d;j++) n->residual[i][j]=0;
  for(int j=0;j<=D;j++) n->out[j]=0;
}
static const int sizes[12]={12*h,h,10*h*r,r,18*h*c,c,(18*r+10*c+3)*d,d,d*d,d,2*d,2};
// The teacher's file with our weights in place of its own. The second head, unused here, stays the teacher's.
static void save(const Net *n,const char *teacher,const char *path){
  if(STUDENT||WIDE){ FILE *z=fopen(path,"wb"); assert(z&&fwrite(n,sizeof*n,1,z)==1&&!fclose(z)); return; } // as Zen's own files
  FILE *f=fopen(teacher,"rb"); assert(f); static char raw[1<<20]; long size=fread(raw,1,sizeof raw,f); fclose(f);
  float *w[12]; char *at=raw;
  for(int i=0;i<12;i++){
    at=memmem(at,raw+size-at,gen_weights(i),sizes[i]*sizeof(float)); assert(at);
    w[i]=malloc(sizes[i]*sizeof(float)); memcpy(w[i],at,sizes[i]*sizeof(float)); at+=sizes[i]*sizeof(float);
  }
  convert((Net*)n,w,1); at=raw;
  for(int i=0;i<12;i++){ at=memmem(at,raw+size-at,gen_weights(i),sizes[i]*sizeof(float)); memcpy(at,w[i],sizes[i]*sizeof(float)); at+=sizes[i]*sizeof(float); free(w[i]); }
  f=fopen(path,"wb"); assert(f&&fwrite(raw,1,size,f)==(size_t)size&&!fclose(f));
}
// Labels, in thousands: what each landing is worth with left pieces to place afterwards.
static void label(const Board *a,int n,int left,int greedy,float *y){
  for(int i=0;i<n;i++) y[i]=a[i].finished||!left?0:.001f*(greedy?value(a[i],left):ahead(a[i],left,0));
}
static float levelWeight=.1f; // against 1 for differences between the landings of one decision
static int shortlist=0; // if set, learn only from this many of the best landings, equally weighted
static float falloff=.3f,floorWeight=.05f; // weight of a landing by how far it is below the best, in thousands of points
// Optional: also minimise the expected loss from playing the network's softmax at this temperature. The
// squared error spends itself on landings nobody would play; this looks only at the choice.
static float regretWeight=0,softness=.05f;
static double centred,level,regret; static long count; // totals since the last report
// Value every landing with the network, compare with the labels y, and add to the gradient if there is one.
// bt and bs are the landings the labels and the network prefer. Random numbers come from p.
static void decision(const Board *from,Board *a,int n,int left,const float *y,Net *grad,Table *dt,Pieces *p,int *bt,int *bs){
  static Cache c[200]; float e[200],w[200],ut=-INFINITY,us=-INFINITY,ub=0; double W=0,mean=0; *bt=*bs=0; assert(n<=200);
  for(int i=0;i<n;i++){
    float r=.001f*(a[i].score-from->score); e[i]=w[i]=0;
    if(!a[i].finished&&left){ a[i].horizon=ourTime(a+i,left); e[i]=forward(a+i,&s.net,&online,c+i)-y[i]; w[i]=1; }
    float u=r+y[i]; if(u>ut){ ut=u; *bt=i; } if(u+e[i]>us){ us=u+e[i]; *bs=i; ub=u; }
  }
  for(int i=0;i<n;i++) if(w[i]>0){ w[i]=floorWeight+expf((.001f*(a[i].score-from->score)+y[i]-ut)/falloff);
    if(shortlist){ int above=0; for(int j=0;j<n;j++) above+=.001f*(a[j].score-a[i].score)+y[j]-y[i]>0; w[i]=above<shortlist; }
    W+=w[i]; mean+=w[i]*e[i]; }
  float pull[200]={0};
  if(W>0&&regretWeight>0&&grad){
    float q[200],Q=0,cost=0;
    for(int i=0;i<n;i++) Q+=q[i]=expf((.001f*(a[i].score-from->score)+y[i]+e[i]-us)/softness);
    for(int i=0;i<n;i++) cost+=(q[i]/=Q)*(ut-(.001f*(a[i].score-from->score)+y[i]));
    for(int i=0;i<n;i++) pull[i]=regretWeight*q[i]*(ut-(.001f*(a[i].score-from->score)+y[i])-cost)/softness;
  }
  if(W>0){ mean/=W; level+=mean*mean; for(int i=0;i<n;i++) if(w[i]>0){
    float d=e[i]-mean,keep=w[i]>.25f?1:w[i]/.25f; centred+=w[i]/W*d*d;
    if(grad&&uniform(p)<keep) back(c+i,(float)((w[i]/W*(d+levelWeight*mean)+pull[i])/Decisions/keep),1/(1+expf(-logit(&s.net,c+i))),grad,dt,a+i); } } // the survival head is left alone
  if(n){ regret+=ut-ub; count++; }
}
static void report(void){ printf("centred %.1f level %.1f regret %.2f",1000*sqrt(centred/count),1000*sqrt(level/count),1000*regret/count); centred=level=regret=count=0; }
// One step of Adam. The rate warms up for 500 steps and falls to 2% along a half cosine as done goes to 1.
static void update(Net *grad,Table *dt,int step,float rate,float done){
  kernelGradient(grad,dt);
  float *P=(float*)&s.net,*G=(float*)grad,*M=(float*)&s.m,*V=(float*)&s.v,l=rate*(step<500?step/500.f:1)*(.02f+.98f*.5f*(1+cosf((float)M_PI*done))),
    m1=1/(1-powf(.9f,step)),v1=1/(1-powf(.999f,step));
#pragma omp simd
  for(int i=0;i<Params;i++){ M[i]=.9f*M[i]+.1f*G[i]; V[i]=.999f*V[i]+.001f*G[i]*G[i]; P[i]-=l*M[i]*m1/(sqrtf(V[i]*v1)+1e-8f); }
  build(&s.net,&online);
}
static void setup(const char *teacher){
  initTables(); assert(gen_load(teacher)); fastSetup(); pruneSetup();
#if STUDENT
  for(int n=0;n<=CAP;n++){ for(int j=0;j<14;j++){ double d=j-13*log1p(n)/log1p(CAP); basis[n][j]=exp(-.5*d*d); } basis[n][14]=n/(float)CAP; basis[n][15]=1; } // as initBasis in net.h
#else
  for(int l=0;l<=130;l++){ basis[l][0]=l/130.f; basis[l][1]=(l<10?l:10)/10.f; basis[l][2]=l<=4; basis[l][15]=1; }
#endif
}
static void load(void){
#if STUDENT
  _Static_assert(sizeof(Net)==sizeof student,"same network"); memcpy(&s.net,&student,sizeof student); build(&s.net,&online); return;
#endif
  if(WIDE) widen(&s.net); float *w[12]; for(int i=0;i<12;i++) w[i]=(float*)gen_weights(i); convert(&s.net,w,0); build(&s.net,&online); }
typedef struct { Board b; int n; Pieces p; int by; } Slot; // by: 0 teacher, 1 teacher with random moves, 2 and 3 student
#ifndef DISTIL_MAIN
#define DISTIL_MAIN main
#endif
int DISTIL_MAIN(int argc,char **argv){
  assert(argc>=6); int check=!strcmp(argv[1],"check"),greedy=!strcmp(argv[1],"greedy"),tune=!strcmp(argv[1],"tune");
  assert(check||greedy||tune||!strcmp(argv[1],"search")); unsigned seed=atoi(argv[2]); double budget=atof(argv[3]); float rate=argc>6?atof(argv[6]):.002f;
  setup(argv[4]); assert(greedy||check||pruneReplies);
  Pieces g={seed*7919u+17};
  if(tune||check) load();
  else{ initNet(&s.net,&g); // hidden unit 0 starts as lines left, worth about 205 points each
    for(int i=0;i<F;i++) s.net.dense[i][0]=0;
    for(int i=0;i<=D;i++) s.net.residual[i][0]=0;
    for(int j=0;j<D;j++) s.net.residual[0][j]=0;
    s.net.dense[Spatial][0]=5; s.net.out[0]=.205f*130/5; }
  build(&s.net,&online); static Cache c[200];
  if(check){
    double worst=0; Board b={0}; int seen=0;
    for(int t=0;t<20000;t++){ Board a[MAXC]; int n=choices(&b,nextPiece(&g),a); b=n?a[(int)(uniform(&g)*n)]:(Board){0}; if(b.finished||!n){ b=(Board){0}; continue; }
      int left=1+(int)(uniform(&g)*RACE_H); b.horizon=ourTime(&b,left); double d=fabs(1000*forward(&b,&s.net,&online,c)-value(b,left)); if(d>worst) worst=d; seen++; }
    save(&s.net,argv[4],argv[5]); printf("%d boards, largest difference %.3f points\n",seen,worst); return worst>1;
  }
  static Slot slot[Slots]; for(int i=0;i<Slots;i++) slot[i]=(Slot){.n=1+(int)(uniform(&g)*RACE_H),.p={seed*100003u+7*i+1},.by=i%4};
  static Net grad; static Table dt; double start=cpu(),labels=0; int mark=0; float done=0;
  for(int step=1;done<1;step++){
    memset(&grad,0,sizeof grad); memset(&dt,0,sizeof dt);
    for(int j=0;j<Decisions;j++){
      Slot *z=slot+((long)step*Decisions+j*61)%Slots; Pieces *p=&z->p; Board a[MAXC]; float y[MAXC];
      int n=choices(&z->b,nextPiece(p),a),bt,bs; double t0=cpu();
      label(a,n,z->n-1,greedy,y); labels+=cpu()-t0;
      decision(&z->b,a,n,z->n-1,y,&grad,&dt,p,&bt,&bs);
      int k=z->by>=2?bs:bt; if(z->by==1&&uniform(p)<.05) k=(int)(uniform(p)*n);
      if(!n||a[k].finished||--z->n==0){ z->b=(Board){0}; z->n=RACE_H; } else z->b=a[k];
    }
    update(&grad,&dt,step,rate,done);
    double spent=cpu()-start; done=fmin(1,spent/budget);
    if((int)(done*10)>mark){ mark=done*10; printf("step %d %.0fs, labels %.0fs, ",step,spent,labels); report(); puts(""); fflush(stdout); }
  }
  save(&s.net,argv[4],argv[5]);
}
