/* Teach the ten player's network (TEN=1, src/ten.h) what playouts of rival landings found, through its search. PLAN.md, "Perfect tens".
   usage: tenfit SEED TIMES IN.bin OUT.bin TRAIN.csv CHECK.csv     TEN_TABLE as for play. Build with the network's own flags.
   Lines are src/tenheadroom.c's with ROWS=1, a board's landings together. Everything is a share of the chance the player saw (`seen` of the one
   it chose). A landing's label: the mean of both halves less BETA times the luck. Its value by search: the mean over the next piece of
   the best reply's chance, the replies picked by the network as it is now.
   Loss: over a board's landings, the mean square of the errors less their mean, plus LEVEL x the square of their mean, for the values by search,
   and DIRECT x the same for the network's own values of the landings. RATE is the highest learning rate, PER boards a step.
   After each time through TRAIN it writes OUT.bin.N and prints, on CHECK, what the gaps to the chosen landing miss of the playouts', squared and
   without the playouts' noise (the halves multiplied), by search and by the network alone, and how far the level is out. */
#include "../src/zen.c"
enum {Most=4};
typedef struct {uint16_t rows[Most][20];short left,k,chosen;float s,a[Most],b[Most],claim[Most];} Spot;
static float setting(const char *name,float other){char *v=getenv(name);return v?atof(v):other;}
static float beta;
static Board board(const uint16_t *r,int left){Board b={0};for(int i=0;i<20;i++)for(int j=0;j<10;j++)if(r[i]>>(9-j)&1)flip(&b,i,j);b.horizon=left;return b;}
static Spot *load(const char *name,long *n){
 FILE *f=fopen(name,"r");assert(f);static char line[600];long room=0;Spot *p=0;*n=0;int last=-1;
 while(fgets(line,sizeof line,f)){
  int i,left,c;float seen,claim,a,b,la,lb;char r[64];
  assert(sscanf(line,"%d,%*u,%d,%*d,%*d,%d,%f,%f,%*d,%f,%f,%f,%f,%*f,%*f,%*f,%60[0-9a-f]",&i,&left,&c,&seen,&claim,&a,&b,&la,&lb,r)==10&&strlen(r)==60);
  if(i!=last){if(*n==room)p=realloc(p,(room=room*2+1024)*sizeof*p);p[(*n)++]=(Spot){.left=left,.chosen=-1};last=i;}
  Spot *q=p+*n-1;assert(q->k<Most&&left==q->left);
  for(int y=0;y<20;y++){char h[4]={r[3*y],r[3*y+1],r[3*y+2]};q->rows[q->k][y]=strtoul(h,0,16);}
  q->claim[q->k]=claim;q->a[q->k]=a-beta*la;q->b[q->k]=b-beta*lb;if(c){q->chosen=q->k;q->s=seen;}q->k++;
 }
 fclose(f);long kept=0;for(long i=0;i<*n;i++)if(p[i].s>=1e-5f)p[kept++]=p[i]; // the search sees that ten is lost: a share of nothing
 if(kept<*n)printf("%s: %ld boards left out, chance seen under 1e-5\n",name,*n-kept);*n=kept;
 for(long i=0;i<*n;i++){assert(p[i].chosen>=0&&p[i].s>0&&p[i].k>1);for(int j=0;j<p[i].k;j++){p[i].a[j]/=p[i].s;p[i].b[j]/=p[i].s;}}
 return p;
}
// A board's chance. known: it came from the table or the rules, so there's nothing to teach
static float chance(Board *b,int n,Cache *c,int *known){float v;b->horizon=n;*known=1;if(tenKnown(b,n,&v))return v;*known=0;return tenChance(forward(b,&s.net,&online,c));}
typedef struct {Board b[7];Cache c[7];float v[7];int known[7];} Look;
static float search(const Board *b,int n,Look *l){ // n pieces to come after the landing. l: the best replies, or 0
 float v,sum=0;if(tenKnown(b,n,&v)){if(l)for(int q=0;q<7;q++)l->known[q]=1;return v;}
 static Cache c;
 for(int q=0;q<7;q++){
  Board a[MAXC];int m=choices(b,q,a),best=-1,known;float top=0;for(int j=0;j<m;j++){float w=chance(a+j,n-1,&c,&known);if(w>top){top=w;best=j;}}
  if(l){l->known[q]=1;if(best>=0){l->b[q]=a[best];l->v[q]=chance(l->b+q,n-1,l->c+q,l->known+q);}}
  sum+=top;
 }
 return sum/7;
}
static void check(const Spot *p,long n,double *out){
 double e[2]={0},level[2]={0};Cache c;int known;long live=0;
 for(long i=0;i<n;i++){
  const Spot *q=p+i;float v[2][Most];double lab=0;
  for(int j=0;j<q->k;j++){Board b=board(q->rows[j],q->left);v[0][j]=search(&b,q->left,0)/q->s;v[1][j]=chance(&b,q->left,&c,&known)/q->s;}
  int o=q->chosen;lab=(q->a[o]+q->b[o])/2;live++;
  for(int w=0;w<2;w++){double t=0;for(int j=0;j<q->k;j++)if(j!=o){double g=v[w][j]-v[w][o];t+=(q->a[j]-q->a[o]-g)*(q->b[j]-q->b[o]-g);}e[w]+=t/(q->k-1);level[w]+=v[w][o]-lab;}
 }
 for(int w=0;w<2;w++){out[w]=e[w]/live;out[2+w]=level[w]/live;}
}
int main(int argc,char **argv){
 assert(argc==7);unsigned seed=atoi(argv[1]);int times=atoi(argv[2]);initTables();initBasis();init(seed);tenSetup();
 float peak=setting("RATE",1e-4f),levels=setting("LEVEL",1),direct=setting("DIRECT",.3f);int per=setting("PER",64);beta=setting("BETA",.96f);
 FILE *f=fopen(argv[3],"rb");assert(f&&fread(&s.net,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);memset(&s.m,0,sizeof s.m);memset(&s.v,0,sizeof s.v);build(&s.net,&online);
 long n,nv;Spot *p=load(argv[5],&n),*v=load(argv[6],&nv);double z[4],off=0;
 for(long i=0;i<nv&&i<500;i++)for(int j=0;j<v[i].k;j++){Cache c;int known;Board b=board(v[i].rows[j],v[i].left);off=fmax(off,fabs(chance(&b,v[i].left,&c,&known)/v[i].claim[j]-1));}
 printf("own values agree with the labels' to %.1e\n",off); // only for the network that made them
check(v,nv,z);
 printf("%ld boards, %ld to check\ntime 0 misses %.5f by search, %.5f alone, level %+.3f %+.3f\n",n,nv,z[0],z[1],z[2],z[3]);fflush(stdout);
 Pieces g={seed*7919u+18};long steps=times*(n/per),at=n;double fitted=0;long shown=0;
 for(long step=1;step<=steps;step++){
  static Net grad;static Table dt;memset(&grad,0,sizeof grad);memset(&dt,0,sizeof dt);
  for(int i=0;i<per;i++){
   if(at==n)at=0;long m=at+(long)(uniform(&g)*(n-at));Spot q=p[m];p[m]=p[at];p[at++]=q;
   static Look l[Most];static Cache c[Most];Board b[Most];float e[2][Most],mean[2]={0};int known[Most];
   for(int j=0;j<q.k;j++){
    b[j]=board(q.rows[j],q.left);float y=(q.a[j]+q.b[j])/2;
    e[0][j]=search(b+j,q.left,l+j)/q.s-y;e[1][j]=chance(b+j,q.left,c+j,known+j)/q.s-y;for(int w=0;w<2;w++)mean[w]+=e[w][j]/q.k;
   }
   for(int j=0;j<q.k;j++){
    float d[2];for(int w=0;w<2;w++)d[w]=(e[w][j]-mean[w]+levels*mean[w])/q.k/q.s/per;
    fitted+=(e[0][j]-mean[0])*(e[0][j]-mean[0])/q.k;
    for(int t=0;t<7;t++)if(!l[j].known[t])back(l[j].c+t,d[0]*l[j].v[t]/7,probability(&s.net,l[j].c+t),&grad,&dt,l[j].b+t);
    if(!known[j]&&direct>0)back(c+j,direct*d[1]*(e[1][j]+(q.a[j]+q.b[j])/2)*q.s,probability(&s.net,c+j),&grad,&dt,b+j);
   }
   shown++;
  }
  kernelGradient(&grad,&dt);learningRate=peak*(step<100?step/100.f:1)*(.05f+.95f*.5f*(1+cosf((float)M_PI*step/steps)));update(&grad);
  if(step%(n/per)==0){
   check(v,nv,z);printf("time %ld misses %.5f by search, %.5f alone, level %+.3f %+.3f fit %.4f %.0fs\n",step/(n/per),z[0],z[1],z[2],z[3],fitted/shown,now());fflush(stdout);fitted=shown=0;
   char name[600];snprintf(name,sizeof name,"%s.%ld",argv[4],step/(n/per));f=fopen(name,"wb");assert(f&&fwrite(&s.net,sizeof(Net),1,f)==1);fclose(f);
  }
 }
}
