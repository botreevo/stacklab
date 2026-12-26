/* The endless player's Tetris rate, by ordinary play without search: liverate MODEL SEED PIECES prints pieces,deaths,Tetrises,lines. Build as src/doom.c, with LONG_CYCLE=1 */
#define main other
#include "doom.c"
#undef main
static int filled(const Board*b){int n=0;for(int y=0;y<20;y++)n+=__builtin_popcount(b->rows[y]);return n;}
int main(int c,char**a){assert(c==4);init(1);openNet(a[1]);LongPieces r={mix64(atoi(a[2]))};Board b={0},o;b.horizon=1;long n=atol(a[3]),lines=0,four=0,dead=0;
 for(long i=0;i<n;i++){greedy(&b,nextLongPiece(&r),&o);if(o.finished){dead++;o=(Board){0};o.horizon=1;}else{int k=(filled(&b)+4-filled(&o))/10;lines+=k;four+=k==4;}o.linesCleared=o.score=o.tetrises=0;b=o;}
 printf("%ld,%ld,%ld,%ld\n",n,dead,four,lines);}
