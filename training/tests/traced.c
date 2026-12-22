// Traced targets: with no trace they are collectBoth's, and with one they obey the recursion, deaths included.
#define CHECKING
#include "../src/selfprice.c"
int main(void){
 static struct {Example a[N];} plain;static Example was[N];
 init(31);chance.state=5;price=20000;s.net.win[Last]=-3;s.target=s.net;build(&s.net,&online);build(&s.target,&slow);meanRisk=1;
 static Board l0[Streams];static Pieces st[Streams];static int sp[Streams];Pieces ch,dn;int cu,dead=0,joined=0;double worst=0;
 for(int r=0;r<8;r++){
  memcpy(l0,live,sizeof live);memcpy(st,stream,sizeof stream);memcpy(sp,spoil,sizeof spoil);ch=chance;dn=donors;cu=cursor;
#define AGAIN memcpy(live,l0,sizeof live);memcpy(stream,st,sizeof stream);memcpy(spoil,sp,sizeof spoil);chance=ch;donors=dn;cursor=cu
  collectBoth();memcpy(plain.a,buf,sizeof buf);AGAIN;
  trace=0;collectTraced();for(int i=0;i<N;i++)worst=fmax(worst,fmax(fabs(buf[i].y-plain.a[i].y),fabs(buf[i].alive-plain.a[i].alive)));AGAIN;
  trace=.9;collectTraced();memcpy(was,buf,sizeof buf);
  for(int i=0;i<N;i++){
   double mean=exp(plain.a[i].alive),got=exp(was[i].alive),ends=.1*mean+.9*DISCOUNT;
   int last=i+Streams>=N;double on=last?mean:.1*mean+.9*DISCOUNT*exp(was[i+Streams].alive);
   double e=fmin(fabs(got-mean),fmin(fabs(got-on),fabs(got-ends)));assert(e<1e-5);
   if(fabs(got-ends)<1e-6&&fabs(got-mean)>1e-4)dead++;
   if(!last&&fabs(got-on)<1e-6&&fabs(got-mean)>1e-5)joined++;
  }
  learnBoth();
 }
 assert(worst<1e-6&&dead>5&&joined>1000);printf("traced targets: no trace matches plain ones, %d deaths and %d joined steps checked\n",dead,joined);
}
