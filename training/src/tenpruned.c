/* What does the search's pruner throw away on boards with a roofed hole beside the well, and just before one? (PLAN.md, "the slide under a roof")
     tenpruned MODEL MOST < SPOTS     at most MOST boards of src/tenroofs.c's SPOTS or BEFORE. Built and set as src/tentime.c, with its PRUNE.
   A line a board and piece: game,landing,left,chance (the network's),piece,best (its best landing's value, all landings),kept (the best that the pruner keeps),kind (of the best landing: 1 makes a roof, 2 fills the hole under one, 0 else),kinds (the best landing of
   that kind over the best of all, 0 if there's none: of kind 2 if the board has a roof, else kind 1),kindkept (1 if the pruner keeps that one) */
#define ONLYVAL 1
#include "eval.c"
#include "goalsearch.h"
typedef struct{int32_t pos,landing,n;Board b;}Spot;
static int roofGap(const Board*b,int*gap){int roof=0;*gap=0;for(int e=0;e<2;e++){int k=0,top=-1;for(int y=0;y<20;y++)if(b->rows[y]==(e?0x0FF:0x3FC)){if(top<0)top=y;k++;}if(k>*gap)*gap=k;if(k>1)for(int y=0;y<top;y++)if(b->rows[y]&(e?0x100:2))roof=1;}return roof;}
int main(int argc,char**argv){
 assert(argc==3);char*f[3]={0,0,argv[1]};setup(3,f);tenSetup();searchSetup();static Spot s;puts("game,landing,left,chance,piece,best,kept,kind,kinds,kindkept");
 for(int most=atoi(argv[2]);most--&&fread(&s,sizeof s,1,stdin)==1;){
  Favour z;favours(&s.b,s.n,&z);int gap,roof=roofGap(&s.b,&gap);float all=value(s.b,s.n)/TENPAY;
  for(int q=0;q<7;q++){static Board a[MAXC],c[MAXC];int m=choices(&s.b,q,a),at=-1,kind=0,special=-1;float top=0,high=0,kept=0;massReplies=.95;int k=candidates(&s.b,q,&z,c);
   for(int j=0;j<m;j++){float v=value(a[j],s.n-1);int g,r=roofGap(a+j,&g),is=roof?(q==0&&g<gap&&a[j].tetrises==s.b.tetrises?2:0):r?1:0;if(v>top)top=v,at=j,kind=is;if(is&&v>high)high=v,special=j;}
   if(at<0||top<=0)continue;int here=0;for(int j=0;j<k;j++){float v=value(c[j],s.n-1);if(v>kept)kept=v;here|=special>=0&&!memcmp(c[j].rows,a[special].rows,sizeof c->rows);}
   printf("%d,%d,%d,%.5g,%d,%.5g,%.5g,%d,%.4f,%d\n",s.pos,s.landing,s.n,all,q,top/TENPAY,kept/TENPAY,kind,high/top,here);}
 }
}
