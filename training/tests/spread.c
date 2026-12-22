// The extra outputs of SPREAD=1: gradients against central differences, in their own weights and in the shared ones, and
// targets that are distributions. With a state.bin, also whether games played out from its boards score as often below
// each step as the outputs say, and how hard they pull on the last shared layer beside the points output.
#include "../src/zen.c"
static Board b;static float y[Atoms];
static double loss(void){
 build(&s.net,&online);Cache c;forward(&b,&s.net,&online,&c);double z[Atoms],top=-INFINITY,sum=0,l=0;
 for(int a=0;a<Atoms;a++){z[a]=spread.net.w[D][a];for(int j=0;j<D;j++)z[a]+=(double)c.sum[j]*spread.net.w[j][a];if(z[a]>top)top=z[a];}
 for(int a=0;a<Atoms;a++)sum+=exp(z[a]-top);
 for(int a=0;a<Atoms;a++)l-=y[a]*(z[a]-top-log(sum));
 return l;
}
static void check(float *w,const float *g,int n,int every,double scale){
 int bad=0,seen=0;double big=0;
 for(int i=0;i<n;i+=every){
  float old=w[i];double num[2];
  for(int k=0;k<2;k++){float h=.002f/(1+k);w[i]=old+h;double hi=loss();w[i]=old-h;double lo=loss();w[i]=old;num[k]=scale*(hi-lo)/(2*h);}
  if(fabs(num[0]-num[1])>1e-5+.01*fabs(num[0]))continue; // a kink inside the step
  seen++;big=fmax(big,fabs(g[i]));if(fabs(num[0]-g[i])>5e-5+.02*fabs(g[i])&&bad++<5)printf("weight %d: numeric %g analytic %g\n",i,num[0],g[i]);
 }
 printf("%d of %d checked, largest %.2g, %d wrong\n",seen,(n+every-1)/every,big,bad);assert(seen>n/every/2&&bad<=seen/200&&big>0);
}
static void sums(void){for(int i=0;i<N;i++){double t=0;for(int a=0;a<Atoms;a++)t+=buf[i].spread[a];assert(fabs(t-1)<1e-3);}}
int main(int argc,char **argv){
 init(7);Pieces rng={99};
 if(argc<2){
  collect();sums();
  float at[Atoms]={0},p[2]={.25,.75};place(p,2,1300,1,at);double m=0,t=0;for(int a=0;a<Atoms;a++){m+=at[a]*a*Atom;t+=at[a];}assert(fabs(t-1)<1e-6&&fabs(m-1600)<.01);
  float *w=(float*)&s.net;int n=sizeof(Net)/4;for(int i=0;i<n;i++)if(w[i]==0)w[i]=.1f*(uniform(&rng)-.5f);
  for(int j=0;j<=D;j++)for(int a=0;a<Atoms;a++)spread.net.w[j][a]=2*(uniform(&rng)-.5f);
  s.target=s.net;build(&s.net,&online);build(&s.target,&slow);
  for(int i=0;i<9;i++){b.horizon=60;b=move(b,nextPiece(&rng),59);if(b.finished){b=(Board){0};i=-1;}}b.horizon=60;
  for(int a=0;a<Atoms;a++)y[a]=a>=20&&a<30?.1:0;
  Net g={0};static Table dt;static Head gs;Cache c;forward(&b,&s.net,&online,&c);backSpread(&c,y,&gs);backBoth(&c,0,0,&g,&dt,&b);kernelGradient(&g,&dt);
  check((float*)&spread.net,(float*)&gs,(D+1)*Atoms,7,1);check(w,(float*)&g,n,37,SPREADWEIGHT);return 0;
 }
 FILE *f=fopen(argv[1],"rb");assert(f&&fread(&s,sizeof s,1,f)==1&&fread(live,sizeof live,1,f)==1&&!fseek(f,sizeof stream+sizeof shuffle+sizeof donors,SEEK_CUR)&&fread(phase,sizeof phase,1,f)==1);
 assert(!fseek(f,-(long)sizeof spread,SEEK_END)&&fread(&spread,sizeof spread,1,f)==1);fclose(f);build(&s.net,&online);build(&s.target,&slow);
 int plays=argc>2?atoi(argv[2]):20,games=0,cover[10]={0};double gap=0,means=0,values=0,scores=0;
 for(int j=0;j<Streams;j++){
  Board from=live[j];from.horizon=phase[j];Cache c;float v=1000*evaluate(&from,&s.target,&slow,&c),p[Atoms],mean=0;outlook(&spread.target,&c,p);for(int a=0;a<Atoms;a++)mean+=p[a]*a*Atom;
  means+=mean/Streams;values+=v/Streams;gap+=fabs(mean-v)/Streams;
  for(int k=0;k<plays;k++){
   Board x=from;for(int left=phase[j];left>0&&!x.finished;left--){x.horizon=left;x=move(x,nextPiece(&rng),left-1);}
   double at=(x.score-from.score)/(double)Atom,below=0;for(int a=0;a<Atoms;a++)below+=p[a]*fmin(1,fmax(0,at-a+.5));
   scores+=(x.score-from.score)/(double)(Streams*plays);cover[(int)fmin(9,below*10)]++;games++;
  }
 }
 printf("%d games from %d boards averaged %.0f; points output %.0f, mean of the spread %.0f, average gap %.0f\n",games,Streams,scores,values,means,gap);
 printf("games in each tenth of the predicted spread, per cent (10 each if right):");for(int q=0;q<10;q++)printf(" %.0f",100.*cover[q]/games);
 collect();sums();double a=0,e=0,l=0;static Head gs;
 for(int i=0;i<N;i++){Cache c;float v=forward(&buf[i].b,&s.net,&online,&c)-buf[i].y,w=.1f*(probability(&s.net,&c)-buf[i].alive);backSpread(&c,buf[i].spread,&gs);
  for(int j=0;j<D;j++){a+=pull[j]*pull[j];e+=v*v*s.net.out[j]*s.net.out[j];l+=w*w*s.net.win[j]*s.net.win[j];}}
 printf("\nrms pull on the last shared layer, over the points output's: %.4f at weight %g; survival output at weight .1 (if trained): %.4f\n",sqrt(a/e),(double)(SPREADWEIGHT),sqrt(l/e));
}
