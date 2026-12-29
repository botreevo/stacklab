#pragma once
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A stack higher than CEILING after its lines clear ends the game. The real game is 15. Lower makes
// deaths common enough to study.
#ifndef CEILING
#define CEILING 15
#endif
// ---------------- board ----------------
static const int GRIDS[28] = {
  0x00F0, 0x2222, 0x00F0, 0x2222, 0x0660, 0x0660, 0x0660, 0x0660, 0x0E20, 0x44C0, 0x8E00, 0x6440,
  0x0E80, 0xC440, 0x2E00, 0x4460, 0x06C0, 0x4620, 0x06C0, 0x4620, 0x0C60, 0x2640, 0x0C60, 0x2640,
  0x0E40, 0x4C40, 0x4E00, 0x4640,
};
static int CELLS[28 * 8];
static int FIRST[28];
// TETRIS_ONLY=1 is the game where only Tetrises score. One is still 1200, so prices keep their scale: a price
// on dying of 1200 * V says that a life is worth V Tetrises.
#ifndef TETRIS_ONLY
#define TETRIS_ONLY 0
#endif
// TETRIS_ONLY=2 pays nothing for a Tetris and charges a quarter of one for each line cleared any other way. Over a long
// run that is the same game, except that the rows left at a death cost nothing. Then the price on dying is all a death
// costs, so it can go lower without a fast death paying for itself. A price of 300 / c makes a death worth 1/c lines.
// NESFIRST=n, with TETRIS_ONLY=1, makes the trainer (pool.c) pay the usual 40, 100, 300 and 1200 for its first n updates.
// From random weights Tetrises are rare at first, and a run can lock up with every board full. Everything else, race included, pays for Tetrises only.
#ifndef NESFIRST
#define NESFIRST 0
#endif
#ifndef TEN // TEN=1 is the game of making ten Tetrises in 100 pieces: see ten.h
#define TEN 0
#endif
#if NESFIRST
_Static_assert(TETRIS_ONLY==1,"NESFIRST needs TETRIS_ONLY=1");
static int LINE_SCORES[5] = {0, 0, 0, 0, 1200};
static inline void payLikeNes(int yes) { LINE_SCORES[1] = yes ? 40 : 0; LINE_SCORES[2] = yes ? 100 : 0; LINE_SCORES[3] = yes ? 300 : 0; }
#elif TEN
static const int LINE_SCORES[5] = {0, 0, 0, 0, 0};
#elif TETRIS_ONLY==2
static const int LINE_SCORES[5] = {0, -300, -600, -900, 0};
#elif TETRIS_ONLY
static const int LINE_SCORES[5] = {0, 0, 0, 0, 1200};
#else
static const int LINE_SCORES[5] = {0, 40, 100, 300, 1200};
#endif

// CENTRED=1 pays only 300, a triple's points, for a Tetris outside the middle two columns: a training option, to see
// where the well goes. CENTRED=2 is the opposite: 300 for a Tetris anywhere but the two edge columns. Judge the networks with a build that leaves it out.
#ifndef CENTRED
#define CENTRED 0
#endif

#ifndef SWIFT // SWIFT=1: the same play, faster, with AVX-512: landings.h.
#define SWIFT 0
#endif
#if SWIFT
static int cellDown[28][4], cellRight[28][4]; // for landings.h
static void swiftTables(void);
#endif
static void initTables(void) {
  for (int s = 0; s < 28; s++) {
    int g = GRIDS[s], n = 0;
    for (int k = 0; k < 16; k++)
      if (g & (1 << (15 - k))) { CELLS[s * 8 + 2 * n] = k / 4; CELLS[s * 8 + 2 * n + 1] = k % 4; n++; }
    int base = (s / 4) * 4;
    FIRST[s] = s - base;
    for (int r = 0; r < 4; r++) if (GRIDS[base + r] == g) { FIRST[s] = r; break; }
  }
#if SWIFT
  swiftTables();
#endif
}

