// Teach a finished network the differences between rival landings that playouts found (src/headroom.c), holding its other values still.
// usage: playfit SEED STEPS IN.bin OUT.bin TRAIN.csv VALID.csv     build with the network's own flags
// A line is a landing: seed,race,position,left,candidate,points,search,before,after,then the mean playout of each half after 3 pieces and of each
// half after 10 (points from before the move). Landings of a position are together, the player's choice first.
// MARK=10 or 3 picks the label. RATE is the highest learning rate, HOLD the weight that holds other landings,
// LEVEL the weight that holds the mean of a position's labelled landings (their differences come from the labels),
// FREE=1 takes that mean from the labels too, and the other landings are held to move with it, PER positions a step, EVERY writes OUT.bin.STEP.
// EVERY steps it prints, on VALID, the variance of what the network's plain gaps miss of the 10-piece playouts' gaps, without the playouts' noise:
// halves are multiplied, after the best line through the network's gap. Points squared.
#include "../src/zen.c"
enum {Most=4,Held=8};
typedef struct {uint16_t before[20],after[Most][20];short left,k;int race;float y[Most],a[Most],b[Most];} Position;
static Board board(const uint16_t *r,int left){Board b={0};for(int i=0;i<20;i++)for(int j=0;j<10;j++)if(r[i]>>(9-j)&1)flip(&b,i,j);b.horizon=left;return b;}
static void rows(const char *s,uint16_t *r){for(int i=0;i<20;i++){char h[4]={s[3*i],s[3*i+1],s[3*i+2]};r[i]=strtoul(h,0,16);}}
static Position *load(const char *name,int mark,long *n){
 FILE *f=fopen(name,"r");assert(f);static char line[600];long room=0;Position *p=0;*n=0;
 while(fgets(line,sizeof line,f)){
  int seed,race,at,left,c,points;float own,m[4];char b[64],a[64];
  assert(sscanf(line,"%d,%d,%d,%d,%d,%d,%f,%60[0-9a-f],%60[0-9a-f],%f,%f,%f,%f",&seed,&race,&at,&left,&c,&points,&own,b,a,m,m+1,m+2,m+3)==13);
  if(!c){if(*n==room)p=realloc(p,(room=room*2+1024)*sizeof*p);p[*n]=(Position){.left=left-1,.race=seed*1000+race};rows(b,p[*n].before);++*n;}
  Position *q=p+*n-1;assert(c==q->k&&c<Most);rows(a,q->after[c]);q->k++;
  q->y[c]=.001f*((mark==3?m[0]+m[1]:m[2]+m[3])/2-points);q->a[c]=m[2]-points;q->b[c]=m[3]-points;
 }
 fclose(f);return p;
}
static double missed(const Position *p,long n,const Net *net,const Table *t,double *slope){
 double g=0,y=0,gg=0,gy=0,N=0;static float *G,*A,*B;G=realloc(G,n*3*sizeof*G);A=realloc(A,n*3*sizeof*A);B=realloc(B,n*3*sizeof*B);long m=0;
 for(long i=0;i<n;i++){float v[Most];Cache c;for(int j=0;j<p[i].k;j++){Board b=board(p[i].after[j],p[i].left);v[j]=1000*forward(&b,net,t,&c);
   if(j){G[m]=v[j]-v[0];A[m]=p[i].a[j]-p[i].a[0];B[m]=p[i].b[j]-p[i].b[0];double z=(A[m]+B[m])/2;g+=G[m];y+=z;gg+=G[m]*G[m];gy+=G[m]*z;m++;}}}
 N=m;double s=(gy-g*y/N)/(gg-g*g/N),c=(y-s*g)/N,e=0;for(long i=0;i<m;i++)e+=(A[i]-s*G[i]-c)*(B[i]-s*G[i]-c);*slope=s;return e/N;
}
int main(int argc,char **argv){
 assert(argc==7);unsigned seed=atoi(argv[1]);long steps=atol(argv[2]);initTables();initBasis();init(seed);
 float peak=getenv("RATE")?atof(getenv("RATE")):1e-4f,hold=getenv("HOLD")?atof(getenv("HOLD")):1,level=getenv("LEVEL")?atof(getenv("LEVEL")):0;int loose=getenv("FREE")&&atoi(getenv("FREE"));int per=getenv("PER")?atoi(getenv("PER")):64,mark=getenv("MARK")?atoi(getenv("MARK")):10;long every=getenv("EVERY")?atol(getenv("EVERY")):500;
 FILE *f=fopen(argv[3],"rb");assert(f&&fread(&s.net,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);memset(&s.m,0,sizeof s.m);memset(&s.v,0,sizeof s.v);build(&s.net,&online);
 static Net old;static Table before;old=s.net;before=online;
 long n,nv;Position *p=load(argv[5],mark,&n),*v=load(argv[6],10,&nv);double line,e=missed(v,nv,&s.net,&online,&line);
 printf("%ld positions, %ld to check\nstep 0 missed %.0f slope %.3f\n",n,nv,e,line);fflush(stdout);
 Pieces g={seed*7919u+18};long k=0;double fitted=0,held=0;long shown=0;
 for(long step=1;step<=steps;step++){
  static Net grad;static Table dt;memset(&grad,0,sizeof grad);memset(&dt,0,sizeof dt);
  for(int i=0;i<per;i++){
   if(k==n)k=0;long m=k+(long)(uniform(&g)*(n-k));Position q=p[m];float shift=0;p[m]=p[k];p[k++]=q;
   Board b[Most];static Cache c[Most],w;float e[Most],mean=0,rise=0;
   for(int j=0;j<q.k;j++){b[j]=board(q.after[j],q.left);e[j]=forward(b+j,&s.net,&online,c+j)-q.y[j];mean+=e[j]/q.k;if(level>0)rise+=(e[j]+q.y[j]-forward(b+j,&old,&before,&w))/q.k;}
   if(loose){Cache w;for(int j=0;j<q.k;j++)shift+=(e[j]+q.y[j]-forward(b+j,&old,&before,&w))/q.k;rise=mean;}
   for(int j=0;j<q.k;j++){float d=e[j]-mean;fitted+=d*d/q.k;back(c+j,(d+level*rise)/per,probability(&s.net,c+j),&grad,&dt,b+j);}
   if(hold>0){ // other landings, of a random piece on the board before: keep what the network said
    Board z=board(q.before,q.left+1),a[MAXC];int count=choices(&z,(int)(uniform(&g)*7),a);
    for(int j=0;j<Held&&count;j++){Board *x=a+(int)(uniform(&g)*count);if(x->finished)continue;x->horizon=q.left;Cache o,w;float d=forward(x,&s.net,&online,&w)-forward(x,&old,&before,&o)-shift;held+=d*d/Held;back(&w,hold*d/per/Held,probability(&s.net,&w),&grad,&dt,x);}
   }
  }
  kernelGradient(&grad,&dt);learningRate=peak*(step<200?step/200.f:1)*(.05f+.95f*.5f*(1+cosf((float)M_PI*step/steps)));update(&grad);shown+=per;
  if(step%every==0||step==steps){
   e=missed(v,nv,&s.net,&online,&line);printf("step %ld missed %.0f slope %.3f fit %.1f moved %.1f %.0fs\n",step,e,line,1000*sqrt(fitted/shown),1000*sqrt(held/shown),now());fflush(stdout);fitted=held=shown=0;
   char name[600];if(step<steps)snprintf(name,sizeof name,"%s.%ld",argv[4],step);else snprintf(name,sizeof name,"%s",argv[4]);f=fopen(name,"wb");assert(f&&fwrite(&s.net,sizeof(Net),1,f)==1);fclose(f);
  }
 }
}
