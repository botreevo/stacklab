// SEES=n adds a second reading of the board to the row-and-column shape: SEEN inputs, UNITS units on them, and those units into the hidden sums.
// SEES=1: hand-made numbers about holes, column by column. SEES=2: the 200 cells as they are, so that any far-apart cells can meet in one unit.
// Weights out of the units come last in the model file. At 0 the network plays as without them: tools/sees.py makes such a start from an ordinary one.
#ifndef UNITS
#define UNITS 64
#endif
#if DELTA!=2 || SWIFT || DEEP || SYM || THREADS>1
#error "SEES needs DELTA=2, without SWIFT, DEEP, SYM or THREADS"
#endif
#if SEES==1
enum {Seen=88};
static void sees(const Board *b,float *v){
 int h[10],missing[20],ready[20],deep=0,most=0,holed=0,all=0,open=0;memset(v,0,Seen*sizeof *v);
 for(int y=0;y<20;y++){missing[y]=10-__builtin_popcount(b->rows[y]);ready[y]=(b->rows[y]>>1)==511;open+=ready[y];} // ready: only the right column is empty
 for(int x=0;x<10;x++){int y=0;while(y<20&&!(b->rows[y]>>(9-x)&1))y++;h[x]=20-y;most=h[x]>most?h[x]:most;}
 for(int y=0;y<20;y++){int n=0;for(int x=0;x<10;x++)n+=20-y<h[x]&&!(b->rows[y]>>(9-x)&1);all+=n;holed+=n>0;if(n&&!deep)deep=20-y;}
 for(int x=0;x<10;x++){
  float *f=v+8*x;int top=20-h[x],y=top;f[0]=h[x]/10.f;
  while(y<20&&b->rows[y]>>(9-x)&1)y++;
  if(y==20)continue; // no hole in this column
  int holes=0,work=0,near=0,over=0;for(int i=y;i<20;i++)holes+=!(b->rows[i]>>(9-x)&1);
  for(int i=top;i<y;i++){work+=missing[i];near+=ready[i];} // the rows to clear before the highest hole opens
  for(int i=0;i<top;i++)over+=missing[i]<10; // rows above the column that others reach
  f[1]=1;f[2]=holes/3.f;f[3]=(y-top)/4.f;f[4]=work/10.f;f[5]=near/4.f;f[6]=(20-y)/10.f;f[7]=over/4.f;
 }
 int low=0,run=0;for(int y=19;y>=0;y--){if(ready[y]){if(20-y>deep)low++;}} // ready rows above the highest hole
 for(int y=20-most;y<20&&!ready[y];y++)run++; // rows on top that aren't ready
 v[80]=all/4.f;v[81]=holed/3.f;v[82]=deep/10.f;v[83]=open/4.f;v[84]=low/4.f;v[85]=run/4.f;v[86]=most/10.f;v[87]=b->horizon/340.f;
}
#else
enum {Seen=201};
static void sees(const Board *b,float *v){for(int y=0;y<20;y++)for(int x=0;x<10;x++)v[10*y+x]=b->rows[y]>>(9-x)&1;v[200]=b->horizon/340.f;}
#endif