typedef struct {
  uint32_t cols[10];
  uint16_t rows[20];
  int linesCleared, horizon, finished, score, tetrises;
#if BUDGETS
  int budget; // a setting: see BUDGETS in net.h
#endif
#if NES
  int last; // 1 + the piece dealt last, 0 if unknown, which sets the odds of the next
#endif
#if LUCKY
  float saved; // the dealer's push not yet spent: luckytrain.h
#endif
} Board;

static int bitLength(uint32_t v) { return v ? 32 - __builtin_clz(v) : 0; }
static int getCell(const Board *b, int i, int j) { return (b->rows[i] >> (9 - j)) & 1; }
static void flip(Board *b, int i, int j) { b->rows[i] ^= 1 << (9 - j); b->cols[j] ^= 1u << (19 - i); }
// Left-right mirror image.
static Board flipped(Board b) {
  Board m = b;
  for (int i = 0; i < 20; i++) {
    int r = b.rows[i], x = 0;
    for (int j = 0; j < 10; j++) x |= ((r >> j) & 1) << (9 - j);
    m.rows[i] = x;
  }
  for (int j = 0; j < 10; j++) m.cols[j] = b.cols[9 - j];
  return m;
}
static inline int maxHeight(const Board *b) { int h = 0; for (int j = 0; j < 10; j++) { int x = bitLength(b->cols[j]); if (x > h) h = x; } return h; }

static int solid(const Board *b, int i, int j) {
  if (j < 0 || j >= 10 || i >= 20) return 1;
  if (i < 0) return 0;
  return getCell(b, i, j);
}
static int overlapsAt(const Board *b, int slot, int row, int col) {
  for (int c = 0; c < 4; c++) if (solid(b, row + CELLS[slot * 8 + 2 * c], col + CELLS[slot * 8 + 2 * c + 1])) return 1;
  return 0;
}
static void removeRow(Board *b, int i) {
  for (int r = i; r >= 1; r--) b->rows[r] = b->rows[r - 1];
  b->rows[0] = 0;
  uint32_t keep = (1u << (19 - i)) - 1;
  for (int j = 0; j < 10; j++) { uint32_t v = b->cols[j]; b->cols[j] = (~keep & (v >> 1)) | (keep & v); }
}
static void clearLines(Board *b) {
  int n = 0;
  for (int i = 0; i < 20; i++) if (b->rows[i] == 0x3FF) { removeRow(b, i); n++; }
  b->score += LINE_SCORES[n];
  if (n == 4) b->tetrises++;
  b->linesCleared += n;

}
static Board after(const Board *src, int grid, int row, int col) {
  Board b = *src;
  for (int k = 0; k < 16; k++) {
    if (!(grid & (1 << (15 - k)))) continue;
    int i = row + k / 4;
    if (i < 0) continue;
    flip(&b, i, col + k % 4);
  }
  clearLines(&b);
#if CENTRED
  if (b.tetrises > src->tetrises) { // only an upright I clears four rows, and all its cells share a column
    int k = 0;while (!(grid & (1 << (15 - k)))) k++;
    int well = col + k % 4;if (CENTRED == 2 ? well > 0 && well < 9 : well < 4 || well > 5) b.score -= 900;
  }
#endif
  for (int j = 0; j < 10; j++) if (bitLength(b.cols[j]) > CEILING) b.finished = 1;
#if TEN
  if ((b.linesCleared - src->linesCleared) % 4) b.finished = 1;
#endif
  return b;
}

