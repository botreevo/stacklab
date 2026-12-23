// The ten player's chance of ten from a board, for tools/tenshare.cpp built with -DGUIDE. Exact where ten.h knows it. rows[0] is the
// bottom row and bit 0 the leftmost column, 15 rows of them. left is the pieces still to come. Build as src/tenplay.c, with -c.
#define TENPLAY_MAIN 0
#include "tenplay.c"
static uint16_t turned[1024];
void guideSetup(char *model){char *a[]={"","",model};setup(3,a);tenSetup();for(int r=0;r<1024;r++)for(int j=0;j<10;j++)turned[r]|=(r>>j&1)<<(9-j);}
static Board boardOf(const uint16_t *rows){
 Board b={0};for(int y=0;y<15;y++){b.rows[19-y]=turned[rows[y]];for(unsigned u=rows[y];u;u&=u-1)b.cols[__builtin_ctz(u)]|=1u<<y;}
 return b;
}
float guide(const uint16_t *rows,int left){return value(boardOf(rows),left)/TENPAY;}
float ending(const uint16_t *rows){Board b=boardOf(rows);return 12.25*exact(&b,3);} // with three to come and the kinder ending
