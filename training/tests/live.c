// The survival trainer's targets against a direct calculation that values every landing from scratch.
#define TEST
#include "../src/live.c"
int main(void){
 init(31);chance.state=5;int dead=0,tall=0;double worst=0;
 for(int r=0;r<16;r++){
  evil=r<12?0:.3; // the last rounds face the adversary
  gather();
  for(int i=0;i<N;i+=7){
   double risk=0,most=0;
   for(int q=0;q<7;q++){
    Board c[MAXC];int n=choices(&buf[i].b,q,c);double low=1;
    for(int k=0;k<n;k++)if(!c[k].finished){Cache z;c[k].horizon=1;low=fmin(low,exp(forward(c+k,&s.target,&slow,&z)+START));}
    risk+=low;most=fmax(most,low);dead+=low==1;
   }
   worst=fmax(worst,fabs(buf[i].y-log(DISCOUNT*((1-evil)*risk/7+evil*most))));tall+=maxHeight(&buf[i].b)>12;
  }
  learn();
 }
 assert(worst<1e-4&&tall);printf("survival targets match direct ones, largest difference %.1e, %d tall boards\n",worst,tall);
}
