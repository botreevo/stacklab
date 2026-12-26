/* One network's plain chance of each board, no search: tenvalue MODEL < boards as src/tenroofs.c writes them (SPOTS, BEFORE, ANY). A line a board: game,left,chance. Built for the network's family. */
#define ONLYVAL 1
#include "eval.c"
typedef struct{int32_t pos,landing,n;Board b;}Spot;
int main(int argc,char**argv){assert(argc==2);char*f[3]={0,0,argv[1]};setup(3,f);tenSetup();static Spot s;puts("game,left,chance");while(fread(&s,sizeof s,1,stdin)==1)printf("%d,%d,%.6g\n",s.pos,s.n,value(s.b,s.n)/TENPAY);}
