/* How much a piece's odds move as the level goes up by .01, and whether the solver has settled: pursecheck KIND TABLE DEALS STEP FILES...     every DEALS'th deal of src/luckendless.c's KEEP files at levels -20 to 20 in steps of STEP, with 1, 3, 10, 50 and 200
   pieces' worth saved. The largest move by level. PER=14.5: worths over that. RACE=1: src/luckrace.c's files and luckrace.h's table. LEVEL=FILE: only with what was saved at that deal, in pieces' worth.   gcc -O3 -march=native -ffast-math -fopenmp -Isrc tools/pursecheck.c -lm */
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "luckrace.h"
int main(int c,char**v){
 static Purse t;static RacePurse r;double per=getenv("PER")?atof(getenv("PER")):1;int race=getenv("RACE")!=0;if(race)racePurseRead(&r,v[2]);else purseRead(&t,v[2]);int kind=atoi(v[1]),every=atoi(v[3]);double step=atof(v[4]);static const double saved[5]={1,3,10,50,200};long n=0;float*all=0;double*own=0;
 for(int a=5;a<c;a++){char*e=strchr(v[a],'=');double at=e?atof(v[a])*.0425:0;FILE*f=fopen(e?e+1:v[a],"rb");float r[27];long k=0;assert(f);while(fread(r,4,27,f)==27)if(k++%every==0){all=realloc(all,(n+1)*28);own=realloc(own,(n+1)*8);own[n]=e?r[2]/(at*at):-1;memcpy(all+7*n++,r+5+7*kind,28);}fclose(f);}
 int L=2*(int)(20/step+.5);static double top[40],over[40];static long many[40];
 #pragma omp parallel for schedule(dynamic,16) reduction(max:top[:40]) reduction(+:many[:40])
 for(long k=0;k<n;k++)for(int j=0;j<(own[k]<0?5:1);j++){double have=own[k]<0?saved[j]:own[k],w[7],x[7],p[7],q[7];for(int i=0;i<7;i++)w[i]=all[7*k+i]/per;
  for(int l=0;l<=L;l++){double level=-20+l*step,far=0;if(fabs(level)<step/2)level=0;double S=have*.0425*.0425*level*level;if(race)racePurseDeal(&r,w,S,level,x);else purseDeal(&t,w,S,level,x);purseOdds(x,p);if(l)for(int i=0;i<7;i++)far=fmax(far,fabs(p[i]-q[i]));memcpy(q,p,sizeof p);int b=(l?l-1:0)*step;top[b]=fmax(top[b],far);many[b]+=far>.05;}}
 printf("%ld deals\nlevel,largest move,moves over .05\n",n);for(int b=0;b<40;b++)printf("%d to %d,%.4f,%ld\n",b-20,b-19,top[b],many[b]);}
