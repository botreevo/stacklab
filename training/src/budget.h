/* Kind and unkind pieces on a budget. A modifier moves the seven pieces' odds, for the player if the budget is positive and
   against if it's negative, as far as the budget allows. The budget is fresh for each piece: what's not spent is lost.

   What it may do is a rule, chosen by name (BUDGET_RULE in the environment):
     rarer  a piece's odds are in proportion to 1/x. Each x is 1 in ordinary play, and the modifier may raise them by
            |budget| in all, so the budget makes pieces rarer. Useful budgets run from about 1 to 100
     sum    the odds are a softmax over seven inputs, all 1 in ordinary play, which the modifier may raise by |budget| in
            all. The best it can do is put everything on one piece, for odds of e^B / (e^B + 6): 31% at 1, 77% at 3
     even   the odds may be |budget| away from even, as the information in nats (Kullback-Leibler). The best it can do
            is odds in proportion to exp(k x worth). log 7 = 1.95 always deals one piece
     share  the odds are in proportion to the worths, which are above 0. This is how luck is dealt: the budget is then the
            luck z, and the judge (judgeluck.c) has already allowed for it in the worths
   A rule takes the budget and what each piece is worth to the player, and gives the odds that are best under it. None
   depends on the scale of the worths, and only share on where their 0 is. */
#pragma once
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef void Rule(double budget,const double *worth,double *odds);
static int bestPiece(double budget,const double *worth){int k=0;for(int i=1;i<7;i++)if(budget>0?worth[i]>worth[k]:worth[i]<worth[k])k=i;return k;}
/* The least sum of (worth - level) / x with the xs of the pieces below the level raised by the budget: x = max(1, c root(level
   - worth)), and c spends it all. The level is right when it's what a piece is then worth on average. Taking that average as
   the next level can only raise it, and converges fast. */
static void ruleRarer(double budget,const double *worth,double *odds){
 double v[7],top=-INFINITY,low=INFINITY,level=0;
 for(int i=0;i<7;i++){v[i]=budget>0?worth[i]:-worth[i];top=fmax(top,v[i]);low=fmin(low,v[i]);}
 if(!(top>low)){for(int i=0;i<7;i++)odds[i]=1/7.;return;}
 for(int i=0;i<7;i++)level+=(v[i]=(v[i]-low)/(top-low))/7;
 for(int round=0;round<100;round++){
  double root[7],sum=0,c=0;int n=0;for(int i=0;i<7;i++)root[i]=v[i]<level?sqrt(level-v[i]):0;
  char used[7]={0};for(;;){ // take in the pieces furthest below for as long as their x comes out above 1
   int k=-1;for(int i=0;i<7;i++)if(!used[i]&&root[i]>0&&(k<0||root[i]>root[k]))k=i;
   if(k<0)break;double next=(fabs(budget)+n+1)/(sum+root[k]);if(next*root[k]<=1)break;
   used[k]=1;sum+=root[k];n++;c=next;
  }
  double all=0,mean=0;for(int i=0;i<7;i++){all+=odds[i]=1/(used[i]?c*root[i]:1);mean+=odds[i]*v[i];}
  for(int i=0;i<7;i++)odds[i]/=all;mean/=all;
  if(fabs(mean-level)<1e-12)break;level=mean;
 }
}
static void ruleSum(double budget,const double *worth,double *odds){
 double e=exp(fabs(budget));int k=bestPiece(budget,worth);for(int i=0;i<7;i++)odds[i]=(i==k?e:1)/(e+6);
}
static double leaned(double k,const double *x,double *odds){ // odds in proportion to exp(kx), x at most 0, and their distance from even
 double sum=0,far=0;for(int i=0;i<7;i++)sum+=odds[i]=exp(k*x[i]);
 for(int i=0;i<7;i++){odds[i]/=sum;if(odds[i]>0)far+=odds[i]*log(7*odds[i]);}return far;
}
static void ruleEven(double budget,const double *worth,double *odds){
 int best=bestPiece(budget,worth);double x[7],range=0,most=fabs(budget);
 for(int i=0;i<7;i++){x[i]=-fabs(worth[i]-worth[best]);range=fmax(range,-x[i]);}
 if(!range){for(int i=0;i<7;i++)odds[i]=1/7.;return;}
 for(int i=0;i<7;i++)x[i]/=range;
 double low=0,high=1;while(high<1e6&&leaned(high,x,odds)<most)high*=4;
 for(int i=0;i<40&&high<1e6;i++){double k=(low+high)/2;if(leaned(k,x,odds)<most)low=k;else high=k;}
 leaned(high<1e6?low:1e6,x,odds);
}
static void ruleShare(double budget,const double *worth,double *odds){(void)budget;double sum=0;for(int i=0;i<7;i++){assert(worth[i]>=0);sum+=worth[i];}for(int i=0;i<7;i++)odds[i]=sum>0?worth[i]/sum:1/7.;}
static const struct {const char *name;Rule *rule;} RULES[]={{"rarer",ruleRarer},{"sum",ruleSum},{"even",ruleEven},{"share",ruleShare}};
static Rule *ruleOf(const char *name){for(unsigned i=0;i<sizeof RULES/sizeof *RULES;i++)if(name&&!strcmp(name,RULES[i].name))return RULES[i].rule;fprintf(stderr,"BUDGET_RULE is rarer, sum, even or share\n");exit(2);}
static void budgetOdds(Rule *rule,double budget,const double *worth,double *odds){
 if(budget)rule(budget,worth,odds);else for(int i=0;i<7;i++)odds[i]=1/7.;
}
/* A network is told a budget on the scale of log(1 + |budget|), by four inputs for each sign. All are 0 at 0, so a network whose
   weights for them are 0 plays as before at every budget, and what it does at 0 never depends on them. */
enum {Lean=8};
#ifndef BUDGET_MAX // the largest budget trained on
#define BUDGET_MAX 30.
#endif
static double budgetScale(double budget){return copysign(log1p(fabs(budget))/log1p(BUDGET_MAX),budget);} // -1 to 1
static double budgetAt(double scale){return copysign(expm1(fabs(scale)*log1p(BUDGET_MAX)),scale);}
static void budgetInputs(double budget,float *x){
 double t=fabs(budgetScale(budget));memset(x,0,Lean*sizeof *x);
 x+=budget<0?4:0;for(int i=0;i<4;i++)x[i]=fmax(0,t-i/4.);
}
