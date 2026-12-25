/* The perfect-ten network taught its own blind spot. In training it never saw a board whose chance the table knows: one Tetris to make, at
   most ten pieces to come. This trains it on with the table's exact chances for those boards, and with its own old answers for all others, so
   that nothing else moves.
     endfit SEED UPDATES OUT LATE...     LATE: files from src/tenplay.c, the last held out. env: TENNET, TEN_TABLE, TRAIN_RATE (.0003), SHARE (.5) of
     late boards, WEIGHT (3) of their loss, EVERY=n saves OUT-n.bin
   LESSONS=file or pipe: only writes the boards and answers of UPDATES updates there. PUPIL=file or pipe: a network of any shape, built with it, learns from those from random
     weights, or FROM=file, and needs no TENNET. Same SHARE for both.
   Late boards: every landing of a piece on a live board, from games or anywhere in the table, all that keep ten alive and as many that don't.
   Their loss is (chance - exact) on the scale of the best chance with as many to come, so what matters most is boards worth having.
   Others: landings in games by the old network, with luck to a power of 0 to 1, half of them from 100 pieces and the rest from an empty board. */
#define main goalsMain
#include "goals.c"
#undef main
static float low(float z){return z<-8?-8:z>10?10:z;}
static const float SCALE[11]={1,1,.143f,.082f,.061f,.045f,.037f,.031f,.027f,.024f,.021f};
static int cellsOf(const Board*b){int c=0;for(int i=0;i<20;i++)c+=__builtin_popcount(b->rows[i]);return c;}
static float bold(const Board*b,int n,int m){return b->finished||maxHeight(b)>4*m?0:n?tenSays(b,n):!m;}
static float old(const Board*b,int n){Board x=*b;x.horizon=n;Cache c;cacheAt=1;float z=cached(&x,&tenNet,&c);cacheAt=0;return low(z);}
typedef struct{Board b;float y;int late;}Case;
static Case kase[N];static float lateShare=.5,weight=3,power[Streams];
typedef struct{uint64_t k;float v;}__attribute__((packed)) Late;
static Late *late[2];static long lates[2];static uint64_t *any[11];static long anys[11];
static Board boardOf(uint64_t k){Board b={0};for(int y=0;y<4;y++)for(int x=0;x<10;x++)if(k>>(10*y+9-x)&1)flip(&b,19-y,x);return b;}
static void loadLate(int n,char**f){
 for(int w=0;w<2;w++)for(int i=w?n-1:0;i<(w?n:n-1);i++){FILE*x=fopen(f[i],"rb");assert(x);fseek(x,0,SEEK_END);long m=ftell(x)/12;rewind(x);late[w]=realloc(late[w],12*(lates[w]+m));assert(fread(late[w]+lates[w],12,m,x)==(size_t)m);lates[w]+=m;fclose(x);}
 long m=0;for(long i=0;i<lates[0];i++)if(late[0][i].v>0)late[0][m++]=late[0][i];lates[0]=m; // parents: live ones
 FILE*x=fopen(getenv("TEN_TABLE"),"rb");uint64_t c;struct{uint64_t lo,hi;float p,e;}r;
 for(int k=1;fread(&c,8,1,x)==1;k++){any[k]=malloc(8*c);anys[k]=c;for(uint64_t i=0;i<c;i++){assert(fread(&r,24,1,x)==1);uint64_t v=0;for(int y=0;y<4;y++)for(int j=0;j<10;j++)if(r.lo>>(10*y+j)&1)v|=1ull<<(10*y+9-j);any[k][i]=v;}}
 fclose(x);
}
static void start(int j){live[j]=(Board){0};left[j]=uniform(&donors)<.5?CAP:10*(2+(int)(8*uniform(&donors)));power[j]=uniform(&donors);games++;}
// NEAR=1: the landings taught are the best one and two of those near it by the old network, for that's where a small error changes a choice
static int near;
/* PAIR=x, with NEAR: four landings of one piece at a time, the best and three near it, kept together in a batch. Their errors' differences from the four's mean count x times more:
   an error that all four share changes no choice. */
