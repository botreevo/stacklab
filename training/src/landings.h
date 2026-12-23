// SWIFT=1: placements of board.h with AVX-512, the same landings in the same order. tests/swift.c
// A piece's origins are bits: lane x+3 of a vector for each rotation, bit 19-row. `resting` has a bit for every empty cell with something under it.
#include <immintrin.h>
enum {Whole=0xffffff};
typedef struct {uint32_t cols[22] __attribute__((aligned(64))),spots[22];} Skyline; // three columns of wall or nothing on each side
static int cellDown[28][4],cellRight[28][4],swiftReady;
static PERTHREAD unsigned char placedSlot[MAXC],placedTuck[MAXC]; // of the last placements: which of the 28 shapes, and 1 if it lies under a column's top, as pruner.h asks
static void swiftTables(void){swiftReady=1;for(int s=0;s<28;s++)for(int c=0;c<4;c++){cellDown[s][c]=CELLS[s*8+2*c];cellRight[s][c]=CELLS[s*8+2*c+1];}}
static inline void skylineOf(const Board *b,Skyline *s){
 if(__builtin_expect(!swiftReady,0))swiftTables();
 for(int j=0;j<22;j++){s->cols[j]=Whole;s->spots[j]=0;}
 for(int j=0;j<10;j++){uint32_t v=b->cols[j];s->cols[j+3]=v;s->spots[j+3]=~v&(v<<1|1)&0xfffff;}
}
static int placementsFrom(const Skyline *s,int piece,int *pg,int *pr,int *pc){
 const __m512i whole=_mm512_set1_epi32(Whole),none=_mm512_setzero_si512();const __mmask16 inside=0x1ffe;
 __m512i legal[4],drop[4],reach[4],early[4],at[4][4];int turns=FIRST[piece*4+3]+1;
 for(int r=0;r<turns;r++){
  int slot=piece*4+r;__m512i blocked=none;
  for(int c=0;c<4;c++){
   int dy=cellDown[slot][c],dx=cellRight[slot][c];__m128i by=_mm_cvtsi32_si128(dy);
   blocked=_mm512_or_si512(blocked,_mm512_or_si512(_mm512_sll_epi32(_mm512_loadu_si512(s->cols+dx),by),_mm512_set1_epi32((1<<dy)-1)));
   at[r][c]=_mm512_sll_epi32(_mm512_loadu_si512(s->spots+dx),by);
  }
  blocked=_mm512_and_si512(blocked,whole);
  legal[r]=_mm512_maskz_andnot_epi32(inside,blocked,whole);
  drop[r]=_mm512_maskz_and_epi32(inside,_mm512_sllv_epi32(whole,_mm512_sub_epi32(_mm512_set1_epi32(32),_mm512_lzcnt_epi32(blocked))),whole);
 }
#define STEP(from,r) ({__m512i here=from[r],near=_mm512_or_si512(_mm512_srli_epi32(here,1),_mm512_or_si512(_mm512_alignr_epi32(here,none,15),_mm512_alignr_epi32(none,here,1)));\
  near=_mm512_or_si512(near,_mm512_or_si512(from[r+1<turns?r+1:0],from[r?r-1:turns-1]));_mm512_or_si512(here,_mm512_and_si512(legal[r],near));})
 for(int r=0;r<turns;r++)early[r]=reach[r]=STEP(drop,r);
 for(;;){__mmask16 changed=0;for(int r=0;r<turns;r++){__m512i next=STEP(reach,r);changed|=_mm512_cmpneq_epi32_mask(next,reach[r]);reach[r]=next;}if(!changed)break;}
#undef STEP
 int n=0,extra=0,eg[MAXC],er[MAXC],ec[MAXC];unsigned char et[MAXC];
 for(int r=0;r<turns;r++){
  int slot=piece*4+r;__m512i left=reach[r];uint32_t soon[16] __attribute__((aligned(64))),over[16] __attribute__((aligned(64))),hit[16] __attribute__((aligned(64)));
  _mm512_store_si512(soon,early[r]);_mm512_store_si512(over,drop[r]);
  for(int c=0;c<4;c++){
   __m512i found=_mm512_and_si512(left,at[r][c]);left=_mm512_andnot_si512(found,left);_mm512_store_si512(hit,found);
   for(unsigned lanes=_mm512_test_epi32_mask(found,found);lanes;lanes&=lanes-1){
    int k=__builtin_ctz(lanes);
    for(uint32_t v=hit[k];v;){
     int i=31-__builtin_clz(v);uint32_t bit=1u<<i;v^=bit;if(n+extra>=MAXC)abort();
     if(soon[k]&bit){pg[n]=GRIDS[slot];pr[n]=19-i;pc[n]=k-3;placedSlot[n]=slot;placedTuck[n++]=!(over[k]&bit);}
     else{eg[extra]=slot;er[extra]=19-i;ec[extra]=k-3;et[extra++]=!(over[k]&bit);}
    }
   }
  }
 }
 placedOneAction=n;
 for(int i=0;i<extra;i++){pg[n]=GRIDS[eg[i]];placedSlot[n]=eg[i];pr[n]=er[i];pc[n]=ec[i];placedTuck[n++]=et[i];}
 return n;
}
// after of board.h: only the rows the piece touches can be full.
static inline void afterSwift(const Board *restrict src,int grid,int row,int col,Board *restrict b){
 *b=*src;int full=0;
 for(int i=0;i<4;i++){
  int cells=grid>>(12-4*i)&15,y=row+i;if(!cells||y<0)continue;
  b->rows[y]^=col<=6?cells<<(6-col):cells>>(col-6);full|=(b->rows[y]==0x3FF)<<i;
  for(;cells;cells&=cells-1){int j=col+3-__builtin_ctz(cells);b->cols[j]^=1u<<(19-y);}
 }
 if(full){int n=0;for(int i=0;i<4;i++)if(full>>i&1){removeRow(b,row+i);n++;}b->score+=LINE_SCORES[n];b->tetrises+=n==4;b->linesCleared+=n;}
 uint32_t any=0;for(int j=0;j<10;j++)any|=b->cols[j];if(any>>CEILING)b->finished=1;
}
