/* What each piece is worth to an endless network, as a library, for a dealer that judges by another network than the one that plays. Builds as src/endlessapp.c (tools/endlessapp.sh) with -shared -fPIC.
   judgeSet(network, price, third output) copies them in; judgeWorth(rows, columns, w) gives src/luckendless.c's WORTH=look for the seven pieces: over its landings, the most of the Tetris it makes plus the
   third output, never under 0, on the side the network likes better. The network comes as it lies in memory, so the shapes have to be the same. */
#define main endlessMain
#include "endlessapp.c"
#undef main
#define OUT __attribute__((visibility("default")))
OUT long judgeSize(void){return sizeof(Net);}
OUT void judgeSet(const void*net,double cost,const float*third){static int begun;if(!begun){begun=1;initTables();initBasis();}memcpy(&s.target,net,sizeof(Net));build(&s.target,&slow);setPrice(cost);memcpy(head,third,(D+1)*sizeof(float));}
static double judgeSeen(const Board*b,double*look){Cache c;float q,l;double v=valueOf(b,&q,&l,&c);*look=ofF(&c);return v;}
OUT void judgeWorth(const uint16_t*rows,const uint32_t*cols,double*w){
 Board b={0},c[MAXC];memcpy(b.rows,rows,sizeof b.rows);memcpy(b.cols,cols,sizeof b.cols);b.horizon=1;
 for(int p=0;p<7;p++){int n=choices(&b,p,c);w[p]=0;for(int i=0;i<n;i++){double a=0,o;if(!c[i].finished){Board m=flipped(c[i]);if(judgeSeen(&m,&o)>judgeSeen(c+i,&a))a=o;}a+=c[i].score>0;if(a>w[p])w[p]=a;}}}
