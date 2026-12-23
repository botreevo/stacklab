// targets network < lines "left after-hex" > the board's value: network's own, then backed up from one, two and three pieces ahead
#define main race_main
#include "race.c"
#undef main
int main(int argc,char **argv){
 loadNetwork(argv[1]);pruneSetup();int left;char s[80];
 while(scanf("%d %79s",&left,s)==2){
  Board b={0};for(int y=0;y<20;y++){int v;sscanf(s+3*y,"%3x",&v);b.rows[y]=v;for(int x=0;x<10;x++)if(v>>(9-x)&1)b.cols[x]|=1u<<(19-y);}
  showGame(&b,left);printf("%.2f",value(b,left));for(int d=0;d<3;d++)printf(",%.2f",ahead(b,left,d));puts("");
 }
}
