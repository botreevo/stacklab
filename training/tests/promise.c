// PROMISE deals: every game keeps the promise, and they are spread as even deals with the broken ones thrown out.
#define main race_main
#include "../src/race.c"
#undef main
enum {T=400000};
static void tally(const int *d,double *a,double *b){for(int i=0;i<RACE_H;i++)a[i*7+d[i]]++;int c=0;for(int i=0;i<RACE_H;i++)c+=d[i]==0;b[c]++;}
int main(void){
 promiseSetup();static double x[2][RACE_H*7],y[2][RACE_H+1];Pieces r={5};
 for(int g=0;g<T;g++){int d[RACE_H],need=PROMISE,odd=0,i=0,o=0;for(int n=RACE_H;n;n--)d[RACE_H-n]=promised(&r,n,&need,&odd);
  for(int j=0;j<RACE_H;j++){i+=d[j]==0;o+=d[j]==6;}assert(i>=PROMISE&&o%2==0&&d[RACE_H-1]==0);tally(d,x[0],y[0]);}
 long tried=0;for(int g=0;g<T;){int d[RACE_H],i=0,o=0;tried++;for(int j=0;j<RACE_H;j++){d[j]=j==RACE_H-1?0:nextPiece(&r);i+=d[j]==0;o+=d[j]==6;}
  if(i>=PROMISE&&o%2==0){tally(d,x[1],y[1]);g++;}}
 double worst=0;for(int k=0;k<(RACE_H-1)*7;k++){double p=(x[0][k]+x[1][k])/2/T,z=(x[0][k]-x[1][k])/sqrt(2*T*p*(1-p));if(fabs(z)>worst)worst=fabs(z);}
 for(int k=0;k<=RACE_H;k++){double p=(y[0][k]+y[1][k])/2/T;if(p*T>50){double z=(y[0][k]-y[1][k])/sqrt(2*T*p*(1-p));if(fabs(z)>worst)worst=fabs(z);}}
 double kept=(double)T/tried;printf("promised deals: worst of all shares differs by %.1f standard errors; %.4f of even deals with a last I keep it, %.4f worked out\n",worst,kept,keeps[RACE_H][PROMISE][0]);
 assert(worst<5&&fabs(kept-keeps[RACE_H][PROMISE][0])<.003);
}
