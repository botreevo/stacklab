/* A player's own chance of a perfect ten. The perfect-ten player with Gumbel noise on the logarithm of the chance (tenluck.c's NOISE)
   picks landing j with chance u_j^(1/noise) / the sum over landings, u being what the unshaken network says. So a board's worth to that
   player can be worked out piece by piece: the mean over the seven pieces of the mean over landings, by how often they're picked, of the
   next board's worth. This learns its logarithm, from the perfect-ten network, so that the chance itself is right on average, on boards from play with luck.
     steady NOISE SEED UPDATES OUT      env: TENNET, TEN_TABLE as in tenluck.c, TRAIN_RATE (.0003), EVERY=n: also saves OUT-update.bin
   Games are dealt in proportion to the learned chance to a power of .1 to 1, half of them from 100 pieces and the rest from an empty
   board with 20 to 90. With three pieces to come or fewer every landing that works is as good as another, so the chance is the exact one. */
#define main goalsMain
#include "goals.c"
#undef main
#define LOWZ -20.f // the chance's logarithm + 10 never goes under this
static float squeeze(float z){return z<LOWZ?LOWZ:z>10?10:z;}
static int cellsOf(const Board*b){int c=0;for(int i=0;i<20;i++)c+=__builtin_popcount(b->rows[i]);return c;}
static double noise;static int plain=1; // MEAN=0: the old way, fitting the mean of the logarithm. It came out up to 25 times too low
static float power[Streams];static long asked;
// u: the unshaken player's chance after a landing with n to come
static float bold(const Board*b,int n,int m){return b->finished||maxHeight(b)>4*m?0:n?tenSays(b,n):!m;}
static float own(const Board*b,int n,float u){ // this player's, given u>0
 if(n<=3)return u;Board x=*b;x.horizon=n;Cache c;asked++;return expf(squeeze(cached(&x,&s.target,&c))-10);}
