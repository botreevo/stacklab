/* Counts on a board that a network of rows and columns can hardly make: do they explain what it gets wrong? (PLAN.md, "What our networks can't see")
     tenscreen MODEL ONE_IN LESSONS OUT     LESSONS from src/tenleaves.c with PLAYS. One position in ONE_IN is taken, by its place in the file.
   OUT.leaf: Feats int8 for each board at the end of a landing's look (49 a landing); OUT.own: its value over 49 by the network of the lessons, over the position's mean, float32; OUT.gap: for each landing its position, weight, and the two halves of its playouts over the same mean, float32; OUT.names: the counts, a line each, with their group
   Rows go in fours from the bottom and m is the Tetrises to make, so 4m rows are to be filled. Built as src/tentime.c */
#define TENPLAY_MAIN
#include "tenplay.c"
#include "tenleaves.h"
#include "tenproof.h"
static char names[200][24];static int8_t f[200];static int nf;
static void put(const char*group,const char*name,int i,int v){if(!names[nf][0]){if(i>=0)snprintf(names[nf],24,"%s,%s%d",group,name,i);else snprintf(names[nf],24,"%s,%s",group,name);}f[nf++]=v<-127?-127:v>127?127:v;}
static int areasOf(const int*e,int h,int*size){int left[40],n=0;memcpy(left,e,h*sizeof*e);for(int y=0;y<h;y++)while(left[y]){int p[40]={0},c=0;p[y]=left[y]&-left[y];for(int more=1;more;){more=0;for(int i=0;i<h;i++){int t=p[i]|((i?p[i-1]:0)&left[i])|((i<h-1?p[i+1]:0)&left[i]);for(int b=0;b!=t;){b=t;t|=(t<<1|t>>1)&left[i];}if(t!=p[i])p[i]=t,more=1;}}for(int i=0;i<h;i++)c+=__builtin_popcount(p[i]),left[i]&=~p[i];if(n<30)size[n++]=c;}return n;}
static int with(const uint16_t*rows,int n,int c){ // is there an order in which the lowest four go by a bar in column c?
 int high=0,r[40]={0},e[40],cov[40]={0},no[40]={0},at[40],cells=4*n;uint64_t by[40];for(int y=0;y<20;y++){cells+=__builtin_popcount(rows[y]);r[y]=rows[19-y];if(r[y])high=y+1;}int m=cells/40;proofGaveUp=0;
 for(int y=0;y<4;y++){if(r[y]>>c&1)return 0;no[y]=1023&~(1<<c);}
 for(int y=0;y<40;y++)e[y]=~r[y]&1023;for(int y=0;y<4*m;y++)by[y]=1ull<<y|(y?1ull<<(y-1):0)|(y<4*m-1?1ull<<(y+1):0),at[y]=y;
 for(int i=0;i<proofKept;i++)proofSeen[proofSlot[i]]=0;proofKept=0;proofSteps=0;return proofParts_(r,e,cov,by,no,at,4*m,high,4*m);}
