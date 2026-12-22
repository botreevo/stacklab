// The two-output trainer's targets against a direct calculation, at a price where both outputs matter.
#define TESTING
#include "../src/both.c"
int main(void){
 init(31);chance.state=5;price=20000;double worst=0;int fatal=0;
 for(int r=0;r<12;r++){
  collectBoth();
  for(int i=0;i<N;i+=7){
   double q=0,risk=0;
   for(int p=0;p<7;p++){
    Board c[MAXC];int n=choices(&buf[i].b,p,c);double top=-INFINITY,bq=0,br=1;
    for(int k=0;k<n;k++){
     double e=c[k].score-buf[i].b.score,x=0,l=1;Cache z;
     if(!c[k].finished){c[k].horizon=1;x=1000*forward(c+k,&s.target,&slow,&z);l=fmin(1,exp(logit(&s.target,&z)));}
     if(e+x-price*l>top){top=e+x-price*l;bq=e+x;br=l;}
    }
    q+=bq;risk+=br;fatal+=br==1;
   }
   worst=fmax(worst,fmax(fabs(buf[i].y-DISCOUNT*q/7000),fabs(buf[i].alive-log(DISCOUNT*risk/7))));
  }
  learnBoth();
 }
 assert(worst<2e-3&&fatal);printf("points and risk targets match direct ones, largest difference %.1e\n",worst);
}