typedef struct {Board b;float y,v,mean;int next;float w;} Case;
static Case kase[N];
static void start(int j){live[j]=(Board){0};left[j]=uniform(&donors)<.5?CAP:10*(2+(int)(8*uniform(&donors)));power[j]=.1+.9*uniform(&donors);games++;}
static void gather(void){
 for(int i=0;i<N;i++){
  int j=cursor;cursor=(cursor+1)%Streams;Board b=live[j];int n=left[j],need=(cellsOf(&b)+4*n)/40;Case*e=kase+i;b.horizon=n;e->b=b;e->next=0;e->w=0;
  static Board a[7][MAXC];static float p[7][MAXC];int m[7];double worth[7],mean=0;
  for(int q=0;q<7;q++){
   m[q]=choices(&b,q,a[q]);float top=0;double sum=0;for(int c=0;c<m[q];c++){int d=a[q][c].linesCleared-b.linesCleared,t=a[q][c].tetrises>b.tetrises;p[q][c]=d&&!t?0:bold(a[q]+c,n-1,need-t);if(p[q][c]>top)top=p[q][c];}
   worth[q]=0;if(top<=0){m[q]=0;continue;}
   static float u[MAXC];memcpy(u,p[q],sizeof u);for(int c=0;c<m[q];c++)sum+=p[q][c]=p[q][c]>0?pow(p[q][c]/top,1/noise):0;
   for(int c=0;c<m[q];c++){p[q][c]/=sum;if(p[q][c]>1e-4)worth[q]+=p[q][c]*own(a[q]+c,n-1,u[c]);}
   mean+=worth[q]/7;}
  Cache c;e->v=squeeze(cached(&b,&s.target,&c));e->mean=mean;e->y=mean>0?logf(mean)+10:LOWZ;
  if(mean<=0){start(j);continue;}
  double by=power[j],high=0,sum=0,odds[7];for(int q=0;q<7;q++)if(worth[q]>high)high=worth[q];
  for(int q=0;q<7;q++)sum+=odds[q]=m[q]?pow(fmax(worth[q]/high,.001),by):0;
  double r=uniform(stream+j)*sum;int k=-1;for(int q=0;q<7;q++)if(k<0&&m[q]&&(r-=odds[q])<0)k=q;if(k<0){start(j);continue;}
  r=uniform(stream+j);int pick=-1;for(int c=0;c<m[k];c++)if(p[k][c]>0){pick=c;if((r-=p[k][c])<0)break;}
  Board go=a[k][pick];go.score=go.linesCleared=go.tetrises=0;live[j]=go;left[j]--;
  if(left[j]<=3||logf(worth[k])+10<LOWZ+1){wins+=left[j]<=3;start(j);continue;}
  e->next=1;e->w=(1/7.)/(odds[k]/sum); // how much less often luck deals this piece at even odds
 }
 for(int i=N-1;i>=0;i--){Case*e=kase+i,*f=e+Streams;if(e->next&&i+Streams<N){float w=e->w*expf(f->v-10)/e->mean;w=TRACE*(w>1?1:w);if(plain)e->y+=logf(1-w+w*expf(fminf(f->y-f->v,3)));else e->y+=w*(f->y-f->v);}e->y=squeeze(e->y);}
}
static double off,offs;
static void learn(void){
 gather();off=offs=0;for(int i=0;i<N;i++){double d=kase[i].y-kase[i].v;off+=fabs(d)/N;offs+=d/N;}
 for(int epoch=0;epoch<Epochs;epoch++){
  for(int i=0;i<N;i++){int k=i+(int)(uniform(&shuffle)*(N-i));Case t=kase[i];kase[i]=kase[k];kase[k]=t;}
  for(int i=0;i<N;i+=Mini){static Table dt;static Net g;memset(&dt,0,sizeof dt);memset(&g,0,sizeof g);
   for(int j=i;j<i+Mini;j++){Cache c;float d=forward(&kase[j].b,&s.net,&online,&c)-kase[j].y;if(plain)d=1-expf(-d);d=d>3?3:d<-3?-3:d;backBoth(&c,d,0,&g,&dt,&kase[j].b);}
   kernelGradient(&g,&dt);update(&g);}}
 ema();
}
int main(int argc,char**argv){
 assert(argc==5);noise=atof(argv[1]);if(getenv("MEAN"))plain=atoi(getenv("MEAN"));uint32_t seed=strtoul(argv[2],0,10);int end=atoi(argv[3]),every=getenv("EVERY")?atoi(getenv("EVERY")):0;assert(noise>0);
 initTables();initBasis();tableSetup();tenTeacher(getenv("TENNET"));s.net=tenNet;s.target=tenNet;build(&s.net,&online);build(&s.target,&slow);
 shuffle.state=seed^0xd7b82ae1u;donors.state=seed^0xa3cf7125u;for(int j=0;j<Streams;j++){stream[j].state=seed+11111111u*(j+1);start(j);}
 float rate=getenv("TRAIN_RATE")?strtof(getenv("TRAIN_RATE"),0):.0003f;struct timespec a,b;clock_gettime(CLOCK_MONOTONIC,&a);double sum=0,sums=0;games=wins=0;
 for(int t=1;t<=end;t++){
  float done=(t-1)/(float)end;learningRate=rate*(done<.5?1:1-1.9f*(done-.5f)); // level, then down to a twentieth
  adamStep=(t-1)*(long)Epochs*(N/Mini);learn();sum+=off;sums+=offs;
  if(t%50==0){clock_gettime(CLOCK_MONOTONIC,&b);Cache c;Board e={0};e.horizon=CAP;printf("%d,%.0f,%lld,%lld,%.4f,%.4f,%.2f,%ld\n",t,b.tv_sec-a.tv_sec+1e-9*(b.tv_nsec-a.tv_nsec),games,wins,sum/50,sums/50,cached(&e,&s.target,&c)-10,asked/50);fflush(stdout);games=wins=asked=0;sum=sums=0;}
  if(t==end||(every&&t%every==0)){char name[300];if(t==end)snprintf(name,300,"%s",argv[4]);else snprintf(name,300,"%s-%d.bin",argv[4],t);FILE*f=fopen(name,"wb");assert(f&&fwrite(&s.target,sizeof(Net),1,f)==1&&!fclose(f));}
 }
}
