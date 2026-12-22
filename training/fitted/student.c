// The self-play student's values for many boards with n pieces left, for play.py. Built as a library.
#include "../src/board.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#define STUDENT 1
#define GENERATOR 1
#define main race_main
#include "../src/race.c"
#undef main
void load(const char *path){ initTables(); assert(gen_load(path)); fastSetup(); }
void values(const uint16_t *b,long count,int n,float *out){
  for(long i=0;i<count;i++){
    Board z={0}; for(int y=0;y<15;y++){ z.rows[y+5]=b[i*15+y]; for(int x=0;x<10;x++) if(b[i*15+y]>>(9-x)&1) z.cols[x]|=1u<<(14-y); }
    out[i]=value(z,n);
  }
}
void pieces(int stream,int n,uint8_t *out){ Pieces p={stream}; for(int i=0;i<n;i++) out[i]=nextPiece(&p); }
