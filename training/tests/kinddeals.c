// KINDDEALS in src/zen.c: the mean kept for the targets is expected()'s, and draws weighted by even odds over the odds dealt average what even deals do. Run from training/, with TEN_TABLE, built as in PLAN.md
#include "zen.c"
int main(void){init(5);FILE*f=fopen("models/hundred/ten-18000-avg1000.bin","rb");assert(f&&fread(&s.net,sizeof(Net),1,f)==1);s.target=s.net;build(&s.net,&online);build(&s.target,&slow);tenSetup();
 double worst=0,sumr=0,sumr1=0;long n=0;
 for(int t=0;t<60;t++){collect();for(int i=0;i<N;i++){Board b=buf[i].b;float p,m=expected(b,&p,0)*1000/TENPAY;if(m>0){double d=fabs(m/kindMean[i]-1);if(d>worst)worst=d;n++;sumr+=kindRatio[i];sumr1+=1;}}}
 // one board, many draws: mean of ratio*log-ish function must be the plain mean
 Board b=buf[500].b;double want=0,got=0,r=0;for(int q=0;q<7;q++){Board a=move(b,q,b.horizon-1);want+=(a.finished?0:maxHeight(&a)+q)/7.;}
 int P[3]={0,1,2};float pw[3]={0,.5,1};for(int k=0;k<3;k++){got=r=0;kindPower[0]=pw[k];int M=30000;for(int i=0;i<M;i++){Board seven=kindMove(0,0,&b);int q=-1;for(int c=0;c<7;c++){Board a=move(b,c,b.horizon-1);if(!memcmp(a.rows,seven.rows,sizeof a.rows)){q=c;break;}}got+=kindRatio[0]*(seven.finished?0:maxHeight(&seven)+q)/M;r+=kindRatio[0]/M;}
  printf("power %.1f: even mean %.4f, weighted draws %.4f, mean ratio %.4f\n",pw[k],want,got,r);}
 printf("%ld boards, largest relative gap of means %.2g, mean ratio %.4f\n",n,worst,sumr/sumr1);}
