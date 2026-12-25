/* A trained dealer. One small network says what a board is worth when luck is dealt at strength s: the result to come (Tetrises), less the price of the push to come, 1/(2s) times the mean square of x for
   each deal. It reads the main network's last hidden layer, the lines left and s. The odds follow from it with no other rule: x_i = 7 s p_i (U_i less the average of U under p), p = softmax(x), which gives
   the most for that price. s below 0 hurts, and at 0 the odds are even. RULE=line: x_i = s times (U_i less the plain average) instead. Use after nesvalue.h and push.h.
   The file: int32 hidden; float32 in[INPUTS][hidden], bias[hidden], out[hidden], last. Between them the smooth step v / (1 + exp(-v)). */
#pragma once
enum{HIDDENS=128,EXTRAS=17,INPUTS=HIDDENS+EXTRAS};
static int dealerWide,dealerLine;static float dealerIn[INPUTS][256],dealerBias[256],dealerOut[256],dealerLast;
static void dealerOpen(const char*file){
 dealerLine=getenv("RULE")&&!strcmp(getenv("RULE"),"line");if(!file||!strcmp(file,"-"))return;FILE*f=fopen(file,"rb");assert(f&&fread(&dealerWide,4,1,f)==1&&dealerWide<=256);
 for(int i=0;i<INPUTS;i++)assert(fread(dealerIn[i],4,dealerWide,f)==(size_t)dealerWide);
 assert(fread(dealerBias,4,dealerWide,f)==(size_t)dealerWide&&fread(dealerOut,4,dealerWide,f)==(size_t)dealerWide&&fread(&dealerLast,4,1,f)==1&&fgetc(f)==EOF);fclose(f);}
// The inputs beside the hidden layer: 8 for the lines left, 9 for the strength. All are smooth in s, through 0 too
static void dealerExtras(int lines,double s,float*x){
 x[0]=lines/130.f;x[1]=sqrtf(lines/130.f);x[2]=lines<12?lines/12.f:1;x[3]=lines>0;for(int k=0;k<4;k++)x[4+k]=lines%4==k;
 double t=asinh(s/.3);x[8]=t/4;for(int k=0;k<8;k++){double d=(t-(k-3.5)*1.2)/1.2;x[9+k]=exp(-d*d/2);}}
static float dealerSays(const float*hidden,int lines,double s){
 float h[256],e[EXTRAS],v=dealerLast;if(!dealerWide)return 0;memcpy(h,dealerBias,sizeof h);dealerExtras(lines,s,e);
 for(int i=0;i<INPUTS;i++){float a=i<HIDDENS?hidden[i]:e[i-HIDDENS];for(int j=0;j<dealerWide;j++)h[j]+=a*dealerIn[i][j];}
 for(int j=0;j<dealerWide;j++)v+=dealerOut[j]*h[j]/(1+expf(-h[j]));return v;}
static double dealerOdds(const double*w,double s,double*x,double*p){ // returns the mean square of x
 double mean=0,ms=0,top=-1e300,sum=0;for(int i=0;i<7;i++)mean+=w[i]/7;
 if(dealerLine)for(int i=0;i<7;i++)x[i]=s*(w[i]-mean);else{for(int i=0;i<7;i++)x[i]=0;pushClimb(w,s,x);} // from no push, so equal pieces keep equal odds
 for(int i=0;i<7;i++){ms+=x[i]*x[i]/7;if(x[i]>top)top=x[i];}for(int i=0;i<7;i++)sum+=p[i]=exp(x[i]-top);for(int i=0;i<7;i++)p[i]/=sum;return ms;}
