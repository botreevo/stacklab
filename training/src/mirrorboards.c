// Flips prunedata records left to right, values included, to see whether a pruner fails on a network only because
// their wells are on opposite sides: gcc -O2 -Isrc src/mirrorboards.c -lm -o mirrorboards; ./mirrorboards < a.bin > b.bin
// Landings only one side can reach (kicks) have no value afterwards; prunescreen skips and counts them.
#include "board.h"
#include <time.h>
#include "pruner.h"
typedef struct {uint16_t rows[20],lines,left;_Float16 g[380];} Rec;
int main(void){initTables();indexLandings();int to[19],w[19];uint16_t sh[19][4]={0};
 // shape per slot, normalised to top-left
 for(int s=0;s<28;s++){int o=slotOf[s],t=9,m=0;for(int j=0;j<4;j++)if(CELLS[s*8+2*j]<t)t=CELLS[s*8+2*j];
  uint16_t q[4]={0};for(int j=0;j<4;j++){int c=CELLS[s*8+2*j+1]-leftOf[s];q[CELLS[s*8+2*j]-t]|=1<<c;if(c>m)m=c;}
  memcpy(sh[o],q,8);w[o]=m+1;}
 for(int o=0;o<19;o++){to[o]=-1;for(int p=0;p<19;p++){int ok=w[o]==w[p];for(int r=0;r<4;r++){int x=0;for(int c=0;c<w[o];c++)x|=(sh[o][r]>>c&1)<<(w[o]-1-c);ok&=x==sh[p][r];}if(ok){if(to[o]>=0)abort();to[o]=p;}}if(to[o]<0)abort();}
 Rec d,m;while(fread(&d,sizeof d,1,stdin)==1){m=d;for(int y=0;y<20;y++){m.rows[y]=0;for(int j=0;j<10;j++)m.rows[y]|=(d.rows[y]>>j&1)<<(9-j);}
  for(int i=0;i<380;i++)m.g[i]=-1;
  for(int o=0;o<19;o++)for(int e=0;e+w[o]<=10;e++)for(int t=0;t<2;t++)m.g[(to[o]*10+10-w[o]-e)*2+t]=d.g[(o*10+e)*2+t];
  fwrite(&m,sizeof m,1,stdout);}}