#define MAXC 1024
#ifndef PERTHREAD // zen.c's THREADS gives each thread its own
#define PERTHREAD
#endif
static PERTHREAD int placedOneAction; // landings from the last call reachable by a drop plus at most one action
#if SWIFT
#if CENTRED
#error "SWIFT is written for the ordinary game"
#endif
#include "landings.h"
#endif
// Share placement order between policy logits and materialized afterstates.
static int placements(const Board *b, int piece, int *pg, int *pr, int *pc, int *h) {
#if SWIFT
  Skyline s; skylineOf(b, &s);
  for (int j = 0; j < 10; j++) h[j] = bitLength(b->cols[j]);
  return placementsFrom(&s, piece, pg, pr, pc);
#endif
  int rest[2 * 200], nr = 0;
  for (int j = 0; j < 10; j++) {
    uint32_t v = b->cols[j];
    int hh = bitLength(v);
    h[j] = hh;
    if (hh != 20) { rest[nr++] = 19 - hh; rest[nr++] = j; }
    if (v == (1u << hh) - 1) continue;
    for (int i = 21 - hh; i < 20; i++) {
      int empty = (v & (1u << (19 - i))) == 0;
      int floor = i == 19 || (v & (1u << (18 - i))) != 0;
      if (empty && floor) { rest[nr++] = i; rest[nr++] = j; }
    }
  }
  // Port of Board.recordedPlacements. For each distinct rotation and x, mark
  // legal heights and seed every vertically unobstructed origin. A live board
  // has five clear rows at spawn, so the piece can shift and rotate above it.
  // Iterate legal down / left / right / clockwise / counterclockwise steps to
  // closure. No upward moves or kicks. Sentinels prevent horizontal wrapping.
  // Keep one-step reachability for stable ordering when values tie.
  // Each bit is a grid origin at row 19-bit.
  enum { S=14, mask=0xffffff };
  unsigned legal[4*S]={0}, drop[4*S]={0}, reach[4*S]={0}, legacy[4*S]={0};
  int turns=FIRST[piece*4+3]+1;
  for(int r=0;r<turns;r++) for(int x=-2;x<=9;x++){
    int k=r*S+x+3;
    unsigned blocked=0;
    for(int c=0;c<4;c++){
      int t=(piece*4+r)*8+2*c, j=x+CELLS[t+1], dy=CELLS[t];
      if(j<0 || j>=10){blocked=mask;break;}
      blocked|=(b->cols[j]<<dy)|((1u<<dy)-1);
    }
    legal[k]=mask^blocked;
    drop[k]=((unsigned)mask<<bitLength(blocked))&mask;
  }
  int changed;
  for(int first=1;;first=0){
    unsigned *from=first?drop:reach;
    changed=0;
    for(int r=0;r<turns;r++){
      int cw=((r+1)%turns-r)*S, ccw=((r+turns-1)%turns-r)*S;
      for(int k=r*S+1;k<(r+1)*S-1;k++){
        unsigned here=from[k];
        unsigned next=here|(legal[k]&((here>>1)|from[k-1]|from[k+1]|from[k+cw]|from[k+ccw]));
        if(first)legacy[k]=next;
        changed|=next!=here;
        reach[k]=next;
      }
    }
    if(!changed)break;
  }
  int n=0,extra=0, eg[MAXC],er[MAXC],ec[MAXC];
  for(int r=0;r<turns;r++){
    int slot=piece*4+r;
    for(int c=slot*8;c<slot*8+8;c+=2) for(int p=0;p<nr;p+=2){
      int row=rest[p]-CELLS[c],col=rest[p+1]-CELLS[c+1],k=r*S+col+3;
      unsigned bit=1u<<(19-row);
      if(!(reach[k]&bit))continue;
      reach[k]^=bit;
      if(n+extra>=MAXC)abort();
      if(!(legacy[k]&bit)){eg[extra]=GRIDS[slot];er[extra]=row;ec[extra++]=col;continue;}
      int i=n++;
      pg[i]=GRIDS[slot];pr[i]=row;pc[i]=col;
    }
  }
  placedOneAction=n;
  // Append new landings after the historical prefix, preserving discovery order.
  for(int i=0;i<extra;i++){
    pg[n]=eg[i];pr[n]=er[i];pc[n++]=ec[i];
  }
  return n;
}

// Every board `piece` makes from `b`, in the original's order. Returns the count.
static int choices(const Board *b, int piece, Board *out) {
  int pg[MAXC], pr[MAXC], pc[MAXC], h[10];
  int n = placements(b, piece, pg, pr, pc, h);
#if SWIFT
  for (int k = 0; k < n; k++) afterSwift(b, pg[k], pr[k], pc[k], out + k);
#else
  for (int k = 0; k < n; k++) out[k] = after(b, pg[k], pr[k], pc[k]);
#endif
#if NES
  for (int k = 0; k < n; k++) out[k].last = piece + 1;
#endif
  return n;
}

