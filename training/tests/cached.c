// DELTA=2: the cached values must equal forward(), including after the target network changes.
#undef DELTA
#define DELTA 2
#include "zen.c"
int main(void){
 init(7);Pieces rng={99};double worst=0;long n=0;
 for(int k=0;k<4;k++){
  for(int j=0;j<=D;j++)s.net.out[j]=s.net.win[j]=uniform(&rng)-.5f; // large enough to show an error
  s.target=s.net;build(&s.net,&online);build(&s.target,&slow);
  for(int g=0;g<40;g++){
   Board b={0};
   while(!b.finished){
    Board a[MAXC];int m=choices(&b,nextPiece(&rng),a),best=0;if(!m)break;
    for(int i=0;i<m;i++){
     if(maxHeight(a+i)<maxHeight(a+best))best=i;
     if(a[i].finished)continue;
     a[i].horizon=1+(int)(uniform(&rng)*CAP);Cache x,y;
     double d=fabs(forward(a+i,&s.target,&slow,&x)-cached(a+i,&s.target,&y))+fabs(logit(&s.target,&x)-logit(&s.target,&y));
     if(d>worst)worst=d;n++;
    }
    b=a[uniform(&rng)<.7?best:(int)(uniform(&rng)*m)];
   }
  }
  train(); // moves the target through ema()
 }
 printf("%ld boards valued from the cache, largest difference %.1e\n",n,worst);assert(n>10000&&worst<1e-4);
}
