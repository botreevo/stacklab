/* Today's rule for luck, x = s (worth less the seven's average) / 3700 and odds softmax(x), with a worth that knows the luck: the points in the next n pieces when they're dealt by this same dealer at strength s.
   worth = 500 (v + sqrt(v^2 + .01)) as in app-luck/luck.js, but v is nes-value's answer plus fade(s) times a small network's. fade is 0 at s = 0, where this is today's worth exactly, and it's smooth through 0.
   The small network reads the 128 numbers behind nes-value's answer, its clock and s. The dealer always asks for 100 pieces, as today; other n are for training. Use after nesvalue.h.
   The file: int32 hidden; float32 in[INPUTS][hidden], bias[hidden], out[hidden], last. Between them v / (1 + exp(-v)), v no lower than -40: under -ffast-math exp(88) makes it NaN. */
#pragma once
enum{HIDDENS=128,INPUTS=HIDDENS+15+9,AHEAD=100};
static int dealerWide;static float dealerIn[INPUTS][256],dealerBias[256],dealerOut[256],dealerLast;
static void dealerOpen(const char*file){
 if(!strcmp(file,"-"))return;FILE*f=fopen(file,"rb");assert(f&&fread(&dealerWide,4,1,f)==1&&dealerWide<=256);
 for(int i=0;i<INPUTS;i++)assert(fread(dealerIn[i],4,dealerWide,f)==(size_t)dealerWide);
 assert(fread(dealerBias,4,dealerWide,f)==(size_t)dealerWide&&fread(dealerOut,4,dealerWide,f)==(size_t)dealerWide&&fread(&dealerLast,4,1,f)==1&&fgetc(f)==EOF);fclose(f);}
static void dealerBefore(const Board*b,float*h){ // nes-value's first sums but for the clock's share: what training keeps of a board
 int w[21];uint32_t q[12]={0xfffff};q[11]=0xfffff;for(int i=0;i<20;i++){w[i]=2049|b->rows[i]<<1;for(int r=b->rows[i];r;r&=r-1)q[10-__builtin_ctz(r)]|=1u<<i;}w[20]=4095;
 memcpy(h,nb1,256);for(int i=0;i<18;i++){const float*a=nesRow(i,w);for(int k=0;k<64;k++)h[k]+=a[k];}for(int j=0;j<10;j++){const float*a=nesCol(j,w,q+j);for(int k=0;k<64;k++)h[k]+=a[k];}}
static float dealerSays(const float*before,double s,int n){ // points in the next n pieces
 float h[64],g[64],v=nob;memcpy(h,before,256);for(int i=0;i<15;i++)for(int k=0;k<64;k++)h[k]+=nbasis[n][i]*nd1[592+i][k];
 for(int k=0;k<64;k++)h[k]=nl(h[k]);memcpy(g,nb2,256);for(int i=0;i<64;i++)for(int k=0;k<64;k++)g[k]+=h[i]*nd2[i][k];for(int k=0;k<64;k++){g[k]=nl(g[k]);v+=(g[k]+h[k])*nok[k];}
 double t=asinh(s/2);if(dealerWide&&t){float y[256],e[INPUTS],c=dealerLast;memcpy(e,h,256);memcpy(e+64,g,256);memcpy(e+128,nbasis[n],60);e[143]=t/4;for(int k=0;k<8;k++){double d=(t-(k-3)*1.1)/1.1;e[144+k]=exp(-d*d/2);}
  memcpy(y,dealerBias,sizeof y);for(int i=0;i<INPUTS;i++)for(int j=0;j<dealerWide;j++)y[j]+=e[i]*dealerIn[i][j];for(int j=0;j<dealerWide;j++){float z=y[j]>-40?y[j]:-40;c+=dealerOut[j]*z/(1+expf(-z));}v+=tanh(t)*c;}
 return 500*(v+sqrtf(v*v+.01f));}
static float dealerWorth(const float*before,double s){return dealerSays(before,s,AHEAD);}
