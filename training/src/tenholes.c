/* Boards with holes: could each still be opened? PLAN.md, "How true is the shown chance on boards with holes?"
     tenholes LIMIT PREFIX...     PREFIX.boards and PREFIX.claims as src/tenreplay.c writes them. PREFIX.holes: four bytes a board, holes (at most 255), blocks lying over them (at most 255), Tetrises to make, verdict
   A hole: an empty cell that can't be reached from above the stack through empty cells sharing an edge.
   Verdict: 0 no hole; 1 not provably lost; 2 provably lost; 3 not settled within LIMIT steps; 4 can't be a ten by its cells or height alone.
   Provably lost: wells() and regions() of src/counted.h, for any number of Tetrises: the rows can't be parted into fours that touch by the time they go, each with an I upright in one column, so that every empty area left is a multiple of four cells.
   Rows touch now or once a four between them has gone. Fours in the empty rows over the stack alone change nothing, so they aren't tried. Failed states are remembered. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>
typedef uint64_t U;
static int areas(const int*e,const U*by,int h){int left[40];for(int y=0;y<h;y++)left[y]=e[y];
 for(int y=0;y<h;y++)while(left[y]){int p[40]={0},c=0;U todo=1ull<<y;p[y]=left[y]&-left[y];
  while(todo){int i=__builtin_ctzll(todo);todo&=todo-1;int t=p[i];for(int b=0;b!=t;){b=t;t|=(t<<1|t>>1)&left[i];}p[i]=t;for(U u=by[i]&~(1ull<<i);u;u&=u-1){int j=__builtin_ctzll(u),more=t&left[j]&~p[j];if(more)p[j]|=more,todo|=1ull<<j;}}
  for(int i=0;i<h;i++)c+=__builtin_popcount(p[i]),left[i]&=~p[i];if(c&3)return 0;}
 return 1;}
#define SEEN (1<<20)
static U seen[SEEN];static int kept,slot[SEEN/2];static long steps,limit;
static U mix(U z){z=(z^z>>30)*0xbf58476d1ce4e5b9ull;z=(z^z>>27)*0x94d049bb133111ebull;return z^z>>31;}
// rows at[0..k) are left, `full` of them (from the bottom of the board) aren't empty rows; h rows in all
static int parts(int*e,U*by,const int*at,int k,int high,int h){
 int stack=0;while(stack<k&&at[stack]<high)stack++;if(!stack)return areas(e,by,h);
 if(steps++>=limit)return 0;
 U key=0x1234;for(int y=0;y<h;y++)key=mix(key^(U)e[y]<<40^by[y]);for(int i=0;i<k;i++)key=mix(key+at[i]);key|=1;int s=key>>40&(SEEN-1);while(seen[s]){if(seen[s]==key)return 0;s=(s+1)&(SEEN-1);}
 if(kept<SEEN/2)seen[s]=key,slot[kept++]=s;
 for(int q=stack-1;q>=0;q--){if(q+3>=k)continue;int a=e[at[q]]&e[at[q+1]]&e[at[q+2]]&e[at[q+3]];if(!a)continue;int rest[40];for(int i=0,j=0;i<k;i++)if(i<q||i>q+3)rest[j++]=at[i];
  int x=q?at[q-1]:-1,y=q+4<k?at[q+4]:-1;U bx=0,b2=0;if(x>=0&&y>=0){bx=by[x];b2=by[y];by[x]|=1ull<<y;by[y]|=1ull<<x;}
  int ok=0;for(;a&&!ok;a&=a-1){int w=a&-a;for(int i=0;i<4;i++)e[at[q+i]]&=~w;ok=parts(e,by,rest,k-4,high,h);for(int i=0;i<4;i++)e[at[q+i]]|=w;}
  if(x>=0&&y>=0)by[x]=bx,by[y]=b2;if(ok)return 1;if(steps>=limit)return 0;}
 return 0;}
int main(int argc,char**argv){assert(argc>=3);limit=atol(argv[1]);
 for(int p=2;p<argc;p++){char name[600];snprintf(name,600,"%s.claims",argv[p]);FILE*c=fopen(name,"rb");snprintf(name,600,"%s.boards",argv[p]);FILE*f=fopen(name,"rb");snprintf(name,600,"%s.holes",argv[p]);FILE*o=fopen(name,"wb");assert(c&&f&&o);float q[3];uint16_t r[20];long n[16][5]={{0}},all=0;
  while(fread(q,4,3,c)==3&&fread(r,2,20,f)==20){all++;int cells=4*(int)q[0],high=0,e[40],holes=0,over=0;for(int y=0;y<20;y++)cells+=__builtin_popcount(r[y]);for(int y=0;y<40;y++){e[y]=y<20?~r[19-y]&1023:1023;if(e[y]!=1023)high=y+1;}
   int open[41];open[high]=1023;for(int y=0;y<high;y++)open[y]=0;for(int more=1;more;){more=0;for(int y=high-1;y>=0;y--){int t=open[y]|(open[y+1]&e[y])|(y?open[y-1]&e[y]:0);for(int b=0;b!=t;){b=t;t|=(t<<1|t>>1)&e[y];}if(t!=open[y])open[y]=t,more=1;}}
   for(int x=0;x<10;x++){int under=0;for(int y=0;y<high;y++){int g=e[y]>>x&1;if(g&&!(open[y]>>x&1))holes++,under=1;else if(!g&&under)over++;}}
   int m=cells/40,v=0;if(cells%40||m<1||m>10||high>4*m)v=4,m=m<0?0:m>15?15:m;else if(holes){U by[40];int at[40];for(int y=0;y<4*m;y++)by[y]=1ull<<y|(y?1ull<<(y-1):0)|(y<4*m-1?1ull<<(y+1):0),at[y]=y;steps=0;for(int i=0;i<kept;i++)seen[slot[i]]=0;kept=0;v=parts(e,by,at,4*m,high,4*m)?1:steps>=limit?3:2;}
   uint8_t w[4]={holes>255?255:holes,over>255?255:over,m,v};fwrite(w,1,4,o);n[m][v]++;}
  assert(!fclose(o));fclose(c);fclose(f);printf("%s %ld boards. Tetrises to make: no hole, could open, lost, not settled, no ten by cells\n",argv[p],all);for(int m=0;m<16;m++)if(n[m][0]+n[m][1]+n[m][2]+n[m][3]+n[m][4])printf(" %2d: %8ld %8ld %8ld %8ld %8ld\n",m,n[m][0],n[m][1],n[m][2],n[m][3],n[m][4]);fflush(stdout);}
 return 0;}
