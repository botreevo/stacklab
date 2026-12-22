// Check every kind of weight against central differences, and nearby() against forward(). With DEEP
// there is no nearby(), so forward() is checked against plain loops instead.
#if DEEP
#define DELTA 0
#else
#define DELTA 1
#endif
#include "zen.c"
static Board b;
#if SPATIAL && DEEP
static float plain(const Board *b,const Net *net){
 static float x[DEEP+1][18][10][H];float f[F],h[D],u[D],v=net->out[D];
#define SOLID(y,i) ((y)>19||(i)<0||(i)>9||b->rows[y]>>(i)&1)
 for(int l=0;l<=DEEP;l++)for(int y=0;y<18;y++)for(int i=0;i<10;i++)for(int j=0;j<H;j++){
  float a=l?net->conv[l-1][9*H][j]:net->kernel[Bits][j];
  if(!l){for(int p=0;p<12;p++)if(SOLID(y+p/3,i+p%3-1))a+=net->kernel[p][j];}
  else for(int p=0;p<9;p++){
   int r=y+p/3-1,c=i+p%3-1;if(r<0||r>17||c<0||c>9)continue;
   for(int k=0;k<H;k++)a+=x[l-1][r][c][k]*net->conv[l-1][p*H+k][j];
  }
  x[l][y][i][j]=act(a)+(l?x[l-1][y][i][j]:0);
 }
 for(int y=0;y<18;y++)for(int j=0;j<R;j++){
  float a=net->rows[10*H][j];for(int i=0;i<10*H;i++)a+=x[DEEP][y][i/H][i%H]*net->rows[i][j];
  f[y*R+j]=act(a);
 }
 for(int i=0;i<10;i++)for(int j=0;j<C;j++){
  float a=net->cols[18*H][j];for(int y=0;y<18*H;y++)a+=x[DEEP][y/H][i][y%H]*net->cols[y][j];
  f[18*R+i*C+j]=act(a);
 }
 for(int j=0;j<16;j++)f[Spatial+j]=basis[b->horizon][j];
 for(int j=0;j<D;j++){h[j]=0;for(int i=0;i<F;i++)h[j]+=f[i]*net->dense[i][j];h[j]=act(h[j]);}
 for(int j=0;j<D;j++){u[j]=net->residual[D][j];for(int i=0;i<D;i++)u[j]+=h[i]*net->residual[i][j];v+=(h[j]+act(u[j]))*net->out[j];}
 return v;
}
#endif
static double loss(void){
 build(&s.net,&online);Cache c;double v=forward(&b,&s.net,&online,&c),z=logit(&s.net,&c);
 return .7*v+SURVIVAL*(log1p(exp(-z))+.7*z);       // back(e=.7, label=.3)
}
int main(void){
 setvbuf(stdout,NULL,_IONBF,0);
 init(7);Pieces rng={99};float *w=(float*)&s.net;int n=sizeof(Net)/sizeof(float);
 // Heads that start at zero would hide every other gradient.
 for(int i=0;i<n;i++)if(w[i]==0)w[i]=.1f*(uniform(&rng)-.5f);
 int heads=sizeof s.net.out/sizeof(float)+sizeof s.net.win/sizeof(float);
 for(int i=n-heads;i<n;i++)w[i]=2*(uniform(&rng)-.5f);
 s.target=s.net;build(&s.net,&online);build(&s.target,&slow);
 double worst=0,sum=0;int moves=0,ended=0;
 for(int t=0;t<3000;t++){
  int p=nextPiece(&rng);Board cand[MAXC];int k=choices(&b,p,cand);
  if(!k){b=(Board){0};continue;}
  b.horizon=1+t%CAP;Cache c;
#if !(SPATIAL && DEEP)
  Base base;prepare(&b,&s.net,&online,&base,&c);
#endif
  for(int i=0;i<k;i++){
   cand[i].horizon=b.horizon;ended+=cand[i].finished;
#if SPATIAL && DEEP
   if(moves%20){moves++;continue;}
   float other=cand[i].finished?0:plain(cand+i,&s.net);
#else
   float other=nearby(&base,cand+i,&s.net,&online);
#endif
   double d=fabs(other-forward(cand+i,&s.net,&online,&c));
   if(d>worst)worst=d;moves++;
  }
  b=cand[(int)(uniform(&rng)*k)];if(b.finished)b=(Board){0};
 }
 assert(ended);printf("%d parameters; %d candidates (%d topped out), largest difference %.1e\n",n,moves,ended,worst);assert(worst<1e-4);
 b=(Board){0};b.horizon=60;for(int i=0;i<9;i++){b=move(b,nextPiece(&rng),59);if(b.finished){b=(Board){0};i=-1;}b.horizon=60;}
 assert(!b.finished);b.horizon=60;
 build(&s.net,&online);Cache c;Net g={0};static Table dt;
 forward(&b,&s.net,&online,&c);back(&c,.7,.3,&g,&dt,&b);kernelGradient(&g,&dt);
 float *a=(float*)&g;int bad=0,checked=0;double big=0;
 for(int i=0;i<n;i+=n>4000?n/2000:1){
  float old=w[i];int state=0;double num[2];     // 0 kink inside the step, 1 agrees, 2 wrong
  for(float e=.002f;e>.0002f&&state!=1;e/=2){
   for(int k=0;k<2;k++){float h=e/(1+k);w[i]=old+h;double hi=loss();w[i]=old-h;double lo=loss();w[i]=old;num[k]=(hi-lo)/(2*h);}
   if(fabs(num[0]-num[1])>.0005+.01*fabs(num[0]))continue;
   state=fabs(num[0]-a[i])>.0007+.02*fabs(a[i])?2:1;
  }
  if(!state)continue;
  checked++;if(fabs(a[i])>big)big=fabs(a[i]);sum+=a[i]*a[i];
  if(state==2&&bad++<5)printf("weight %d: numeric %f analytic %f\n",i,num[0],a[i]);
 }
 printf("%d of %d sampled gradients checked, rms %.3f, largest %.2f, %d wrong\n",checked,n>4000?(n-1)/(n/2000)+1:n,sqrt(sum/checked),big,bad);
 // A kink exactly at a weight's current value can fool the numeric estimate.
 assert(bad<=checked/500&&checked>500);
}
