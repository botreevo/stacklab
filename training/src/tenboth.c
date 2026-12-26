/* What networks say of the boards in a .claims and .boards pair (src/tenplay.c), and of their mirror images, for tools/tenshown.py.
     tenboth PREFIX OUT NET.bin...     PREFIX.claims and .boards. Nets with the clock on 340 (tools/tenturn.py for ten-ending-4)
   OUT: for every board and net five float32, chances x 12.25: the network's own word for the board, for its mirror image, then the average over the next piece of the best landing's word:
   for the board, for its mirror image, and with the larger of the two ways taken landing by landing. The averages are 0 above 20 to come or below 9. Own words can be over 1, as a wild claim is; averages too
   FAR=1: no averages. CAP=1: with 12 or more to come a claim over the cap, one way round, counts as the least a network can say. The cap is 1.5 times the highest claim on 3 million boards of played games, lucky ones included
   SIDE=1: only the way round that has the lower edge column where these nets' own empty one is, and the larger of both where the edges are level. All five are by that rule, so the first two are equal and so are the averages
   LAST=file adds a line of text for each net: over landings with one Tetris to make and 9 or 10 to come, how many, the sum of the larger claim, of the exact chance, and of the squared error. It needs TEN_TABLE
   Build as src/shared.c for TEN */
#include "zen.c"
#include <stdio.h>
static int rowBack(int r){int o=0;for(int i=0;i<10;i++)o|=(r>>i&1)<<(9-i);return o;}
static void columns(Board*b){for(int j=0;j<10;j++){b->cols[j]=0;for(int y=0;y<20;y++)b->cols[j]|=(b->rows[y]>>(9-j)&1)<<(19-y);}}
static void mirror(const Board*b,Board*m){*m=*b;for(int y=0;y<20;y++)m->rows[y]=rowBack(b->rows[y]);columns(m);}
static int dead(const Board*b,int n){if(b->finished)return 1;int h=maxHeight(b),cells=0;for(int y=20-h;y<20;y++)cells+=__builtin_popcount(b->rows[y]);int all=cells+4*n;return all%40||h>(all/40<4?4*(all/40):15)||all/40>n;}
static int capped;
static float cap(int n){static const float at[]={12,17,25,38,55,75,100},most[]={.15f,.09f,.055f,.035f,.0235f,.0155f,.0085f};if(n<12)return 1e9f;int i=0;while(i<5&&n>=at[i+1])i++;return most[i]*powf(most[i+1]/most[i],(n-at[i])/(at[i+1]-at[i]));}
static float says(const Board*b,int n,const Net*net,const Table*t){Board c=*b;c.horizon=n;Cache k;float z=forward(&c,net,t,&k);float v=12.25f*expf(fminf(10,fmaxf(-8,z))-10);return capped&&v>cap(n)?12.25f*expf(-18):v;}
static int edge(const Board*b,int j){int y=0;while(y<20&&!(b->rows[y]>>(9-j)&1))y++;return 20-y;} // how high the column is, 0 the left one
static float sided(const Board*b,const Board*m,int n,const Net*net,const Table*t){int d=edge(b,0)-edge(b,9);return d>0?says(b,n,net,t):d<0?says(m,n,net,t):fmaxf(says(b,n,net,t),says(m,n,net,t));}
int main(int argc,char**argv){
 assert(argc>=4);int nets=argc-3;Net*net=malloc(nets*sizeof*net);static Table t[8];assert(nets<=8);init(1);
 for(int k=0;k<nets;k++){FILE*f=fopen(argv[3+k],"rb");assert(f&&fread(net+k,sizeof*net,1,f)==1&&fgetc(f)==EOF);fclose(f);build(net+k,t+k);}
 char name[500];snprintf(name,500,"%s.claims",argv[1]);FILE*c=fopen(name,"rb");snprintf(name,500,"%s.boards",argv[1]);FILE*b=fopen(name,"rb");FILE*o=fopen(argv[2],"wb");assert(c&&b&&o);
 float q[3];uint16_t r[20];static float v[8][5];int far=getenv("FAR")!=0;capped=getenv("CAP")!=0;int side=getenv("SIDE")!=0;FILE*last=getenv("LAST")?fopen(getenv("LAST"),"w"):0;static double ends[8][4];if(last)tenSetup();
 while(fread(q,4,3,c)==3){
  assert(fread(r,2,20,b)==20);memset(v,0,sizeof v);int n=q[0];Board x={0},m;for(int y=0;y<20;y++)x.rows[y]=r[y];columns(&x);mirror(&x,&m);
  if(!dead(&x,n)){
   for(int k=0;k<nets;k++)if(side)v[k][0]=v[k][1]=sided(&x,&m,n,net+k,t+k);else v[k][0]=says(&x,n,net+k,t+k),v[k][1]=says(&m,n,net+k,t+k);
   if(!far&&n>=9&&n<=20)for(int p=0;p<7;p++){Board a[MAXC];int z=choices(&x,p,a);float top[8][3]={0};
    for(int i=0;i<z;i++)if(!dead(a+i,n-1)){mirror(a+i,&m);float known=-1;if(last&&(n==10||n==11)&&!tenKnown(a+i,n-1,&known))known=-1;
     for(int k=0;k<nets;k++){float s=side?sided(a+i,&m,n-1,net+k,t+k):says(a+i,n-1,net+k,t+k),w=side?s:says(&m,n-1,net+k,t+k);top[k][0]=fmaxf(top[k][0],s);top[k][1]=fmaxf(top[k][1],w);top[k][2]=fmaxf(top[k][2],fmaxf(s,w));if(known>=0){double e=12.25*known,z=fmaxf(s,w);ends[k][0]++;ends[k][1]+=z;ends[k][2]+=e;ends[k][3]+=(z-e)*(z-e);}}}
    for(int k=0;k<nets;k++)for(int i=0;i<3;i++)v[k][2+i]+=top[k][i]/7;}
  }
  fwrite(v,4,5*nets,o);
 }
 if(last)for(int k=0;k<nets;k++)fprintf(last,"%s,%.0f,%.6g,%.6g,%.6g\n",argv[3+k],ends[k][0],ends[k][1],ends[k][2],ends[k][3]);
 assert(!ferror(o)&&!fclose(o));
}
