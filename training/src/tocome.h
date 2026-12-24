/* The app's forecaster of the points in the next 100 pieces, never below 0: Zen #38's shape with a curve at the end made of a multiplication, an addition and a square root, so every machine gets the same bits: (v + sqrt(v*v + .04)) / 2. 32 patches of 3 by 3, averaged over four bands of rows, 32 units, one output.
   FACTS=1 spends the weights #38 had for the pieces left (16 inputs that never change here) on 16 facts of the board: the ten column heights, the holes of each half, rows with a hole, the top of the stack, the
   cells and a bias. FACTS=0: a bias alone. Weights in a file: patch 9 by 32, bias 32, dense INS by 32, last 32, bias 1, all floats. */
#include <stdio.h>
#ifndef FACTS
#define FACTS 1
#endif
enum{INS=128+(FACTS?16:1),TOWEIGHTS=288+32+INS*32+32+1};
typedef struct{float w[TOWEIGHTS],t[512][32];}To;
static void facts(const Board*b,float*x){
#if FACTS
 int cells=0,rows=0,top=0,left=0,right=0,above=0;for(int i=0;i<10;i++)x[i]=0;
 for(int y=0;y<20;y++){int r=b->rows[y];if(r&&!top)top=20-y;int hole=above&~r;left+=__builtin_popcount(hole>>5);right+=__builtin_popcount(hole&31);rows+=hole!=0;int new=r&~above;for(int j=0;j<10;j++)if(new>>(9-j)&1)x[j]=(20-y)*.1f;above|=r;cells+=__builtin_popcount(r);}
 x[10]=left*.1f;x[11]=right*.1f;x[12]=rows*.1f;x[13]=top*.1f;x[14]=cells*.01f;x[15]=1;
#else
 x[0]=1;
#endif
}
static void toTable(To*n){for(int p=0;p<512;p++)for(int k=0;k<32;k++){float a=n->w[288+k];for(int i=0;i<9;i++)if(p>>i&1)a+=n->w[i*32+k];n->t[p][k]=a>0?a:.05f*a;}}
static void toOpen(To*n,const char*f){FILE*q=fopen(f,"rb");assert(q&&fread(n->w,4,TOWEIGHTS,q)==TOWEIGHTS&&fgetc(q)==EOF);fclose(q);toTable(n);}
static float toCome(const To*n,const Board*b){
 float x[INS]={0},h[32]={0};for(int y=0;y<20;y++){int a=y?2049|b->rows[y-1]<<1:2049,m=2049|b->rows[y]<<1,c=y<19?2049|b->rows[y+1]<<1:4095;float*t=x+y/5*32;
  for(int j=0;j<10;j++){const float*q=n->t[(a>>j&7)|(m>>j&7)<<3|(c>>j&7)<<6];for(int k=0;k<32;k++)t[k]+=q[k];}}
 for(int i=0;i<128;i++)x[i]*=.1f;facts(b,x+128);const float*d=n->w+320,*l=d+INS*32;
 for(int i=0;i<INS;i++)for(int k=0;k<32;k++)h[k]+=x[i]*d[i*32+k];
 float v=l[32];for(int k=0;k<32;k++)v+=(h[k]>0?h[k]:.05f*h[k])*l[k];return 500*(v+sqrtf(v*v+.04f));}
