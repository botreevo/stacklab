// Rebuilds the landings of decisions stored compactly, for fit.py. Built as a library.
// A file is "TSF1", uint32 kind, uint64 decisions, then for each decision, little-endian:
//   uint16 rows[20] (the board before the move, top first, bit 9-x for column x), uint16 left (counting this piece),
//   uint8 piece, uint8 n, uint32 game, float32 top (thousands of points), float16 below[n]
//   and if kind is 1: float16 own[n], uint8 depth[n], padded to an even length.
// A landing, in choices() order, is worth top-below. That leaves out the points the move scores.
// A file without the header has no game either.
#include "../src/board.h"
#include <string.h>
typedef struct {int head,game,kind;} Format;
static Format format(const uint8_t *f){
 if(memcmp(f,"TSF1",4))return (Format){0,0,0};
 uint32_t kind;memcpy(&kind,f+4,4);return (Format){16,4,kind};
}
static long size(Format z,const uint8_t *r){int n=r[43];return 48+z.game+2*n+(z.kind==1?2*n+n+n%2:0);}
void start(void){initTables();}
// Where each decision starts. Returns how many there are, or -1 if the file ends inside one.
long scan(const uint8_t *f,long bytes,int64_t *at){
 Format z=format(f);long n=0,p=z.head;
 while(p+48<=bytes){if(at)at[n]=p;n++;p+=size(z,f+p);}
 return p==bytes?n:-1;
}
// Returns the landings written, or -1-i if decision i of the batch doesn't have as many landings as stored.
long landings(const uint8_t *f,const int64_t *at,long count,uint16_t *rows,int16_t *left,float *points,float *value,uint8_t *alive,int32_t *which,uint8_t *depth,uint32_t *game){
 Format z=format(f);long k=0;
 for(long i=0;i<count;i++){
  const uint8_t *r=f+at[i];Board b={0},a[MAXC];uint16_t cells[20],now;memcpy(cells,r,40);memcpy(&now,r+40,2);
  for(int y=0;y<20;y++){b.rows[y]=cells[y];for(int x=0;x<10;x++)if(cells[y]>>(9-x)&1)b.cols[x]|=1u<<(19-y);}
  int n=choices(&b,r[42],a);if(n!=r[43])return -1-i;
  float top;memcpy(&top,r+44+z.game,4);if(z.game)memcpy(game+i,r+44,4);else game[i]=i;
  const uint8_t *below=r+48+z.game;
  for(int j=0;j<n;j++,k++){
   _Float16 d;memcpy(&d,below+2*j,2);memcpy(rows+20*k,a[j].rows,40);left[k]=now-1;points[k]=.001f*a[j].score;
   alive[k]=!a[j].finished&&now>1;value[k]=alive[k]?top-(float)d:0;which[k]=i;depth[k]=z.kind==1?below[4*n+j]:0;
  }
 }
 return k;
}
