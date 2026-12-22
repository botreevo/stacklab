/* The modifier's parts: each rule's odds are the best its budget allows; the budget's inputs change nothing until a network
   learns to use them, and never at 0; training with every budget 0 is ordinary training, bit for bit; the modifier's
   gradients are right; and pieces are dealt by its odds.   test-budget MODEL */
#define TESTING
#include "../src/both.c"
static double missed;
static double expected(const double *v,const double *p){double x=0;for(int i=0;i<7;i++)x+=v[i]*p[i];return x;}
// No way of spending found by many small random changes does better than the rule's.
static double climb(int kind,double budget,const double *v,Pieces *luck){
 double x[7]={0},best=-INFINITY,sign=budget>0?1:-1,B=fabs(budget);
 for(int i=0;i<7;i++)x[i]=B/7;
 for(int n=0;n<200000;n++){
  double y[7],p[7],sum=0;memcpy(y,x,sizeof y);int i=uniform(luck)*7,j=uniform(luck)*7;double d=fmin(y[i],B*uniform(luck)*pow(10,-4*uniform(luck)));y[i]-=d;y[j]+=d;
  for(int k=0;k<7;k++)sum+=p[k]=kind?exp(y[k]):1/(1+y[k]);
  for(int k=0;k<7;k++)p[k]/=sum;
  double e=sign*expected(v,p);if(e>=best){best=e;memcpy(x,y,sizeof x);}
 }
 return sign*best;
}
static void rules(void){
 const double v[7]={1,.8,.7,.5,.4,.2,0};const int at3[7]={18,18,18,17,12,9,7},at100[7]={71,9,6,4,4,3,3};double p[7],q[7];
 ruleRarer(3,v,p);for(int i=0;i<7;i++)assert(lround(100*p[i])==at3[i]);
 ruleRarer(100,v,p);for(int i=0;i<7;i++)assert(lround(100*p[i])==at100[i]);
 Pieces luck={5};double worst=0;
 for(int t=0;t<24;t++){
  double w[7],m[7],B=(t&1?1:-1)*pow(10,2*uniform(&luck));for(int i=0;i<7;i++){w[i]=pow(uniform(&luck),1+t%3);m[i]=w[i]*1e-4-7;}
  if(t%6==5)w[2]=w[4],m[2]=m[4];
  ruleRarer(B,w,p);double e=expected(w,p),c=climb(0,B,w,&luck);worst=fmax(worst,(c-e)*(B>0?1:-1));missed=fmax(missed,(e-c)*(B>0?1:-1));
  ruleRarer(B,m,q);for(int i=0;i<7;i++)assert(fabs(p[i]-q[i])<1e-6);
  double S=B/25;ruleSum(S,w,p);e=expected(w,p);c=climb(1,S,w,&luck);worst=fmax(worst,(c-e)*(B>0?1:-1));
  S=copysign(fmin(1.9,fabs(B)/50),B);ruleEven(S,w,p);double far=0,all=0;for(int i=0;i<7;i++){all+=p[i];if(p[i]>0)far+=p[i]*log(7*p[i]);}
  assert(fabs(all-1)<1e-9&&fabs(far-fabs(S))<1e-6&&(expected(w,p)>expected(w,(double[]){1/7.,1/7.,1/7.,1/7.,1/7.,1/7.,1/7.}))==(B>0));
 }
 assert(worst<1e-6&&missed<1e-4);printf("rules: a search finds nothing better, and comes within %.1g\n",missed);
 for(unsigned r=0;r<sizeof RULES/sizeof *RULES;r++){if(RULES[r].rule==ruleShare)continue;double same[7]={2,2,2,2,2,2,2};budgetOdds(RULES[r].rule,0,v,p);for(int i=0;i<7;i++)assert(p[i]==1/7.);
  if(r!=1){budgetOdds(RULES[r].rule,-5,same,p);for(int i=0;i<7;i++)assert(fabs(p[i]-1/7.)<1e-12);}}
}
static void boards(Board *b,int n){Pieces p={7};Board x={0};for(int i=0;i<n;i++){Board c[MAXC];int k=choices(&x,nextPiece(&p),c);x=c[(int)(uniform(&p)*k)];if(x.finished)x=(Board){0};b[i]=x;b[i].horizon=1;b[i].finished=0;}}
static void inputs(void){
 static Board b[300];static float was[300][2];Pieces p={9};boards(b,300);double most=0,differ=0;
 for(int i=0;i<300;i++){Cache c;was[i][0]=forward(b+i,&s.target,&slow,&c);was[i][1]=logit(&s.target,&c);}
 for(int g=0;g<BUDGETS+2;g++)for(int i=0;i<300;i++){Cache c;b[i].budget=g;assert(forward(b+i,&s.target,&slow,&c)==was[i][0]&&logit(&s.target,&c)==was[i][1]);}
 Net keep=s.target;for(int j=0;j<Lean;j++)for(unsigned k=0;k<sizeof s.net.dense[0]/4;k++)s.target.dense[F-Lean+j][k]+=.3*(uniform(&p)-.5);
 build(&s.target,&slow);
 for(int g=0;g<BUDGETS+2;g++)for(int i=0;i<300;i++){
  Cache c;b[i].budget=g;float v=forward(b+i,&s.target,&slow,&c),l=logit(&s.target,&c);if(!budgetOf[g])assert(v==was[i][0]&&l==was[i][1]);else differ=fmax(differ,fabs(v-was[i][0]));
  Base base;Cache z;float r;b[i].finished=0;ready(b+i,&s.target,&slow,&base,&z);float q=bothAt(&base,b+i,&s.target,&slow,&r);most=fmax(most,fmax(fabs(q-v),fabs(r-fminf(l,0))));
 }
 assert(most<1e-3&&differ>1e-2);printf("inputs: the same play at every budget to begin with and at 0 always; fast and full agree within %.1g\n",most);
 s.target=keep;build(&s.target,&slow);
}
static void gradients(void){
 modInit(3,-5);static Board b[40];boards(b,40);Pieces p={11};
 for(int i=0;i<ModHid;i++)for(int k=0;k<14;k++)mod.net.out[i][k]+=.3*(uniform(&p)-.5);
 double worst=0;
 for(int t=0;t<400;t++){
  Board *x=b+t%40;x->budget=2+t%BUDGETS;float d[14];for(int k=0;k<14;k++)d[k]=uniform(&p)-.5;
  static Modifier g;memset(&g,0,sizeof g);ModCache c;modForward(&mod.net,x,leaning[x->budget],&c);modBack(&mod.net,&c,d,&g);
  int i;do i=uniform(&p)*sizeof g/4;while(((float*)&g)[i]==0);float *w=(float*)&mod.net+i,was=*w;double side[2];
  for(int k=0;k<2;k++){*w=was+(k?.002:-.002);modForward(&mod.net,x,leaning[x->budget],&c);side[k]=0;for(int j=0;j<14;j++)side[k]+=d[j]*c.y[j];}*w=was;
  double seen=(side[1]-side[0])/.004,said=((float*)&g)[i],off=fabs(seen-said)/(fabs(seen)+fabs(said)+.03);if(off>.05)worst+=1; // a unit may cross its kink
 }
 assert(worst<8);printf("modifier: gradients agree at %g of 400 weights\n",400-worst);
}
static void begin(const char *model,int seed){
 cursor=0;memset(live,0,sizeof live);memset(&s,0,sizeof s);memset(spoil,0,sizeof spoil);init(seed);chance.state=seed^0x91e10da5u;readNet(model,&s.net);s.target=s.net;build(&s.net,&online);build(&s.target,&slow);
}
static void training(const char *model){
 static Net plain;static Board end[Streams];meanRisk=1;
 for(int way=0;way<3;way++){ // without a modifier, with one that has nothing to spend, and with one that has
  begin(model,4);modLearns=way>0;updatesDone=0;setenv("BUDGET_RULE","rarer",1);setenv("BUDGET_ZERO",way==2?".5":"1",1);
  if(way)openBudget(4);else{rule=ruleRarer;budgetZero=1;budgetLuck.state=1;}
  for(int r=0;r<(way?3:3);r++){collectBoth();if(way==2)break;learnBoth();}
  if(!way){plain=s.net;memcpy(end,live,sizeof end);}
  if(way==1){assert(!memcmp(&plain,&s.net,sizeof plain)&&!memcmp(end,live,sizeof end));puts("training: every budget 0 is ordinary training, bit for bit");}
 }
 budgetOnly=1;begin(model,4);openBudget(4);{Net was=s.net,wasSlow=s.target;collectBoth();learnBoth();Net now=s.net,nowSlow=s.target;size_t size=Lean*sizeof was.dense[0];
  assert(memcmp(now.dense[F-Lean],was.dense[F-Lean],size));memcpy(now.dense[F-Lean],was.dense[F-Lean],size);memcpy(nowSlow.dense[F-Lean],wasSlow.dense[F-Lean],size);
  assert(!memcmp(&now,&was,sizeof now)&&!memcmp(&nowSlow,&wasSlow,sizeof now));puts("training: with BUDGET_ONLY nothing but the budget's weights moves");}
 budgetOnly=0;
 // The mix of budgets, what is dealt, and the player's own step after a pass of learning.
 long none=0,n=0;double seen[2]={0},even=0;Pieces p={1};(void)p;
 for(int j=0;j<20000;j++){int g=budgetDraw();none+=!g;n++;even+=g?budgetScale(budgetOf[g]):0;}
 assert(fabs(none/(double)n-.5)<.02&&fabs(even/n)<.02);
 // Two modifiers that know one thing: the I piece is good. Its share of the pieces must follow the rule's odds.
 memset(&mod,0,sizeof mod);mod.target.out[ModHid][0]=1;Board b={0};b.horizon=1;
 for(int k=0;k<2;k++){budgetTo(k?-3:3);b.budget=1;double q[7];modOdds(&b,q);seen[k]=q[0];}
 assert(fabs(seen[0]-.2)<.001&&fabs(seen[1]-.04)<.001);
 double q[7];int count=0;modOdds(&b,q);for(int i=0;i<7;i++)q[i]*=7;for(int i=0;i<200000;i++)count+=!dealAt(q);assert(fabs(count/2e5-.04)<.002);
 // Its targets, worked out the long way, with a modifier of random weights.
 begin(model,6);modInit(6,-4);Pieces z={13};for(int i=0;i<=ModHid;i++)for(int k=0;k<14;k++)mod.target.out[i][k]+=.3*(uniform(&z)-.5);
 budgetZero=.3;modLearns=1;for(int j=0;j<Streams;j++)live[j].budget=budgetDraw();
 double worst=0;int fatal=0,held=0;for(int r=0;r<30;r++){collectBoth();for(int i=0;i<N;i+=9){
  Board *x=&lesson[i].b;Base base;Cache c;Board a;ready(x,&s.target,&slow,&base,&c);
  for(int k=0;k<7;k++){
   pick(x,k,&s.target,&slow,&base,&a);double pay=(a.score-x->score)/1000.,l=0;held+=x->budget>0;
   if(a.finished)fatal++;else{
    ModCache m;modForward(&mod.target,&a,leaning[x->budget],&m);double w[7],o[7],y=0;l=0;
    for(int q=0;q<7;q++){if(m.y[7+q]>0)m.y[7+q]=0;w[q]=1000*m.y[q]-price*exp(m.y[7+q]);}
    double B=budgetOf[x->budget];if(B)ruleRarer(B,w,o);else for(int q=0;q<7;q++)o[q]=1/7.;
    for(int q=0;q<7;q++){y+=o[q]*m.y[q];l+=o[q]*exp(m.y[7+q]);}
    pay+=DISCOUNT*y;l=log(DISCOUNT*l);
   }
   worst=fmax(worst,fmax(fabs(pay-lesson[i].y[k]),fabs(l-lesson[i].y[7+k])));
  }}}
 assert(worst<1e-4&&held);printf("modifier: targets match direct ones within %.1g, %d of them deaths\n",worst,fatal);
 printf("dealing: an I piece known to be good comes %.0f%% of the time at +3 and %.0f%% at -3\n",100*seen[0],100*seen[1]);
}
int main(int argc,char **argv){
 assert(argc==2);init(1);setPrice(1200*300.);rules();readNet(argv[1],&s.net);s.target=s.net;build(&s.net,&online);build(&s.target,&slow);
 inputs();gradients();training(argv[1]);
}