// mulberry32
typedef struct { uint32_t state; } Pieces;
static double uniform(Pieces *p) {
  p->state += 0x6D2B79F5u;
  int32_t a = (int32_t)p->state;
  int32_t t = (int32_t)((uint32_t)(a ^ (int32_t)((uint32_t)a >> 15)) * (uint32_t)(1 | a));
  t = (int32_t)((uint32_t)t + (uint32_t)(t ^ (int32_t)((uint32_t)t >> 7)) * (uint32_t)(61 | t)) ^ t;
  uint32_t v = (uint32_t)(t ^ (int32_t)((uint32_t)t >> 14));
  return (double)v / 4294967296.0;
}
static int nextPiece(Pieces *p) { return (int)floor(uniform(p) * 7.0); }
// All seeds of the generator above share one cycle of 2^32 pieces. Endless play can use this one instead
// (splitmix64, a cycle of 2^64) by building with LONG_CYCLE=1.
#ifndef LONG_CYCLE
#define LONG_CYCLE 0
#endif
typedef struct { uint64_t state; } LongPieces;
static uint64_t mix64(uint64_t z) { z = (z ^ z >> 30) * 0xbf58476d1ce4e5b9ull; z = (z ^ z >> 27) * 0x94d049bb133111ebull; return z ^ z >> 31; }
static int nextLongPiece(LongPieces *p) { p->state += 0x9e3779b97f4a7c15ull; return (int)((mix64(p->state) >> 32) * 7 >> 32); }
#if LONG_CYCLE
#define ENDLESS(rng, seed) LongPieces rng = {mix64((uint64_t)(seed) * 0x2545f4914f6cdd1dull + 1)}
#define endlessPiece nextLongPiece
#else
#define ENDLESS(rng, seed) Pieces rng = {(uint32_t)(seed) * 2654435761u + 12345}
#define endlessPiece nextPiece
#endif
// NES=1 deals endless play as NES Tetris does: roll 0-7, and on a 7 or a repeat of the last piece roll again, evenly
// from the seven, and keep it. NES=2 also has the console's uneven second roll: (0-7 + the last piece's number) mod 7
// in the console's own order of pieces, so one piece of the seven comes twice as often. FOLLOWS(rng, piece) says what
// was dealt last, for play that starts in the middle of a game.
#if NES
#if !LONG_CYCLE
#error "NES needs LONG_CYCLE=1"
#endif
typedef struct { uint64_t state; int last; } NesPieces; // last: 1 + the piece, 0 before the first
static int nextNesPiece(NesPieces *p) {
  static const int order[7] = {6, 2, 5, 1, 4, 3, 0}, number[7] = {0x12, 0x0a, 0x07, 0x0e, 0x0b, 0x08, 0x02}; // T J Z O S L I, and the numbers of IOJLSZT
  p->state += 0x9e3779b97f4a7c15ull;
  uint64_t x = mix64(p->state); // three bits for the first roll, the low half for the second
  int k = (int)(x >> 61), piece = k < 7 ? order[k] : -1;
  if (piece < 0 || piece + 1 == p->last) {
    if (NES == 2 && p->last) piece = order[((x & 7) + number[p->last - 1]) % 7];
    else piece = (int)((x & 0xffffffff) * 7 >> 32);
  }
  p->last = piece + 1;
  return piece;
}
#define LongPieces NesPieces
#define nextLongPiece nextNesPiece
#define FOLLOWS(rng, piece) ((rng).last = (piece) + 1)
#if NES == 1
// 7 times each piece's chance after `last`, and a piece by those odds.
static void nesOdds(int last, double *odds) { for (int p = 0; p < 7; p++) odds[p] = !last ? 1 : p + 1 == last ? 1 / 4. : 9 / 8.; }
static int nesDeal(int last, Pieces *luck) {
  double odds[7], u = 7 * uniform(luck); int p = 0;
  nesOdds(last, odds);
  while (p < 6 && (u -= odds[p]) >= 0) p++;
  return p;
}
#endif
#else
#define FOLLOWS(rng, piece) ((void)0)
#endif
