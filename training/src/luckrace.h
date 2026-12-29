/* NOT THE RULE TAKEN: the endless game's table does as well in a race and has no jumps (RESULTS.md, "One luck table for the endless game and the race").
   luckpurse.h's budget for a race, where push that's left at the end is worth nothing. A piece's worth is less the pieces still needed after it, w: 0 if it ends the race, else at least 1. With s pieces' worth of push saved the race takes  V = u(w) - level x g(w, s)  more (nothing if w is 0), u and g two small
   tables for each level made by tools/luckrace.c. Straight lines between levels; smooth curves that never overshoot (Fritsch and Carlson) over w, then over s, going on straight past the last. A deal is luckpurse.h's with V for the worth, and its slope for the price, averaged over the odds. */
#pragma once
#include "luckpurse.h"
typedef struct{int nl,nw,ns;double l[PL],w[PS],s[PS],u[PL][PS],g[PL][PS][PS];}RacePurse;
static void racePurseRead(RacePurse*t,const char*file){FILE*f=fopen(file,"r");assert(f&&fscanf(f,"%d%d%d",&t->nl,&t->nw,&t->ns)==3&&t->nl<=PL&&t->nw<=PS&&t->ns<=PS);
 #define ALL(N,X) for(int j=0;j<N;j++)assert(fscanf(f,"%lf",X+j)==1);
 ALL(t->nl,t->l)ALL(t->nw,t->w)ALL(t->ns,t->s)for(int a=0;a<t->nl;a++){ALL(t->nw,t->u[a])for(int i=0;i<t->nw;i++)ALL(t->ns,t->g[a][i])for(int i=0;i<t->nw;i++){t->u[a][i]/=1e3;for(int j=0;j<t->ns;j++)t->g[a][i][j]/=1e3;}}fclose(f);}
typedef struct{int n;const double*s;double u[7],y[7][PS],d[7][PS];}RaceCurves; // for each piece less what the race still takes, by what's saved, over |level|
static void raceCurves(const RacePurse*t,const double*w,double level,RaceCurves*c){
 int a=0;while(a<t->nl-2&&level>t->l[a+1])a++;double f=fmax(0,fmin(1,(level-t->l[a])/(t->l[a+1]-t->l[a]))),y[PS],d[PS],sl,size=fabs(level),sign=level<0?-1:1;c->n=t->ns;c->s=t->s;
 for(int i=0;i<t->nw;i++)y[i]=(1-f)*t->u[a][i]+f*t->u[a+1][i];purseSlopes(t->w,y,t->nw,d);for(int i=0;i<7;i++)c->u[i]=-w[i]<.5?0:-sign*purseAt(t->w,y,d,t->nw,fmax(1,-w[i]),&sl);
 for(int j=0;j<t->ns;j++){for(int i=0;i<t->nw;i++)y[i]=(1-f)*t->g[a][i][j]+f*t->g[a+1][i][j];purseSlopes(t->w,y,t->nw,d);for(int i=0;i<7;i++)c->y[i][j]=-w[i]<.5?0:size*purseAt(t->w,y,d,t->nw,fmax(1,-w[i]),&sl);}
 for(int i=0;i<7;i++)purseSlopes(t->s,c->y[i],t->ns,c->d[i]);}
static double raceSolve(const RaceCurves*q,double S,double level,double*x){ // most of sum p (u + y(saved after)): both already turned so that more is better
 double c=.0425*.0425*level*level,m=0,p[7];memset(x,0,7*sizeof*x);if(!(S>1e-15)||!level)return 0;
 for(int n=0;n<60;n++){double e=0,rate=0,mean=0,g=0,z[7],v[7],k=4./(8+n);purseOdds(x,p);for(int i=0;i<7;i++){double sl;v[i]=q->u[i]+purseAt(q->s,q->y[i],q->d[i],q->n,(S-m)/c,&sl);e+=p[i]*v[i];rate+=p[i]*sl/c;}rate=fmax(rate,1e-12);
  for(int i=0;i<7;i++)mean+=(z[i]=fmax(-12,fmin(12,7*p[i]*(v[i]-e)/(2*rate))))/7;for(int i=0;i<7;i++)x[i]+=k*(z[i]-mean-x[i]),g+=x[i]*x[i]/7;if(g>S){double r=sqrt(S/g);for(int i=0;i<7;i++)x[i]*=r;g=S;}m=g;}
 return m;}
static double racePurseDeal(const RacePurse*t,const double*w,double S,double level,double*x){RaceCurves c;raceCurves(t,w,level,&c);return raceSolve(&c,S,level,x);}
