// ./finishall K M [FILE]: as finish.cpp, for boards with up to M (at most 3) Tetrises still to make, by the game's own landings.
// Best chance of completing a perfect ten with k <= K pieces left, the last a known I, over every board that still could.
// FILE gets the table: for each k from 1, a uint64 count, then that many {two uint64 of board, float plain, float even T}, sorted.
// Build in training/: g++ -O3 -fopenmp -march=native -fpermissive -w -Isrc -o finishall tools/finishall.cpp
// Every row of such a board is still to go in a Tetris, so with m to make it has 40m-4k cells in at most 4m rows. Boards k from
// the end are found by taking a piece away from those k-1 from the end, or putting a Tetris back at any height. The value is
// then worked out forwards with choices() from board.h, turning under overhangs included. "even T" also guarantees an even
// number of T in the game; the T still owed must then have the parity that the empty cells' colours ask for.
#include "board.h"
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <cstdlib>
using namespace std;typedef unsigned __int128 U; // bit 10*y+x, y from the floor
struct N{U b;float plain,even;char m;};
struct S{uint64_t lo,hi;float plain,even;};static FILE*out;
static void save(vector<N>&L){if(!out)return;uint64_t n=L.size();fwrite(&n,8,1,out);for(auto&a:L){S s={(uint64_t)a.b,(uint64_t)(a.b>>64),a.plain,a.even};fwrite(&s,sizeof s,1,out);}}
static Board make(U b){Board a;memset(&a,0,sizeof a);for(int y=0;y<12;y++){int r=(int)(b>>(10*y))&1023;for(int x=0;x<10;x++)if(r>>x&1)flip(&a,19-y,x);}return a;}
static U key(const Board&a){U b=0;for(int y=0;y<12;y++){int r=a.rows[19-y],m=0;for(int x=0;x<10;x++)m|=(r>>(9-x)&1)<<x;b|=(U)m<<(10*y);}return b;}
static int count(U b){return __builtin_popcountll((uint64_t)b)+__builtin_popcountll((uint64_t)(b>>64));}
static int height(U b){int h=0;while(b){b>>=10;h++;}return h;}
static int odd(U b,int m){int e=0,t=0;for(int y=0;y<4*m;y++)for(int x=0;x<10;x++)if(!(b>>(10*y+x)&1)){t++;e+=(x+y)&1;}return abs(2*e-t)/2&1;}
int main(int c,char**v){
 initTables();int K=atoi(v[1]),M=atoi(v[2]);
 double F[40][2]={{1,0}};for(int n=1;n<40;n++)for(int t=0;t<2;t++)F[n][t]=(6*F[n-1][t]+F[n-1][1-t])/7;
 vector<N> L;for(int w=0;w<10;w++){U b=0;for(int y=0;y<4;y++)b|=(U)(1023&~(1<<w))<<(10*y);L.push_back({b,1,1,1});}
 vector<pair<int,vector<pair<int,int>>>> shapes;for(int s=0;s<28;s++)if(FIRST[s]==s%4){vector<pair<int,int>> q;int a=9,b=9;for(int i=0;i<4;i++){int y=3-CELLS[s*8+2*i],x=CELLS[s*8+2*i+1];q.push_back({y,x});a=min(a,y);b=min(b,x);}for(auto&z:q)z.first-=a,z.second-=b;shapes.push_back({s/4,q});}
 if(c>3)out=fopen(v[3],"wb");
 for(int k=2;k<=K;k++){
  auto less=[](const N&a,const N&b){return a.b<b.b;};sort(L.begin(),L.end(),less);save(L);vector<U> cand;
  for(auto&n:L){
   int h=4*n.m;for(auto&s:shapes)for(int y=0;y<h;y++)for(int x=0;x<10;x++){U z=0;bool ok=true;for(auto&q:s.second){if(y+q.first>=h||x+q.second>9){ok=false;break;}z|=(U)1<<(10*(y+q.first)+x+q.second);}if(ok&&(n.b&z)==z)cand.push_back(n.b&~z);}
   if(n.m<M)for(int y=0;y<=height(n.b);y++)for(int w=0;w<10;w++){U low=n.b&(((U)1<<(10*y))-1),mid=0;for(int i=0;i<4;i++)mid|=(U)(1023&~(1<<w))<<(10*(y+i));cand.push_back(low|mid|(n.b>>(10*y))<<(10*(y+4)));}
  }
  sort(cand.begin(),cand.end());cand.erase(unique(cand.begin(),cand.end()),cand.end());
  vector<N> G;double top[4][2]={};U best[4]={};long made[4]={},works[4][8]={};double split[4][2]={};
#pragma omp parallel for schedule(dynamic,1000)
  for(size_t at=0;at<cand.size();at++){U b=cand[at];
   int m=(count(b)+4*k)/40;if(height(b)>15)continue;Board a=make(b);Board o[MAXC];double p0=0,p1=0;int t=odd(b,m),good=0;
   for(int p=0;p<7;p++){int n=choices(&a,p,o);double x=0,y=0;for(int j=0;j<n;j++){if(o[j].finished)continue;int got=o[j].linesCleared;if(got&&got!=4)continue;U q=key(o[j]);if(maxHeight(o+j)>12)continue;N w={q,0,0,0};auto i=lower_bound(L.begin(),L.end(),w,less);if(i!=L.end()&&i->b==q){x=max(x,(double)i->plain);y=max(y,(double)i->even);}}
    good+=x>0;p0+=x/7;if(F[k-1][t]>0)p1+=y*F[k-2][p==6?1-t:t]/7/F[k-1][t];}
   if(p0<=0)continue;
#pragma omp critical
   {made[m]++;works[m][good]++;if(p0>top[m][0])top[m][0]=p0,best[m]=b;if(p1>split[m][t])split[m][t]=p1;G.push_back({b,(float)p0,(float)p1,(char)m});}
  }
  L.swap(G);
  for(int m=1;m<=M;m++)if(made[m]){printf("left %d, Tetrises to make %d: %ld boards, best %.4f, even T %.4f\n",k,m,made[m],top[m][0],F[k-1][0]*split[m][0]+F[k-1][1]*split[m][1]);printf("   boards by how many of the seven pieces keep it alive, 1 to 7:");for(int i=1;i<8;i++)printf(" %ld",works[m][i]);puts("");if(m>1&&k<=4)for(int y=4*m-1;y>=0;y--){printf("   ");for(int x=0;x<10;x++)putchar(best[m]>>(10*y+x)&1?'#':'.');puts("");}}
  fflush(stdout);
 }
 sort(L.begin(),L.end(),[](const N&a,const N&b){return a.b<b.b;});save(L);if(out)fclose(out);
}
