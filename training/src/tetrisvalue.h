/* A second network beside nesvalue.h's, of the same shape: app/record-value.weights, the record player's, which counts Tetrises only. Use after nesvalue.h. */
#pragma once
#define ncb tcb
#define nck tck
#define nrk trk
#define nrb trb
#define nlk tlk
#define nlb tlb
#define nd1 td1
#define nb1 tb1
#define nd2 td2
#define nb2 tb2
#define nok tok
#define nob tob
#define nct tct
#define nbasis tbasis
#define nl tleak
#define nesOpen tetrisOpen
#define nesRow tetrisRow
#define nesCol tetrisCol
#define nesRows tetrisRows
#define nesCols tetrisCols
#define NesShare TetrisShare
#define NESMEMO TETRISMEMO
#define nes tetrisValue
#include "nesvalue.h"
#undef ncb
#undef nck
#undef nrk
#undef nrb
#undef nlk
#undef nlb
#undef nd1
#undef nb1
#undef nd2
#undef nb2
#undef nok
#undef nob
#undef nct
#undef nbasis
#undef nl
#undef nesOpen
#undef nesRow
#undef nesCol
#undef nesRows
#undef nesCols
#undef NesShare
#undef NESMEMO
#undef nes
// Tetrises made and to come in a game of `lines`, the clock in pieces as app/README.md has it. A finished game has none to come.
static float tetrisesBy(const Board*b,int lines){
 if(b->finished||b->linesCleared>=lines)return b->tetrises;
 int c=0;for(int i=0;i<20;i++)c+=__builtin_popcount(b->rows[i]);int n=(10*(lines-b->linesCleared)+84-c)/4;n=n<1?1:n>340?340:n;
 float t=tetrisValue(b,n)/1.2f;return b->tetrises+(t>0?t:0);}
