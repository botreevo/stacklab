// TENAHEAD in src/zen.c: with nothing pruned or left out, its values are those of the plain recursion over every reply. Run from training/, with TEN_TABLE and PRUNER_NET, built as in PLAN.md
#define TENAHEAD 2
#define TENAHEADTOP 999
#define TENAHEADREPLIES 999
#define TENAHEADNEAR 99.f
static float aheadFrom=1; // nothing is looked at while the boards are gathered
#define TENAHEADFROM aheadFrom
#define TENAHEADMASS 2.f
#define TENAHEADKEEP 999
#include "zen.c"
static double plain(const Board*b,int n,int more){float v;if(tenKnown(b,n,&v))return TENPAY*v;double sum=0;for(int q=0;q<7;q++){Board a[MAXC];int m=choices(b,q,a);double top=0;for(int j=0;j<m;j++){if(a[j].finished)continue;double w=more?plain(a+j,n-1,more-1):forecast(a[j],n-1,NULL);if(w>top)top=w;}sum+=top;}return sum/7;}
int main(void){init(5);FILE*f=fopen("models/hundred/ten-18000-avg1000.bin","rb");assert(f&&fread(&s.net,sizeof(Net),1,f)==1);s.target=s.net;build(&s.net,&online);build(&s.target,&slow);tenSetup();assert(prunerLoad(getenv("PRUNER_NET")));
 double worst[2]={0};for(int t=0;t<9;t++)collect();aheadFrom=0;int n[2]={0};
 for(int i=0;i<N;i+=5){Board b=buf[i].b;int h=b.horizon;for(int more=0;more<2;more++){if(more&&n[1]>=12)continue;double x=aheadValue(&b,h,more),y=plain(&b,h,more);if(y<TENPAY*1e-6)continue;double d=fabs(x/y-1);if(d>worst[more])worst[more]=d;n[more]++;}}
 printf("one piece: %d boards, largest gap %.2g; two pieces: %d boards, %.2g\n",n[0],worst[0],n[1],worst[1]);assert(worst[0]<1e-4&&worst[1]<1e-4&&n[1]>3);}
