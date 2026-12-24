/* One goals network that plays at many strengths. Its units have a fixed order, and a setting N, 0 to 64, switches on only the first ones:
   N hidden units, and N/64 of the row features, column features and filters, rounded up. The others give 0, always the same ones.
     units START DIR SEED SECONDS     START: a goals network (goals.c) to begin from, its units first put in order of how much weight leaves them, or - for
                                      random weights. Trains for that long, the rate falling from PEAK (.001) to a thirtieth on a cosine, then
                                      writes DIR/N.bin for every setting: a plain goals network with the other units' weights 0, which plays as that setting
   An update is goals.c's: 1,000 decisions, then three passes over them. It belongs to one setting, FULL of the time (1/3) to all units and
   else to any other evenly. A setting has its own games, so it learns on its own boards, and what they're worth if the rest is played as it plays. The weights are
   shared, but for the hidden units' and the outputs' biases: each setting has its own, which is how the network knows which one it is.
   ONLYUNITS=n in the environment: only setting n learns.
   Build as goals.c with KNOWNI=1 and EVENLY=1. */
#define main goalsMain
#include "goals.c"
#undef main
enum {Settings=20,Weights=sizeof(Net)/4,Tops=sizeof(Head)/4,Constant=Spatial+15}; // the 16th input is always 1
static const int on[Settings]={0,1,2,3,4,5,6,8,10,12,14,16,20,24,28,32,40,48,56,64};
typedef struct {float net[Weights],head[Tops],bias[Settings][D],last[Settings][K];} All; // bias and last: each setting's own
static All base,follows,first,second,mean; // the learner, the playing network, Adam's two averages, and the slow average that is written
static struct {Board live[Streams];Pieces stream[Streams];int left[Streams],goal[Streams],cursor;} own[Settings];
static char keep[Settings][Weights],keepHead[Settings][Tops];
static int part(int n,int of){return (n*of+D-1)/D;}
static void masks(void){
 for(int k=0;k<Settings;k++){
  static Net m;static Head h;memset(&m,0,sizeof m);memset(&h,0,sizeof h);int d=on[k],f=part(d,H),r=part(d,R),c=part(d,C);
  for(int i=0;i<=Bits;i++)for(int j=0;j<f;j++)m.kernel[i][j]=1;
  for(int i=0;i<=10*H;i++)for(int j=0;j<r;j++)m.rows[i][j]=i==10*H||i%H<f;
  for(int i=0;i<=18*H;i++)for(int j=0;j<c;j++)m.cols[i][j]=i==18*H||i%H<f;
  for(int i=0;i<F;i++)for(int j=0;j<d;j++)m.dense[i][j]=i<18*R?i%R<r:i<Spatial?(i-18*R)%C<c:1;
  for(int i=0;i<=D;i++)for(int j=0;j<d;j++)m.residual[i][j]=i==D||i<d;
  for(int i=0;i<=D;i++)for(int j=0;j<K;j++)h.w[i][j]=i==D||i<d;
  for(int i=0;i<Weights;i++)keep[k][i]=((float*)&m)[i]!=0;
  for(int i=0;i<Tops;i++)keepHead[k][i]=((float*)&h)[i]!=0;
 }
}
static void get(const All *a,int k,Net *n,Head *h){
 for(int i=0;i<Weights;i++)((float*)n)[i]=keep[k][i]?a->net[i]:0;
 for(int i=0;i<Tops;i++)((float*)h)[i]=keepHead[k][i]?a->head[i]:0;
 for(int j=0;j<on[k];j++)n->dense[Constant][j]=a->bias[k][j];
 memcpy(h->w[D],a->last[k],sizeof h->w[D]);
}
static void put(All *a,int k,const Net *n,const Head *h){
 for(int i=0;i<Weights;i++)if(keep[k][i])a->net[i]=((const float*)n)[i];
 for(int i=0;i<Tops;i++)if(keepHead[k][i])a->head[i]=((const float*)h)[i];
 for(int j=0;j<on[k];j++)a->bias[k][j]=n->dense[Constant][j];
 memcpy(a->last[k],h->w[D],sizeof h->w[D]);
}
static int order[256];static float weightOf[256];
static int heavier(const void *a,const void *b){float x=weightOf[*(const int*)a],y=weightOf[*(const int*)b];return x>y?-1:x<y;}
static void sortBy(int n){for(int i=0;i<n;i++)order[i]=i;qsort(order,n,sizeof *order,heavier);}
static void arrange(Net *n,Head *h){ // the units that matter most first
 static Net o;static Head p;
 memset(weightOf,0,sizeof weightOf);for(int i=0;i<10*H;i++)for(int j=0;j<R;j++)weightOf[i%H]+=n->rows[i][j]*n->rows[i][j];for(int i=0;i<18*H;i++)for(int j=0;j<C;j++)weightOf[i%H]+=n->cols[i][j]*n->cols[i][j];
 sortBy(H);o=*n;for(int j=0;j<H;j++){for(int i=0;i<=Bits;i++)n->kernel[i][j]=o.kernel[i][order[j]];for(int x=0;x<10;x++)memcpy(n->rows[x*H+j],o.rows[x*H+order[j]],sizeof o.rows[0]);for(int y=0;y<18;y++)memcpy(n->cols[y*H+j],o.cols[y*H+order[j]],sizeof o.cols[0]);}
 memset(weightOf,0,sizeof weightOf);for(int i=0;i<18*R;i++)for(int j=0;j<D;j++)weightOf[i%R]+=n->dense[i][j]*n->dense[i][j];
 sortBy(R);o=*n;for(int j=0;j<R;j++){for(int i=0;i<=10*H;i++)n->rows[i][j]=o.rows[i][order[j]];for(int y=0;y<18;y++)memcpy(n->dense[y*R+j],o.dense[y*R+order[j]],sizeof o.dense[0]);}
 memset(weightOf,0,sizeof weightOf);for(int i=18*R;i<Spatial;i++)for(int j=0;j<D;j++)weightOf[(i-18*R)%C]+=n->dense[i][j]*n->dense[i][j];
 sortBy(C);o=*n;for(int j=0;j<C;j++){for(int i=0;i<=18*H;i++)n->cols[i][j]=o.cols[i][order[j]];for(int x=0;x<10;x++)memcpy(n->dense[18*R+x*C+j],o.dense[18*R+x*C+order[j]],sizeof o.dense[0]);}
 memset(weightOf,0,sizeof weightOf);for(int i=0;i<D;i++)for(int j=0;j<K;j++)weightOf[i]+=h->w[i][j]*h->w[i][j];
 sortBy(D);o=*n;p=*h;for(int j=0;j<D;j++){for(int i=0;i<F;i++)n->dense[i][j]=o.dense[i][order[j]];for(int i=0;i<=D;i++)n->residual[i][j]=o.residual[i==D?D:order[i]][order[j]];memcpy(h->w[j],p.w[order[j]],sizeof p.w[0]);n->out[j]=o.out[order[j]];n->win[j]=o.win[order[j]];}
}
int main(int argc,char **argv){
 assert(argc==5);uint32_t seed=strtoul(argv[3],0,10);double limit=atof(argv[4]);initTables();initBasis();tableSetup();masks();
 float peak=getenv("PEAK")?atof(getenv("PEAK")):.001f,whole=getenv("FULL")?atof(getenv("FULL")):1/3.f;
 int only=-1;if(getenv("ONLYUNITS"))for(int k=0;k<Settings;k++)if(on[k]==atoi(getenv("ONLYUNITS")))only=k;
 static Net n;static Head h;Pieces r={seed*7919u+5};
 if(!strcmp(argv[1],"-")){initNet(&n,&r);for(int i=0;i<D;i++)for(int k=0;k<K;k++)h.w[i][k]=.05f*(uniform(&r)-.5f);for(int k=0;k<K;k++)h.w[D][k]=-.8f*(k+.5f);}
 else{FILE *f=fopen(argv[1],"rb");assert(f&&fread(&n,sizeof n,1,f)==1&&fread(&h,sizeof h,1,f)==1&&fgetc(f)==EOF);fclose(f);arrange(&n,&h);}
 memcpy(base.net,&n,sizeof n);memcpy(base.head,&h,sizeof h);for(int k=0;k<Settings;k++){memcpy(base.bias[k],n.dense[Constant],sizeof base.bias[k]);memcpy(base.last[k],h.w[D],sizeof base.last[k]);}
 follows=mean=base;shuffle.state=seed^0xd7b82ae1u;donors.state=seed^0xa3cf7125u;
 for(int k=0;k<Settings;k++){for(int j=0;j<Streams;j++){stream[j].state=seed+11111111u*(k*Streams+j+1);begin(j);}memcpy(own[k].live,live,sizeof live);memcpy(own[k].stream,stream,sizeof stream);memcpy(own[k].left,left,sizeof left);memcpy(own[k].goal,goal,sizeof goal);}
 char name[600];snprintf(name,sizeof name,"%s/log.csv",argv[2]);FILE *log=fopen(name,"w");assert(log);fputs("update,seconds,units,games,wins,loss\n",log);
 struct timespec a,b;clock_gettime(CLOCK_MONOTONIC,&a);
 for(long u=1;;u++){
  clock_gettime(CLOCK_MONOTONIC,&b);double t=(b.tv_sec-a.tv_sec)+1e-9*(b.tv_nsec-a.tv_nsec);if(t>=limit)break;
  int k=uniform(&r)<whole?Settings-1:1+(int)(uniform(&r)*(Settings-2));if(only>=0)k=only;learningRate=peak*(.033f+.967f*.5f*(1+cosf((float)M_PI*t/limit)));
  get(&base,k,&s.net,&head.net);get(&follows,k,&s.target,&head.target);get(&first,k,&s.m,&head.m);get(&second,k,&s.v,&head.v);build(&s.net,&online);build(&s.target,&slow);
  memcpy(live,own[k].live,sizeof live);memcpy(stream,own[k].stream,sizeof stream);memcpy(left,own[k].left,sizeof left);memcpy(goal,own[k].goal,sizeof goal);cursor=own[k].cursor;
  games=wins=0;train();
  memcpy(own[k].live,live,sizeof live);memcpy(own[k].stream,stream,sizeof stream);memcpy(own[k].left,left,sizeof left);memcpy(own[k].goal,goal,sizeof goal);own[k].cursor=cursor;
  put(&base,k,&s.net,&head.net);put(&follows,k,&s.target,&head.target);put(&first,k,&s.m,&head.m);put(&second,k,&s.v,&head.v);
  float w=1.f/(u<300?u:300);for(long i=0;i<(long)(sizeof mean/4);i++)((float*)&mean)[i]+=w*(((float*)&follows)[i]-((float*)&mean)[i]);
  fprintf(log,"%ld,%.0f,%d,%lld,%lld,%.4f\n",u,t,on[k],games,wins,loss);fflush(log);
 }
 for(int k=0;k<Settings;k++){get(&mean,k,&n,&h);snprintf(name,sizeof name,"%s/%d.bin",argv[2],on[k]);FILE *f=fopen(name,"wb");assert(f&&fwrite(&n,sizeof n,1,f)==1&&fwrite(&h,sizeof h,1,f)==1);assert(!fclose(f));}
}
