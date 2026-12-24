// MID=300: the clocks played, the frozen network's values, and targets that agree with the network when nothing is taught.
// Build as tools/middle.sh builds the trainer, with -DLABELS=0. tests/middle NET FROZEN is given by FROZEN in the environment, as is PRUNER_NET
#include <stdio.h>
#include "../src/zen.c"
int main(int argc,char**argv){
 assert(argc==2);init(5);FILE*f=fopen(argv[1],"rb");assert(f&&fread(&s.net,sizeof(Net),1,f)==1);fclose(f);s.target=s.net;build(&s.net,&online);build(&s.target,&slow);freeze();assert(prunerLoad(getenv("PRUNER_NET")));
 int low=1000,high=0,cells[2]={0};double off=0,square=0;long n=0,clocks[341]={0},empty=0;
 for(int r=0;r<120;r++){collect();if(r<40)continue;for(int i=0;i<N;i++){int h=buf[i].b.horizon;clocks[h]++;if(h<low)low=h;if(h>high)high=h;Board b=buf[i].b;double d=1000*buf[i].y-forecast(b,h,0);off+=d;square+=d*d;n++;empty+=maxHeight(&b)==0;
  if(i%997==0){Cache c;Board x=b;x.horizon=300;float want=1000*forward(&x,&frozen,&frozenTable,&c),got=forecast(b,300,0);assert(fabsf(want-got)<.5f);}}}
 printf("clocks %d to %d, %ld to %ld of each; empty %.2f%%; target less value %.1f points on average, %.0f typically; deaths %lld in %ld\n",low,high,clocks[301],clocks[340],100.*empty/n,off/n,sqrt(square/n),train_deaths,n*3/2);
 assert(low==301&&high==340);
}