static void counts(const uint16_t*rows,int n,float own){
 nf=0;int r[40]={0},e[40],h[10]={0},cells=4*n,high=0;for(int y=0;y<20;y++){r[y]=rows[19-y];cells+=__builtin_popcount(r[y]);if(r[y])high=y+1;for(int x=0;x<10;x++)if(r[y]>>x&1)h[x]=y+1;}for(int y=0;y<40;y++)e[y]=~r[y]&1023;int m=cells/40,H=4*m;
 // what a network sees well enough: a check that the gain isn't just a second look
 put("plain","make",-1,m);put("plain","come",-1,n);put("plain","log",-1,(int)(4*log(own*1e-5)));for(int x=0;x<10;x++)put("plain","height",x,h[x]);int buried=0,steps=0,turns=0;for(int x=0;x<10;x++){for(int y=0;y<h[x];y++)buried+=e[y]>>x&1;if(x)steps+=abs(h[x]-h[x-1]);}for(int y=0;y<high;y++)turns+=__builtin_popcount((r[y]^r[y]<<1)&1022);put("plain","buried",-1,buried);put("plain","steps",-1,steps);put("plain","turns",-1,turns);put("plain","top",-1,high);
 // empty areas in the 4m rows, with column 0 (the well's, on the right) left out and in, and up to the stack's top only
 {int size[30],w[40];for(int k=0;k<2;k++){for(int y=0;y<H;y++)w[y]=e[y]&(k?1023:1022);int a=areasOf(w,H,size),odd=0,small=99,closed=0;for(int i=0;i<a;i++){odd+=(size[i]&3)!=0;if(size[i]<small)small=size[i];}closed=a-1;put("areas",k?"many_all":"many",-1,closed);put("areas",k?"odd_all":"odd",-1,odd);put("areas",k?"small_all":"small",-1,small>40?40:small);}
  for(int k=0;k<4;k++){int c=0;for(int y=4*k;y<4*k+4&&y<H;y++)c+=__builtin_popcount(e[y]);if(4*k<high)c-=4;put("fours","empty",k,k<m&&4*k<high?c:-1);put("fours","mod",k,k<m&&4*k<high?c&3:-1);}
  int c=0;for(int y=0;y<high;y++)c+=__builtin_popcount(e[y]&1022);put("fours","under_top_mod",-1,c&3);}
 // chessboard colours and stripes of the blocks there are. A T is the only piece that changes the balance of the colours, by two
 {int d=0,col=0,row=0,low=0;for(int y=0;y<high;y++)for(int x=0;x<10;x++)if(r[y]>>x&1){int s=(x+y)&1?1:-1;d+=s;if(y<4)low+=s;col+=x&1?1:-1;row+=y&1?1:-1;}put("colours","chess",-1,abs(d));put("colours","chess_half_mod",-1,(abs(d)/2)&1);put("colours","chess_low",-1,abs(low));put("colours","across",-1,abs(col));put("colours","across_mod",-1,(col&7)/2);put("colours","up",-1,abs(row));put("colours","up_mod",-1,(row&7)/2);}
 // the proof's orders: columns in which the lowest four can go, first fours there are, lost for sure
 proofLimit=300;proofParts=15;int lost=provenLost(rows,n),ways=0,sum=0;long took=proofSteps;put("orders","lost",-1,lost);int gave=0;for(int c=0;c<10;c++){int w=lost?0:with(rows,n,c);if(w&&proofGaveUp)gave++;ways+=w>0;put("orders","column",c,w);if(w)sum+=c;}put("orders","columns",-1,ways);put("orders","unsure",-1,gave);{int z=0;while(took>>z)z++;put("orders","steps",-1,z);}
 {int first=0,top=0;for(int q=0;q<high;q++){int a=e[q]&e[q+1]&e[q+2]&e[q+3]&e[q+4]&e[q+5]&e[q+6];if(q)a&=1023;first+=__builtin_popcount(a)>0;if(a)top=q;}put("orders","fours",-1,first);}
 // bars: tricks a bar would make now, rows full but for one, and how deep the well's floor is
 {int now=0,one=0,run=0,best=0,at=-1;for(int q=0;q+3<high;q++){int a=e[q];if(!(a&(a-1))&&e[q+1]==a&&e[q+2]==a&&e[q+3]==a&&(!q||r[q-1]&a)){int over=0;for(int y=q+4;y<high;y++)over|=r[y]&a;now+=!over;}}for(int y=0;y<high;y++){int o=e[y]&&!(e[y]&(e[y]-1))&&(e[y]&1);one+=o;run=o?run+1:0;if(run>best)best=run,at=y-run+1;}put("bars","now",-1,now);put("bars","one_short",-1,one);put("bars","run",-1,best);put("bars","run_mod",-1,best&3);put("bars","from_mod",-1,at<0?-1:at&3);int floor=h[0];put("bars","well_floor",-1,floor);put("bars","well_floor_mod",-1,floor&3);}
}
int main(int argc,char**argv){assert(argc==5);char*g[]={0,0,argv[1]};setup(3,g);tenSetup();int one=atoi(argv[2]);char name[600];FILE*l=fopen(argv[3],"rb");snprintf(name,600,"%s.plays",argv[3]);FILE*p=fopen(name,"rb");FILE*o[4];for(int i=0;i<4;i++){snprintf(name,600,"%s.%s",argv[4],(char*[]){"leaf","own","gap","names"}[i]);o[i]=fopen(name,"wb");assert(o[i]);}assert(l&&p);
 static Landing x[8];float y[8][2];long at=0,kept=0;while(fread(x,sizeof*x,1,l)==1){int m=x->many;assert(m<=8&&(m<2||fread(x+1,sizeof*x,m-1,l)==(size_t)m-1)&&fread(y,8,m,p)==(size_t)m);if(at++%one)continue;int marked=0;double S=0;for(int i=0;i<m;i++){marked|=x[i].leaf[0].unused;for(int j=0;j<49;j++)S+=x[i].leaf[j].own/49/m;}if((marked&&!getenv("ANY"))||S<=0)continue;kept++;
  for(int i=0;i<m;i++){float q[5]={kept-1,x->weight,y[i][0]/S,y[i][1]/S,x->come};fwrite(q,4,5,o[2]);for(int j=0;j<49;j++){Leaf*z=x[i].leaf+j;float v=z->own/49/S;fwrite(&v,4,1,o[1]);if(z->left>0&&z->own>0)counts(z->rows,z->left,z->own);else{if(!nf){uint16_t none[20]={0};counts(none,100,1);}memset(f,0,sizeof f);f[0]=-1;}fwrite(f,1,nf,o[0]);}}}
 for(int i=0;i<nf;i++)fprintf(o[3],"%s\n",names[i]);for(int i=0;i<4;i++)assert(!fclose(o[i]));fprintf(stderr,"%ld positions, %ld kept, %d counts\n",at,kept,nf);return 0;}
