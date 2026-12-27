// TEN=1 is another game: 100 pieces, the last a known I, and all that counts is ten Tetrises, which leaves the board empty.
// So a landing that clears one, two or three lines loses (board.h), and a board is worth TENPAY times the chance of making ten.
// With n pieces to come and m Tetrises to make a board has 40m-4n cells, and more than 4m rows can't all go in Tetrises. With one
// to make the chance is exact, from the table that tools/finishall.cpp writes (the file named by TEN_TABLE), so no network is asked and
// training ends there. The rest is the network's: its output is the chance's natural logarithm plus TENSHIFT, never under TENFLOOR.
#ifndef TENPAY
#define TENPAY 100000.f
#endif
#define TENSHIFT 10.f
#define TENFLOOR -8.f
static float tenChance(float z){return expf((z<TENFLOOR?TENFLOOR:z>TENSHIFT?TENSHIFT:z)-TENSHIFT);}
_Static_assert(CAP==100||RACE_CAP==100,"TEN is played with 100 pieces");
static uint64_t *tenKeys;static float *tenValues;static uint64_t tenMask;static int tenDepth; // the table goes back tenDepth pieces
static uint64_t tenHash(uint64_t k){k=(k^k>>31)*0x9e3779b97f4a7c15ull;return k^k>>29;}
static void tenSetup(void){
 FILE *f=fopen(getenv("TEN_TABLE")?getenv("TEN_TABLE"):"table10.bin","rb");assert(f);
 struct {uint64_t lo,hi;float plain,even;} e;uint64_t n,all=0,size=1<<20;
 while(fread(&n,8,1,f)==1){all+=n;assert(!fseek(f,(long)(n*sizeof e),SEEK_CUR));}
 while(size<2*all)size*=2;
 tenKeys=calloc(size,8);tenValues=calloc(size,4);assert(tenKeys&&tenValues);tenMask=size-1;rewind(f);
 while(fread(&n,8,1,f)==1){
  tenDepth++;
  for(uint64_t i=0;i<n;i++){
   assert(fread(&e,sizeof e,1,f)==1&&!e.hi&&!(e.lo>>40));uint64_t k=(uint64_t)tenDepth<<40;
   for(int y=0;y<4;y++)for(int x=0;x<10;x++)if(e.lo>>(10*y+x)&1)k|=1ull<<(10*y+9-x);
   uint64_t at=tenHash(k)&tenMask;while(tenKeys[at])at=(at+1)&tenMask;
   tenKeys[at]=k;tenValues[at]=e.plain;
  }
 }
 fclose(f);
}
#ifdef TEN_SOLVES
static float tenSolves(const uint16_t*rows,int n);
#endif
// Whether the chance is known without a network, and what it is.
static int tenKnown(const Board *b,int n,float *v){
 *v=0;if(b->finished)return 1;
 int h=maxHeight(b),cells=0;for(int y=20-h;y<20;y++)cells+=__builtin_popcount(b->rows[y]);
 int m=(cells+4*n)/40;assert((cells+4*n)%40==0);
 if(h>4*m||m>n)return 1;
 if(m!=1||n>tenDepth)return 0;
#ifdef TEN_SOLVES // without the table: src/tenphone.c works them out
 *v=tenSolves(b->rows,n);return 1;
#endif
 uint64_t k=(uint64_t)n<<40;for(int y=0;y<h;y++)k|=(uint64_t)b->rows[19-y]<<(10*y);
 for(uint64_t at=tenHash(k)&tenMask;tenKeys[at];at=(at+1)&tenMask)if(tenKeys[at]==k){*v=tenValues[at];break;}
 return 1;
}
