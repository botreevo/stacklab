/* The seven chances luck in hunts goes by, for given boards: tensays FILE NET < boards     FILE isn't used (setup wants a word there). A board a line: pieces still to be dealt, then twenty rows from the top as numbers.
   A line out: for each piece its best landing's chance x 12.25, with no limit, valued one way round, the other, and by the larger for each landing: 21 numbers. With two networks, the root of the product of their claims. With b:, l: or r: before NET, only the larger, seven numbers, each way under the cap with CLAIMCAP=1. With OWN=1 the chance of the board itself x 12.25, nothing else. Built as src/pushten.c in tools/luckswap.sh. */
#define TENPLAY_MAIN
#include "tenplay.c"
int main(int argc,char**argv){assert(argc==3||argc==4);setup(argc,argv);tenSetup();searchSetup();int left;tenDepth=7;int both2=reflect[0]>1;assert(reflect[0]!=1);
 while(scanf("%d",&left)==1){Board b={0};for(int y=0;y<20;y++){int r;assert(scanf("%d",&r)==1);b.rows[y]=r;for(int x=0;x<10;x++)if(r>>(9-x)&1)b.cols[x]|=1u<<(19-y);}
  if(getenv("OWN")){printf("%.8g\n",12.25*value(b,left)/TENPAY);continue;}for(int way=0;way<(both2?1:3);way++)for(int q=0;q<7;q++){Board a[MAXC];int m=choices(&b,q,a);double top=0;for(int j=0;j<m;j++){double u=way==1?0:value(a[j],left-1);if(way){Board f=flipped(a[j]);double v=value(f,left-1);if(v>u)u=v;}if(u>top)top=u;}printf("%.8g%c",12.25*top/TENPAY,(both2||way==2)&&q==6?'\n':',');}}
}
