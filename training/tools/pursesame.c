/* Does the C give the examples' x's? pursesame endless|race TABLE EXAMPLES.csv     prints the furthest any x or cost is off.  gcc -O2 -Isrc tools/pursesame.c -lm */
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "luckrace.h"
int main(int c,char**v){static Purse t;static RacePurse r;int race=v[1][0]=='r';if(race)racePurseRead(&r,v[2]);else purseRead(&t,v[2]);FILE*f=fopen(v[3],"r");char l[2000];assert(fgets(l,2000,f));int n=0;double far=0;
 while(fgets(l,2000,f)){double a[24],x[7];int i=0;for(char*q=strtok(l,",");q;q=strtok(0,","))a[i++]=atof(q);assert(i==24);double m=race?racePurseDeal(&r,a+2,a[1],a[0],x):purseDeal(&t,a+2,a[1],a[0],x);far=fmax(far,fabs(m-a[23]));for(i=0;i<7;i++)far=fmax(far,fabs(x[i]-a[9+i]));n++;}
 printf("%d deals, off by at most %.2g\n",n,far);}
