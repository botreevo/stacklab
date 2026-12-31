// The gradient of a close-call lesson (src/pairlesson.h) against what the loss does when a weight moves. usage: pairlesson MODEL PAIRS PRICE (results/close/timing-lessons.csv will do for PAIRS). Build it with the flags of tools/endlessapp.sh, -DSWIFT=0
#define CHECKING
#include "../src/selfprice.c"
static double lossOf(const CallPair *x){ // written apart from teachPair
 Board a[2][7];double v[2],r[2];for(int k=0;k<2;k++){double q=replies7(x->b+k,a[k]),die=0;for(int p=0;p<7;p++){if(a[k][p].finished){die++;continue;}Cache c;a[k][p].horizon=1;q+=forward(&a[k][p],&s.net,&online,&c);die+=exp(logit(&s.net,&c));}v[k]=1.2*x->now[k]+DISCOUNT*q/7;r[k]=log(die);}
 double e=v[0]-v[1]-1.2*x->gap,d=r[0]-r[1]-x->risk;return .5*callWeight*x->sure*e*e+(x->riskSure>0?.5*callRisk*x->riskSure*d*d:0);
}
int main(int argc,char **argv){
 assert(argc==4);init(1);char from[300];snprintf(from,sizeof from,"both:%s",argv[1]);begin(from);setPrice(atof(argv[3]));refresh();openPairs(argv[2]);callRisk=1;
 Net g={0};Table dt={0};int n=callCount<40?callCount:40;for(int i=0;i<n;i++)teachPair(callPairs+i*(callCount/n),&g,&dt);kernelGradient(&g,&dt);
 int all=sizeof(Net)/sizeof(float),bad=0,seen=0;float *w=(float*)&s.net,*d=(float*)&g;double top=0;for(int i=0;i<all;i++)top=fmax(top,fabs(d[i]));
 Pieces r={7};while(seen<60){int i=uniform(&r)*all;if(fabs(d[i])<top*.02)continue;seen++;float was=w[i],h=.0003;double l[2];
  for(int k=0;k<2;k++){w[i]=was+(k?-h:h);build(&s.net,&online);l[k]=0;for(int j=0;j<n;j++)l[k]+=lossOf(callPairs+j*(callCount/n));}w[i]=was;double num=(l[0]-l[1])/(2*h);
  if(fabs(num-d[i])>.05*fabs(d[i])+.003*top){bad++;printf("weight %d: %g by the lesson, %g by moving it\n",i,d[i],num);}}
 printf("%d weights checked, %d off\n",seen,bad);return bad>3;
}
