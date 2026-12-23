/* A network told the last piece dealt by NES odds (net.h's TOLD): pieces come by the exact odds; an older network begins by
   playing as before; the cached and full values agree; the new weights' gradient is right; targets use the odds.   test-told MODEL */
#define TESTING
#include "../src/both.c"
static float value(const Board *b,float *risk){Base z;return bothAt(&z,b,&s.target,&slow,risk);}
int main(int argc,char **argv){
 assert(argc==2);initTables();initBasis();readNet(argv[1],&s.target);build(&s.target,&slow);setPrice(1.2e8);
 long count[8][7]={{0}},n=7000000;Pieces luck={3};double worst=0;
 for(int l=0;l<8;l++){double o[7],sum=0;nesOdds(l,o);for(long i=0;i<n;i++)count[l][nesDeal(l,&luck)]++;
  for(int p=0;p<7;p++){double e=o[p]/7;sum+=o[p];worst=fmax(worst,fabs(count[l][p]-n*e)/sqrt(n*e*(1-e)));}assert(fabs(sum-7)<1e-12);}
 printf("odds: largest of 56 gaps %.2f standard errors\n",worst);assert(worst<4.5);
 static Board b[500];Board x={0};for(int i=0;i<500;i++){Board c[MAXC];int k=choices(&x,nextPiece(&luck),c);x=c[(int)(uniform(&luck)*k)];if(x.finished)x=(Board){0};x.horizon=1;b[i]=x;}
 for(int i=0;i<500;i++){float r,u;Board y=b[i];y.last=0;float q=value(&y,&u);for(int l=1;l<8;l++){y.last=l;assert(value(&y,&r)==q&&r==u);}}
 puts("an older network plays as before whatever the last piece");
 for(int j=0;j<7;j++)for(int k=0;k<D;k++)s.target.dense[F-7+j][k]=.3*(uniform(&luck)-.5);
 s.net=s.target;build(&s.target,&slow);build(&s.net,&online);double most=0,differ=0;
 for(int i=0;i<500;i++){Cache c;float r,q=value(b+i,&r),f=forward(b+i,&s.target,&slow,&c),l=fmin(0,logit(&s.target,&c));most=fmax(most,fmax(fabs(q-f),fabs(r-l)));Board y=b[i];y.last=0;float a=value(&y,&r);differ=fmax(differ,fabs(a-q));}
 printf("cached against full: %.2g apart at most, and the last piece changes values by up to %.2g\n",most,differ);assert(most<2e-3&&differ>.01);
 double off=0;for(int i=0;i<40;i++){
  Board *e=b+i*12;Net g={0};Table dt={0};Cache c;forward(e,&s.net,&online,&c);backBoth(&c,1,.7,&g,&dt,e);if(!e->last)continue;
  int k=(int)(uniform(&luck)*D);float *w=&s.net.dense[F-8+e->last][k],was=*w,h=.02;double v[2];
  for(int t=0;t<2;t++){*w=was+(t?h:-h);v[t]=forward(e,&s.net,&online,&c);v[t]+=.7*logit(&s.net,&c);}*w=was;
  double slope=(v[1]-v[0])/(2*h);off=fmax(off,fabs(slope-g.dense[F-8+e->last][k])/(.05+fabs(slope)));}
 printf("gradient of the new weights: off by %.2g at most\n",off);assert(off<.1);
 init(1);s.target=s.net;readNet(argv[1],&s.net);s.target=s.net;build(&s.net,&online);build(&s.target,&slow);
 for(int t=0;t<20;t++)collectBoth();double gap=0;int seen=0;
 for(int i=0;i<N;i+=97){Board y=buf[i].b,to;double q=0,r=0,o[7];nesOdds(y.last,o);seen+=y.last>0;Base z;for(int p=0;p<7;p++){Pair v=pick(&y,p,&s.target,&slow,&z,&to);q+=o[p]*v.points;r+=o[p]*exp(v.risk);}
  gap=fmax(gap,fmax(fabs(buf[i].y-DISCOUNT*q/7),fabs(buf[i].alive-log(DISCOUNT*r/7))));}
 printf("training targets: %.2g from the odds' average, %d boards with a last piece\n",gap,seen);assert(gap<1e-4&&seen>5);
}
