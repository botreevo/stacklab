// steer.c: the gradient of every kind of weight against central differences, a landing valued by its differences against the whole sum,
// targets that can be reached, and the network handed on to play against the steering one with the target it stands for.
#define CHECKING
#include "../src/steer.c"
static Lesson l;static Ground z,y;
static double loss(void){build(&s.net,&online);views(&seen,&s.net,&aim.net);Cache c;ground(&l.b,&l.t,l.k,&s.net,&seen,&z,&c);double v=finish(&s.net,z.h,&c),q=logit(&s.net,&c);
 return .5*(v-l.cells)*(v-l.cells)+log1p(exp(q))-l.match*q;}
int main(void){
 fresh(5);for(int k=0;k<=Far;k++)clockAt(k,Far,clocks[k]);Pieces r={77};
 for(int j=0;j<=D;j++){s.net.win[j]=uniform(&r)-.5;s.net.out[j]=uniform(&r)-.5;}
 for(int j=0;j<H;j++)s.net.kernel[Bits][j]=.2f*(uniform(&r)-.5f); // from 0, an empty window sits on the corner of act
 Game g={0};g.r.state=9;double off=0;long landings=0,wrong[8]={0},tried=0;
 for(int i=0;i<400;i++){
  set(&g,Far);l=(Lesson){g.path[0],g.t,g.all,3*uniform(&r),uniform(&r)};assert(!l.t.finished&&(cellsOf(&l.t)-cellsOf(&l.b)-4*l.k)%10==0);
  g.at=g.all;g.path[g.at]=l.t;build(&s.net,&online);views(&seen,&s.net,&aim.net);Cache c,d;ground(&l.b,&l.t,l.k,&s.net,&seen,&z,&c);
  Board o[MAXC];int n=choices(&l.b,i%7,o);
  for(int k=0;k<n;k++){if(o[k].finished)continue;double a=reached(&z,o+k,&s.net,&seen,&c),aw=logit(&s.net,&c);ground(o+k,&l.t,l.k,&s.net,&seen,&y,&d);double b=finish(&s.net,y.h,&d),bw=logit(&s.net,&d);landings++;off=fmax(off,fmax(fabs(a-b),fabs(aw-bw)));}
  if(i%20)continue;
  static Net grad;static Slopes dt;static Aim ga;memset(&grad,0,sizeof grad);memset(&dt,0,sizeof dt);memset(ga,0,sizeof ga);double e[2]={0};build(&s.net,&online);slopes(&l,&grad,&dt,e);fold(dt.b,grad.kernel,grad.kernel[Bits]);fold(dt.t,ga,0);
  float *w=(float*)&s.net,*dw=(float*)&grad;int all=sizeof(Net)/4,at[]={offsetof(Net,kernel)/4,offsetof(Net,rows)/4,offsetof(Net,cols)/4,offsetof(Net,dense)/4,offsetof(Net,residual)/4,offsetof(Net,out)/4,offsetof(Net,win)/4,all};
  for(int part=0;part<8;part++){
   double got[25],want[25],size=0;
   for(int t=0;t<25;t++){
    float *x=part<7?w+at[part]+(int)(uniform(&r)*(at[part+1]-at[part])):(float*)aim.net+(int)(uniform(&r)*Bits*H);want[t]=part<7?dw[x-w]:((float*)ga)[x-(float*)aim.net];
    float old=*x;const float h=1e-3f;*x=old+h;double a=loss();*x=old-h;double b=loss();*x=old;got[t]=(a-b)/(2*h);size+=want[t]*want[t]/25;
   }
   for(int t=0;t<25;t++)wrong[part]+=fabs(got[t]-want[t])>.03*sqrt(size)+1e-3;
  }
  tried+=25;
 }
 printf("steer: %ld landings within %.1e. Gradients off, of %ld for each kind of weight:",landings,off,tried);for(int i=0;i<8;i++)printf(" %ld",wrong[i]);puts(""); // a few cross a corner of act
 assert(off<2e-4);for(int i=0;i<8;i++)assert(wrong[i]<=tried/25);
 // "same": with the board as its own target and the longest clock, the network handed on has the same last sums
 static Net n;s.target=s.net;memcpy(aim.target,aim.net,sizeof aim.net);player("same",5,&n);static Views v;views(&v,&s.target,&aim.target);static Table t;build(&n,&t);double far=0;
 for(int i=0;i<200;i++){set(&g,Far);Board b=g.path[0];g.at=g.all;g.path[g.at]=g.t;b.horizon=1;Cache c,d;ground(&b,&b,Far,&s.target,&v,&z,&c);finish(&s.target,z.h,&c);basis[1][0]=0;forward(&b,&n,&t,&d);for(int j=0;j<D;j++)far=fmax(far,fabs(c.sum[j]-d.sum[j]));}
 // forward's clock is selfprice's, all of whose inputs but the last now have no weight
 printf("handed on within %.1e\n",far);assert(far<2e-4);
 Net a;Pieces gen={5};memset(&a,0,sizeof a);initNet(&a,&gen);assert(!memcmp(a.out,n.out,sizeof a.out)&&n.win[D]==-10&&!n.win[0]);
}
