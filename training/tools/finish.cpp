// ./finish K MODE [X]. K is how many pieces left to go back to; the last piece is always a known I.
//   MODE 0: only that is guaranteed. 1: an even number of Ts too. 2: the second-last piece is known to be X
//   (0 I, 1 T, 2 O, 3 S, 4 Z, 5 J, 6 L). 3: the player picks the second-last piece.
// Build: g++ -O3 -march=native -o finish finish.cpp. Check: ./finish 4 0 gives ceilings .1429, .0816, .0612.
// Limits: boards within 4 rows only, no turning under overhangs, and a guarantee of 10 or more Is is ignored.
// Best chance of finishing ten Tetrises with k pieces left, over every board that could still finish (4 rows, no line filled early).
#include <bits/stdc++.h>
using namespace std;typedef uint64_t U;
struct O{int p,h,w;int m[4];};vector<O> P; // I T O S Z J L
void add(int p,vector<string> g){O o{p,(int)g.size(),(int)g[0].size(),{0,0,0,0}};for(int i=0;i<o.h;i++)for(int j=0;j<o.w;j++)if(g[o.h-1-i][j]=='#')o.m[i]|=1<<j;P.push_back(o);}
void init(){add(0,{"####"});add(0,{"#","#","#","#"});add(2,{"##","##"});vector<vector<string>> b={{"###",".#."},{".##","##."},{"##.",".##"},{"#..","###"},{"..#","###"}};int id[5]={1,3,4,5,6};
 for(int k=0;k<5;k++){auto g=b[k];int n=(k==1||k==2)?2:4;for(int t=0;t<n;t++){add(id[k],g);vector<string> z(g[0].size(),string(g.size(),'.'));for(size_t i=0;i<g.size();i++)for(size_t j=0;j<g[0].size();j++)z[j][g.size()-1-i]=g[i][j];g=z;}}}
struct Pl{U c;int p,o,x,y;};vector<Pl> pl;U cell[19][12][10];// rows above 3 are free
bool fits(U b,int o,int y,int x){return y>=4||!(b&cell[o][y][x]);}
bool reach(U b,const Pl&q){ // rests, and can be brought in from above by drops and slides
 if(q.y>0&&fits(b,q.o,q.y-1,q.x))return false;const O&o=P[q.o];int n=11-o.w;int cur=(1<<n)-1;
 for(int y=3;y>=q.y;y--){int v=0;for(int x=0;x<n;x++)if(fits(b,q.o,y,x))v|=1<<x;cur&=v;for(;;){int g=(cur|cur<<1|cur>>1)&v;if(g==cur)break;cur=g;}if(!cur)return false;}
 return cur>>q.x&1;}
struct E{U b;float v;int p;};struct N{U b;float v;};
// Whether the cells still missing need an odd number of Ts, from their checkerboard colours.
int odd(U b){static const U A=[]{U a=0;for(int y=0;y<4;y++)for(int x=0;x<10;x++)if((x+y)&1)a|=1ull<<(y*10+x);return a;}();int e=__builtin_popcountll(A&~b&((1ull<<40)-1)),t=40-__builtin_popcountll(b);return abs(2*e-t)/2&1;}
int main(int c,char**v){init();int K=atoi(v[1]),mode=atoi(v[2]),X=c>3?atoi(v[3]):-1;
 for(size_t o=0;o<P.size();o++)for(int y=0;y<4;y++)for(int x=0;x<=10-P[o].w;x++){U m=0;for(int j=0;j<P[o].h&&y+j<4;j++)m|=(U)(P[o].m[j]<<x)<<((y+j)*10);cell[o][y][x]=m;if(y+P[o].h<=4)pl.push_back({m,P[o].p,(int)o,x,y});}
 double F[12][2]={{1,0}};for(int n=1;n<12;n++)for(int t=0;t<2;t++)F[n][t]=(6*F[n-1][t]+F[n-1][1-t])/7;
 const U full=(1ull<<40)-1;vector<N> L;for(int w=0;w<10;w++){U col=0;for(int y=0;y<4;y++)col|=1ull<<(y*10+w);L.push_back({full&~col,1});}
 for(int k=2;k<=K;k++){vector<E> e;for(auto&n:L)for(auto&q:pl)if((n.b&q.c)==q.c&&reach(n.b&~q.c,q))e.push_back({n.b&~q.c,n.v,q.p});
  sort(e.begin(),e.end(),[](const E&a,const E&b){return a.b!=b.b?a.b<b.b:a.p!=b.p?a.p<b.p:a.v>b.v;});vector<N>().swap(L);double best[2]={0,0};int outs=0;
  for(size_t i=0;i<e.size();){size_t j=i;double s=0;int t=odd(e[i].b),np=0,last=-1;for(;j<e.size()&&e[j].b==e[i].b;j++)if(e[j].p!=last){last=e[j].p;np++;double pr=mode==1?F[k-2][last==1?1-t:t]/7/F[k-1][t]:mode==2&&k==2?(last==X):1/7.;if(mode==3&&k==2)pr=1;s+=pr*e[j].v;}
   if(s>0){L.push_back({e[i].b,(float)s});outs=max(outs,np);best[t]=max(best[t],s);}i=j;}
  double cap=mode==1?F[k-1][0]*best[0]+F[k-1][1]*best[1]:max(best[0],best[1]);
  printf("mode %d X %d  left %d: boards %zu, most pieces that keep it alive %d, best even %.4f odd %.4f, ceiling %.4f\n",mode,X,k,L.size(),outs,best[0],best[1],cap);fflush(stdout);}
}
