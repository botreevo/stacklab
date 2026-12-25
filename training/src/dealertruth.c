/* truth DEALER S FIRST BOARDS PLAYS: what each of a deal's seven pieces is really worth under this dealer (100 pieces, the training player), by PLAYS games from each, with the network's own errors along the way as a control. line: board, piece, over, gain, network, today's, truth, its error, push cost ahead in nats, its error */
#define APPLUCK_PARTS
#include "appluck.c"
#include "push.h"
#include "dealer.h"
static Judge J;static uint32_t z;
static double deal(Board*b,double s,int n,float*now,double*step,double*kl,int*stop){ // one deal; step: exact backup less now
 static Look l;look(J,b,&l);double w[7],x[7],p[7],v[7];Board a[7];float h[7][64];
 for(int i=0;i<7;i++){int over=!l.count[i];w[i]=v[i]=0;if(!over){a[i]=l.a[i][l.at[i]];over=a[i].finished;w[i]=v[i]=a[i].score-b->score;}if(!over){dealerBefore(a+i,h[i]);w[i]+=dealerWorth(h[i],s);if(n>1)v[i]+=dealerSays(h[i],s,n-1);}w[i]/=3700;}
 pushOdds(w,s,x,p);double m=0,k=0;for(int i=0;i<7;i++){m+=p[i]*v[i];k+=p[i]*log(7*p[i]+1e-30);}*step=m-*now;*kl=k;
 double c=uniform(&z);int i=0;for(;i<6&&(c-=p[i])>=0;i++);if(!l.count[i]||a[i].finished){*stop=1;return 0;}*now=v[i]-(a[i].score-b->score);*b=a[i];return 0;}
int main(int c,char**v){initTables();pushSetup();J=judge("next");dealerOpen(v[1]);double s=atof(v[2]);int first=atoi(v[3]),B=atoi(v[4]),N=atoi(v[5]);static Look l;
 for(int g=first;g<first+B;g++){z=(uint32_t)mix64(g+0x77aaull);Board b;int at,ok=0;
  while(!ok){memset(&b,0,sizeof b);at=20+uniform(&z)*200;int stop=0;double q,k;float e=0;for(int i=0;i<at&&!stop;i++){b.linesCleared=0;deal(&b,s,100,&e,&q,&k,&stop);}ok=!stop;}
  b.linesCleared=0;look(J,&b,&l);
  for(int i=0;i<7;i++){int over=!l.count[i];Board a;if(!over){a=l.a[i][l.at[i]];over=a.finished;}if(over){printf("%d,%d,1,0,0,0,0,0,0,0\n",g,i);continue;}
   float h[64];dealerBefore(&a,h);float w0=dealerWorth(h,s),t0=dealerWorth(h,0);double A=0,AA=0,K=0,KK=0;
   for(int r=0;r<N;r++){Board d=a;d.linesCleared=0;float now=w0;double sum=0,ks=0;int stop=0;for(int n=100;n>0&&!stop;n--){double q,k;deal(&d,s,n,&now,&q,&k,&stop);sum+=q;ks+=k;}A+=sum;AA+=sum*sum;K+=ks;KK+=ks*ks;}
   A/=N;K/=N;printf("%d,%d,0,%d,%.1f,%.1f,%.1f,%.1f,%.4f,%.4f\n",g,i,a.score-b.score,w0,t0,w0+A,sqrt((AA/N-A*A)/N),K,sqrt((KK/N-K*K)/N));fflush(stdout);}}}
