/* The modifier: a network apart from the player's, which says what each piece would be worth to the player if it were
   dealt now, under a signed budget (budget.h). A rule turns that into odds. One network serves both signs.

   For each piece it has two outputs, as the player has: the points still to come, in thousands, and the log of the risk.
     points(board, p) = r + DISCOUNT * sum over q of odds(q) * points(after, q)     risk likewise, 1 for a death
   where `after` is where the player really put piece p, and the odds are the modifier's own there. So it learns what
   comes of the player's moves, not what the player thinks of them. It has one hidden layer over hand-made numbers.
   Include after net.h: it sees the player's setting inputs (basis) as well, for a dial. */
#pragma once
#include "budget.h"
#ifndef MODIFIER_HID
#define MODIFIER_HID 48
#endif
enum {Steps=9,Look=9*Steps+10+10+10+10+2,ModIn=Look+INPUTS+Lean+1,ModHid=MODIFIER_HID};
typedef struct {float in[ModIn][ModHid],out[ModHid+1][14];} Modifier;
typedef struct {float x[ModIn],h[ModHid],y[14];} ModCache;
static struct {Modifier net,target,m,v;} mod;
// The board as the modifier sees it: each step between neighbouring columns (9 kinds, -4 to 4), heights, holes, and for
// each column the ready rows it alone would fill, and whether there are 4; then the highest column and rows with holes.
static void modLook(const Board *b,float *x){
 int height[10],top=0,holes=0;uint32_t covered=0;memset(x,0,Look*sizeof *x);
 for(int i=0;i<10;i++){
  height[i]=bitLength(b->cols[i]);if(height[i]>top)top=height[i];uint32_t gap=~b->cols[i]&((1u<<height[i])-1);covered|=gap;
  x[9*Steps+i]=.1f*height[i];x[9*Steps+10+i]=.25f*__builtin_popcount(gap);
 }
 holes=__builtin_popcount(covered);
 for(int i=0;i<9;i++){int d=height[i+1]-height[i];d=d<-4?-4:d>4?4:d;x[i*Steps+4+d]=1;}
 for(int y=0;y<top;y++){
  int open=1023&~b->rows[19-y];if(!open||open&(open-1))continue;
  int j=9-__builtin_ctz(open);if(height[j]<=y)x[9*Steps+20+j]+=.25f;
 }
 for(int i=0;i<10;i++)x[9*Steps+30+i]=x[9*Steps+20+i]>=1;
 x[9*Steps+40]=.1f*top;x[9*Steps+41]=.25f*holes;
}
static void modForward(const Modifier *net,const Board *b,const float *lean,ModCache *c){
 modLook(b,c->x);memcpy(c->x+Look,basis[b->horizon],INPUTS*sizeof(float));memcpy(c->x+Look+INPUTS,lean,Lean*sizeof(float));c->x[ModIn-1]=1;
 memset(c->h,0,sizeof c->h);memcpy(c->y,net->out[ModHid],sizeof c->y);
 for(int i=0;i<ModIn;i++)if(c->x[i]!=0)
#pragma omp simd
  for(int j=0;j<ModHid;j++)c->h[j]+=c->x[i]*net->in[i][j];
 for(int j=0;j<ModHid;j++){c->h[j]=act(c->h[j]);
#pragma omp simd
  for(int k=0;k<14;k++)c->y[k]+=c->h[j]*net->out[j][k];}
}
// Gradients g for the outputs' slopes d.
static void modBack(const Modifier *net,const ModCache *c,const float *d,Modifier *g){
 float q[ModHid]={0};
 for(int k=0;k<14;k++)g->out[ModHid][k]+=d[k];
 for(int j=0;j<ModHid;j++){for(int k=0;k<14;k++){g->out[j][k]+=d[k]*c->h[j];q[j]+=d[k]*net->out[j][k];}q[j]*=deriv(c->h[j]);}
 for(int i=0;i<ModIn;i++)if(c->x[i]!=0)
#pragma omp simd
  for(int j=0;j<ModHid;j++)g->in[i][j]+=c->x[i]*q[j];
}
static void modUpdate(Modifier *g){
 float *x=(float*)&mod.net,*m=(float*)&mod.m,*v=(float*)&mod.v,*d=(float*)g;
 for(size_t i=0;i<sizeof(Modifier)/sizeof(float);i++)step(x+i,m+i,v+i,d[i]);
}
static void modFollow(void){float *x=(float*)&mod.target,*y=(float*)&mod.net;for(size_t i=0;i<sizeof(Modifier)/sizeof(float);i++)x[i]+=(FOLLOW)*(y[i]-x[i]);}
static void modInit(unsigned seed,float risk){ // starts knowing nothing: every piece the same, so what it deals is as good as chance
 Pieces gen={seed^0x4d0d1f1eu};memset(&mod,0,sizeof mod);
 for(int i=0;i<ModIn;i++)for(int j=0;j<ModHid;j++)mod.net.in[i][j]=.3*(uniform(&gen)-.5);
 for(int j=0;j<ModHid;j++)for(int k=0;k<14;k++)mod.net.out[j][k]=.02*(uniform(&gen)-.5);
 for(int k=7;k<14;k++)mod.net.out[ModHid][k]=risk;
 mod.target=mod.net;
}
static void modRead(const char *path){FILE *f=fopen(path,"rb");assert(f&&fread(&mod.net,sizeof(Modifier),1,f)==1&&fgetc(f)==EOF);fclose(f);mod.target=mod.net;}
static void modWrite(const char *path){FILE *f=fopen(path,"wb");assert(f&&fwrite(&mod.target,sizeof(Modifier),1,f)==1&&!fclose(f));}
// What each piece is worth to a player for whom a death costs `price` points, in thousands. A log risk above 0 counts as 0.
static void modWorth(const Modifier *net,const Board *b,const float *lean,double price,double *worth,ModCache *c){
 modForward(net,b,lean,c);for(int i=0;i<7;i++)worth[i]=c->y[i]-price*.001*exp(fminf(c->y[7+i],0));
}
