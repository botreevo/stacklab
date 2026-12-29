/* What a player's search makes of landings that were played on by src/tenlost.c (PLAN.md, "What lessons would teach what a deep search doesn't already see?")
     tenleft BANK LIST SETTINGS MODEL     built as src/tentime.c. LIST: board,landing a line, in the bank's order. Looks: 13 to 25 to come by top12-85, over that by g9.6-3.2-80
   A line each: board,to_come,landing, then plain chances: by the network alone, and by the first, second and third round of the search, each at every landing given. */
#define main tentimeMain
#include "tentime.c"
#undef main
int main(int argc,char**argv){
 assert(argc==5);char*mine[3]={0,0,argv[4]};setup(3,mine);tenSetup();searchSetup();tenDepth=10;countUpTo(16,20000);lastDeep=1;if(getenv("BELIEVE"))believeSetup(atof(getenv("BELIEVE")));held=calloc(1<<HeldBits,sizeof*held);settingsOf(argv[3]);
 const Set*late=0,*early=0;for(int i=0;i<sets;i++){if(!strcmp(set[i].name,"top12-85"))late=set+i;if(!strcmp(set[i].name,"g9.6-3.2-80"))early=set+i;}assert(late&&early);
 FILE*f=fopen(argv[1],"rb"),*g=fopen(argv[2],"r");assert(f&&g);Taken t;int k,j;
 while(fscanf(g,"%d,%d",&k,&j)==2){assert(!fseek(f,k*(long)sizeof t,SEEK_SET)&&fread(&t,sizeof t,1,f)==1&&t.h>12);memcpy(shape,(t.h<26?late:early)->s,sizeof shape);Board a[MAXC];int m=choices(&t.b,t.p,a);assert(j<m);
  printf("%d,%d,%d,%.6g",k,t.h,j,value(a[j],t.h-1)/TENPAY);for(int d=0;d<3;d++)printf(",%.6g",lookOn(a+j,t.h-1,d+1,shape+d)/TENPAY);puts("");fflush(stdout);}
 return 0;}
