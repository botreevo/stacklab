/* Close calls, played out for real, taught beside ordinary self-play (PLAN.md, "Close calls and unfamiliar boards").

   PAIRS=file in the environment of selfprice (one of tools/closelessons.py's): a line a pair,
        rows of one landing, rows of the other, Tetrises at once for each, how many more soon Tetrises came from the first (counted as the network counts, those at once in it),
        its error, and on high stacks how much likelier the first was to die (a difference of logs, discounted as the network's risk is) and its error, or 0,0 for no word on risk
   PAIR_EACH (1): pairs beside every 100 boards of self-play. PAIR_WEIGHT (1): what a well measured pair counts against one of those boards. RISK_WEIGHT (0): the same for its word on risk.

   A pair is taught through the search: a landing is worth the mean, over the seven next pieces, of what the network says after its best reply. So the 14 boards after those replies are
   corrected, half up and half down. The best replies are picked by the slow network, as in self-play. A pair whose error is large against Teachable counts for less. Ties are taught as what they measured.
   Without PAIRS nothing changes, to the last bit: which pairs come next is read off self-play's shuffling dice without throwing them. */
typedef struct {Board b[2];float now[2],gap,sure,risk,riskSure;} CallPair;
static CallPair *callPairs;static int callCount,callEach=1;static double callWeight=1,callRisk;static double callError,callErrors;
static const double Teachable=.05,TeachableRisk=.1;
static Board callBoard(const char *x){Board b={0};for(int i=0;i<20;i++){unsigned r;int ok=sscanf(x+3*i,"%3x",&r)==1;assert(ok);(void)ok;for(int j=0;j<10;j++)if(r>>(9-j)&1)flip(&b,i,j);}b.horizon=1;return b;}
static void openPairs(const char *path){
 FILE *f=fopen(path,"r");assert(f);char x[2][80];float n[2],g,e,r,re;int room=0;
 while(fscanf(f," %60[^,],%60[^,],%f,%f,%f,%f,%f,%f",x[0],x[1],n,n+1,&g,&e,&r,&re)==8){
  if(callCount==room)callPairs=realloc(callPairs,(room=room*2+1024)*sizeof *callPairs);
  callPairs[callCount++]=(CallPair){{callBoard(x[0]),callBoard(x[1])},{n[0],n[1]},g,Teachable*Teachable/(Teachable*Teachable+e*e),r,re>0?TeachableRisk*TeachableRisk/(TeachableRisk*TeachableRisk+re*re):0};
 }
 assert(feof(f)&&callCount);fclose(f);
 if(getenv("PAIR_EACH"))callEach=atoi(getenv("PAIR_EACH"));if(getenv("PAIR_WEIGHT"))callWeight=atof(getenv("PAIR_WEIGHT"));if(getenv("RISK_WEIGHT"))callRisk=atof(getenv("RISK_WEIGHT"));assert(callEach>0);
 fprintf(stderr,"%d pairs, %d beside every 100 boards, weight %g, risk %g\n",callCount,callEach,callWeight,callRisk);
}
// The seven boards after the best replies, and the points they bring. A reply that can't be made leaves the board finished
static double replies7(const Board *b,Board *after){
 Base base;Cache c;double points=0;ready(b,&s.target,&slow,&base,&c);for(int p=0;p<7;p++){pick(b,p,&s.target,&slow,&base,after+p);if(!after[p].finished)points+=(after[p].score-b->score)*.001;}return points;
}
// One pair's lesson, added to a batch's gradients. Its error in thousands of points, for the log
static double teachPair(const CallPair *x,Net *g,Table *dt){
 Board after[2][7];static __thread Cache c[2][7];double said[2],risk[2],r[2][7];
 for(int k=0;k<2;k++){
  double q=replies7(x->b+k,after[k]),die=0;
  for(int p=0;p<7;p++){r[k][p]=1;if(!after[k][p].finished){after[k][p].horizon=1;q+=forward(&after[k][p],&s.net,&online,c[k]+p);r[k][p]=exp(fmin(0,logit(&s.net,c[k]+p)));}die+=r[k][p];}
  said[k]=1.2*x->now[k]+DISCOUNT*q/7;risk[k]=die;
 }
 double e=said[0]-said[1]-1.2*x->gap,d=x->riskSure>0?log(risk[0]/risk[1])-x->risk:0;
 for(int k=0;k<2;k++)for(int p=0;p<7;p++)if(!after[k][p].finished){
  double way=k?-1:1;backBoth(c[k]+p,way*callWeight*x->sure*e*DISCOUNT/7,way*callRisk*x->riskSure*d*r[k][p]/risk[k],g,dt,&after[k][p]);
 }
 return e;
}
static const CallPair *nextPair(int k){return callPairs+mix64(shuffle.state*0x9E3779B97F4A7C15ull+k+1)%callCount;} // the k-th beside this batch
