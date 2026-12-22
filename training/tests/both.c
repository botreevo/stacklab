// The two-output trainer's targets against a direct calculation, at a price where both outputs matter.
#define TESTING
#include "../src/both.c"
static void rough(const uint16_t *rows,double *x){for(int i=0;i<7;i++)x[i]=(rows[19]*(i+3)+rows[18]*5)%6;} // any order, with ties
int main(void){for(int judged=0;judged<2;judged++){
 if(judged){dealerRisks=rough;strength=.6;}
 init(31);chance.state=5;price=20000;double worst=0;int fatal=0;
 for(int r=0;r<12;r++){
  collectBoth();
  for(int i=0;i<N;i+=7){
   double q=0,risk=0,bad[7],odds[7];rough(buf[i].b.rows,bad);tilted(bad,strength,odds);
   for(int p=0;p<7;p++){
    Board c[MAXC];int n=choices(&buf[i].b,p,c);double top=-INFINITY,bq=0,br=1;
    for(int k=0;k<n;k++){
     double e=c[k].score-buf[i].b.score,x=0,l=1;Cache z;
     if(!c[k].finished){c[k].horizon=1;x=1000*forward(c+k,&s.target,&slow,&z);l=fmin(1,exp(logit(&s.target,&z)));}
     if(e+x-price*l>top){top=e+x-price*l;bq=e+x;br=l;}
    }
    double w=judged?odds[p]:1/7.;q+=w*bq;risk+=w*br;fatal+=br==1;
   }
   worst=fmax(worst,fmax(fabs(buf[i].y-DISCOUNT*q/1000),fabs(buf[i].alive-log(DISCOUNT*risk))));
  }
  learnBoth();
 }
 assert(worst<2e-3&&fatal);printf("%s points and risk targets match direct ones, largest difference %.1e\n",judged?"judged:":"ordinary:",worst);
}}