static float pair;
typedef struct{Board a[80];float z[80];int m;}Spot; // a piece's landings that keep ten alive, and what the old network says
static Spot spot[1500];static int spots;
static int nine;
static int others(int i,int end){
 while(i<end){
  int j=cursor;cursor=(cursor+1)%Streams;Board b=live[j];int n=left[j],need=(cellsOf(&b)+4*n)/40;
  static Board a[7][MAXC];int best[7],m[7];float top[7],high=0;
  for(int q=0;q<7;q++){m[q]=choices(&b,q,a[q]);top[q]=0;best[q]=-1;for(int c=0;c<m[q];c++){int d=a[q][c].linesCleared-b.linesCleared,t=a[q][c].tetrises>b.tetrises;if(d&&!t){a[q][c].finished=1;continue;}float v=bold(a[q]+c,n-1,need-t);if(v>top[q]){top[q]=v;best[q]=c;}}if(top[q]>high)high=top[q];}
  if(high<=0){start(j);continue;}
  if(spots<1500&&uniform(&donors)<.02){int q=(int)(7*uniform(&donors));Spot*p=spot+spots;p->m=0;if(best[q]>=0&&(cellsOf(a[q]+best[q])+4*(n-1))/40>1){for(int c=0;c<m[q]&&p->m<80;c++){Board x=a[q][c];int r=(cellsOf(&x)+4*(n-1))/40;if(x.finished||maxHeight(&x)>4*r||r<2||r>n-1)continue;x.horizon=n-1;p->a[p->m]=x;p->z[p->m++]=old(&x,n-1);}if(p->m>1)spots++;}}
  if(pair&&i<end){int q=(int)(7*uniform(&donors)),of=0,k=0;static Board x[4];
   for(int t=0;t<120&&k<4&&best[q]>=0;t++){int c=t?(int)(m[q]*uniform(&donors)):best[q];Board*y=a[q]+c;int r=(cellsOf(y)+4*(n-1))/40;
    if(t&&(y->finished||(t<100&&c==best[q])||uniform(&donors)>pow(bold(y,n-1,need-(y->tetrises>b.tetrises))/top[q],1)))continue;
    if(y->finished||maxHeight(y)>4*r||(r==1&&n-1<10+nine)||r<1||r>n-1){if(!t)break;continue;}x[k]=*y;x[k++].horizon=n-1;}
   if(k==4)for(of=0;of<4;of++)kase[i++]=(Case){x[of],old(x+of,n-1),0};
  }else for(int u=0;u<3&&i<end;u++){int q=(int)(7*uniform(&donors));if(best[q]<0)continue;int c=u?(int)(m[q]*uniform(&donors)):best[q];
   if(u&&near)for(int t=0;t<40&&(c==best[q]||a[q][c].finished||uniform(&donors)>pow(bold(a[q]+c,n-1,need-(a[q][c].tetrises>b.tetrises))/top[q],.7));t++)c=(int)(m[q]*uniform(&donors));
   Board x=a[q][c];int r=(cellsOf(&x)+4*(n-1))/40;
   if(x.finished||maxHeight(&x)>4*r||(r==1&&n-1<10+nine)||r<1||r>n-1)continue;x.horizon=n-1;kase[i++]=(Case){x,old(&x,n-1),0};}
  double sum=0,o[7];for(int q=0;q<7;q++)sum+=o[q]=best[q]<0?0:pow(fmax(top[q]/high,.001),power[j]);
  double r=uniform(stream+j)*sum;int k=-1;for(int q=0;q<7;q++)if(k<0&&o[q]>0&&(r-=o[q])<0)k=q;if(k<0){start(j);continue;}
  Board go=a[k][best[k]];go.score=go.linesCleared=go.tetrises=0;live[j]=go;if(--left[j]<2||(left[j]<11&&(cellsOf(&go)+4*left[j])/40<2))start(j);
 }
 return i;
}
// NINE=2: half of them are, NINE=1: all of them are the boards that can't be solved on the spot: any four cells with 9 pieces to come, two in three of them still alive, and the empty board with 10
static int lateOnes(int i,int end){
 int stop=nine==2?i+(end-i)/2:end;if(nine)for(int turn=0;i<stop;turn++){
  Board b={0};int n=9;if(turn%50==0)n=10;else{
   uint64_t k=any[9][(long)(anys[9]*uniform(&donors))];
   if(turn%3==0){int c[4],m=0;for(int j=0;j<40;j++)if(k>>j&1)c[m++]=j;assert(m==4);int j;do j=(int)(40*uniform(&donors));while(k>>j&1);k^=1ull<<c[(int)(4*uniform(&donors))]|1ull<<j;}
   b=boardOf(k);}
  b.horizon=n;kase[i++]=(Case){b,bold(&b,n,1),n};}
 while(i<end){
  uint64_t k;int n;if(uniform(&donors)<.6){Late*l=late[0]+(long)(lates[0]*uniform(&donors));k=l->k&((1ull<<40)-1);n=l->k>>40;}else{n=2+(int)(8*uniform(&donors));k=any[n][(long)(anys[n]*uniform(&donors))];}
  // down to the last piece: now and then play on from there to a live board further on
  for(;;){
   Board b=boardOf(k),a[MAXC];float v[MAXC];int m=choices(&b,(int)(7*uniform(&donors)),a),alive=0,dead=0;
   for(int c=0;c<m;c++){v[c]=a[c].linesCleared||a[c].finished?-1:bold(a+c,n-1,1);if(maxHeight(a+c)>4)v[c]=-1;if(v[c]>0)alive++;else if(!v[c])dead++;}
   double keep=dead?fmin(1,(alive+1.)/dead):0;int go=-1,seen=0;
   for(int c=0;c<m&&i<end;c++)if(v[c]>0||(!v[c]&&uniform(&donors)<keep)){Board x=a[c];x.horizon=n-1;x.score=0;kase[i++]=(Case){x,v[c],n-1};if(v[c]>0&&uniform(&donors)*++seen<1)go=c;}
   if(go<0||n<=2||i>=end)break;
   k=0;for(int y=0;y<4;y++)k|=(uint64_t)a[go].rows[19-y]<<(10*y);n--;
  }
 }
 return i;
}
static double drift,wrong;static FILE*lessons;
static void learn(void){
 int l=(int)(N*lateShare);if(lessons)assert(fread(kase,sizeof kase,1,lessons)==1);else lateOnes(others(0,N-l),N);drift=wrong=0;
 for(int epoch=0;epoch<Epochs;epoch++){
  int by=pair?4:1;for(int i=0;i<N;i+=by){int k=i+by*(int)(uniform(&shuffle)*(N-i)/by);for(int u=0;u<by;u++){Case t=kase[i+u];kase[i+u]=kase[k+u];kase[k+u]=t;}}
  for(int i=0;i<N;i+=Mini){static Table dt;static Net g;memset(&dt,0,sizeof dt);memset(&g,0,sizeof g);
   if(pair)for(int j=i;j<i+Mini;j+=4){static Cache c[4];float d[4],mid=0;int real[4],some=0;for(int u=0;u<4;u++){Case*e=kase+j+u;float z=forward(&e->b,&s.net,&online,c+u);
     if(e->late){d[u]=weight*(expf(fminf(z,11)-10)-e->y)/SCALE[e->late];if(!epoch)wrong+=fabsf(d[u])/l;}else{d[u]=low(z)-e->y;real[u]=z>-8&&z<10&&e->y>-8;if(real[u])mid+=d[u],some++;if(!epoch)drift+=d[u]*d[u]/(N-l);}}
    for(int u=0;u<4;u++){float g1=kase[j+u].late||!real[u]?d[u]:d[u]+pair*(d[u]-mid/some);g1=g1>3?3:g1<-3?-3:g1;backBoth(c+u,g1,0,&g,&dt,&kase[j+u].b);}}
   else for(int j=i;j<i+Mini;j++){Cache c;Case*e=kase+j;float z=forward(&e->b,&s.net,&online,&c),d;
    if(e->late){d=weight*(expf(fminf(z,11)-10)-e->y)/SCALE[e->late];if(!epoch)wrong+=fabsf(d)/l;}else{d=low(z)-e->y;if(!epoch)drift+=d*d/(N-l);}
    d=d>3?3:d<-3?-3:d;backBoth(&c,d,0,&g,&dt,&e->b);}
   kernelGradient(&g,&dt);update(&g);}}
 ema();
}
// The held-out landings from games: how much worse than exact, as tools/tenlate.py counts it
static void judge(int t,double secs){
 // regret: how much less the old network thinks of the landing the new one picks, in the chance's logarithm, a move
 double regret=0;for(int i=0;i<spots;i++){Spot*p=spot+i;int k=0,o=0;float v=-99;for(int j=0;j<p->m;j++){Cache c;float z=cached(p->a+j,&s.target,&c);if(z>v){v=z;k=j;}if(p->z[j]>p->z[o])o=j;}regret+=p->z[o]-p->z[k];}
 double kl=0,sq=0;long m=0,al=0;for(long i=0;i<lates[1];i+=7){Board b=boardOf(late[1][i].k&((1ull<<40)-1));b.horizon=late[1][i].k>>40;Cache c;float p=expf(low(cached(&b,&s.target,&c))-10),q=fmin(p/.08,.999),y=late[1][i].v/.08;kl+=(y>0?y*log(y/q):0)+(1-y)*log((1-y)/(1-q));m++;if(late[1][i].v>1e-3){sq+=pow(log(p/late[1][i].v),2);al++;}}
 if(nine){Pieces p={5};kl=sq=0;m=al=0;for(int i=0;i<4000;i++){Board b=boardOf(any[9][(long)(anys[9]*uniform(&p))]);b.horizon=9;Cache c;float y=bold(&b,9,1),z=low(cached(&b,&s.target,&c))-10;if(y<=0)continue;kl+=fabsf(expf(z)-y)/SCALE[9];sq+=pow(z-log(y),2);m++;al++;}}
 Board e={0};e.horizon=CAP;Cache c;printf("%d,%.0f s,drift %.4f,late %.4f,held-out %.5f,live ln error %.3f,empty %.3f,regret %.5f\n",t,secs,sqrt(drift),wrong,kl/m,sqrt(sq/al),cached(&e,&s.target,&c)-10,regret/spots);fflush(stdout);
}
int main(int argc,char**argv){
 assert(argc>5);uint32_t seed=strtoul(argv[1],0,10);int end=atoi(argv[2]),every=getenv("EVERY")?atoi(getenv("EVERY")):0;if(getenv("SHARE"))lateShare=atof(getenv("SHARE"));if(getenv("WEIGHT"))weight=atof(getenv("WEIGHT"));
 initTables();initBasis();tableSetup();if(!getenv("PUPIL"))tenTeacher(getenv("TENNET"));near=getenv("NEAR")!=0;nine=getenv("NINE")?atoi(getenv("NINE")):0;if(getenv("PAIR"))pair=atof(getenv("PAIR"));assert(!pair||(int)(N*lateShare)%4==0);loadLate(argc-4,argv+4);s.net=tenNet;s.target=tenNet;build(&s.net,&online);build(&s.target,&slow);
 shuffle.state=seed^0xd7b82ae1u;donors.state=seed^0xa3cf7125u;for(int j=0;j<Streams;j++){stream[j].state=seed+11111111u*(j+1);start(j);}
 FILE*from=getenv("PUPIL")?fopen(getenv("PUPIL"),"rb"):0,*to=getenv("LESSONS")?fopen(getenv("LESSONS"),"wb"):0;
 if(from){Pieces gen={seed};initNet(&s.net,&gen);s.target=s.net;build(&s.net,&online);build(&s.target,&slow);assert(fread(spot,sizeof spot,1,from)==1);spots=1500;lessons=from;}
 else{donors.state=77;while(spots<1500)others(0,N);donors.state=seed^0xa3cf7125u;for(int j=0;j<Streams;j++)start(j);}
 if(to){fwrite(spot,sizeof spot,1,to);for(int t=0;t<end;t++){lateOnes(others(0,N-(int)(N*lateShare)),N);if(fwrite(kase,sizeof kase,1,to)!=1)return 1;}return fclose(to);}
 if(getenv("FROM")){FILE*f=fopen(getenv("FROM"),"rb");assert(f&&fread(&s.net,sizeof(Net),1,f)==1);fclose(f);s.target=s.net;build(&s.net,&online);build(&s.target,&slow);}
 float rate=getenv("TRAIN_RATE")?strtof(getenv("TRAIN_RATE"),0):.0003f;struct timespec a,b;clock_gettime(CLOCK_MONOTONIC,&a);judge(0,0);
 for(int t=1;t<=end;t++){
  float done=(t-1)/(float)end;learningRate=rate*(done<.5?1:powf(.02f,2*done-1));
  adamStep=(t-1)*(long)Epochs*(N/Mini);learn();
  if(t%100==0||t==end){clock_gettime(CLOCK_MONOTONIC,&b);judge(t,b.tv_sec-a.tv_sec+1e-9*(b.tv_nsec-a.tv_nsec));}
  if(t==end||(every&&t%every==0)){char name[300];if(t==end)snprintf(name,300,"%s",argv[3]);else snprintf(name,300,"%s-%d.bin",argv[3],t);FILE*f=fopen(name,"wb");assert(f&&fwrite(&s.target,sizeof(Net),1,f)==1&&!fclose(f));}
 }
}
