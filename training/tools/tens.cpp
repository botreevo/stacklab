// tens.cpp: with every piece known, can 100 pieces make ten Tetrises and end on an empty board?
// Build: g++ -O3 -march=native -o tens tools/tens.cpp      Run: ./tens PIECES WIDTH SEED SECONDS HEIGHTCAP, e.g. ./tens 100 500 21 50 20
// Deals: at least PIECES/10 I, an even number of T, an I last. Beam search, WIDTH boards a step, only four-line clears allowed.
// A solution is proof; a failure proves nothing. The first one is written to solPIECES_SEED.txt: piece, then its cells as column,row.
// Pieces: 0 I, 1 T, 2 O, 3 S, 4 Z, 5 J, 6 L. Slides under overhangs, no turning there. The score is hand-written and untuned.
// 23 December: 89 of the first 283 deals solved at the settings above (31.4%).
#include <bits/stdc++.h>
using namespace std;typedef uint16_t R;const int H=24;
struct S{R r[20];};struct C{uint64_t k;float s;int p;int8_t o,x,y;S b;};
struct O{int h,w;R m[4];};vector<O> P[7]; // m[0] is the bottom row, bit 0 is the leftmost column
void add(int p,vector<string> g){ // top row first
 O o;o.h=g.size();o.w=g[0].size();for(int i=0;i<4;i++)o.m[i]=0;for(int i=0;i<o.h;i++)for(int j=0;j<o.w;j++)if(g[o.h-1-i][j]=='#')o.m[i]|=1<<j;P[p].push_back(o);}
void init(){add(0,{"####"});add(0,{"#","#","#","#"});add(2,{"##","##"});
 vector<vector<string>> b={{"###",".#."},{".##","##."},{"##.",".##"},{"#..","###"},{"..#","###"}};int id[5]={1,3,4,5,6};
 for(int k=0;k<5;k++){auto g=b[k];int n=(k==1||k==2)?2:4;for(int t=0;t<n;t++){add(id[k],g);vector<string> z(g[0].size(),string(g.size(),'.'));for(size_t i=0;i<g.size();i++)for(size_t j=0;j<g[0].size();j++)z[j][g.size()-1-i]=g[i][j];g=z;}}}
int main(int c,char**v){init();int N=atoi(v[1]),W=atoi(v[2]);unsigned seed=atoi(v[3]);double lim=atof(v[4]);mt19937 r(seed),nz(seed+999);int CAP=atoi(v[5]);map<int,array<int,2>> by;int games=0,won=0;auto t0=chrono::steady_clock::now();vector<int> dead;string first;
 auto el=[&]{return chrono::duration<double>(chrono::steady_clock::now()-t0).count();};
 while(el()<lim){vector<int> q(N);int I,T;do{I=T=0;for(int i=0;i<N;i++){q[i]=i==N-1?0:r()%7;I+=q[i]==0;T+=q[i]==1;}}while(I<N/10||T%2);
  vector<int> Il(N+1,0);for(int i=N-1;i>=0;i--)Il[i]=Il[i+1]+(q[i]==0);
  vector<vector<array<int,4>>> tr;vector<C> cur(1),nx;memset(&cur[0],0,sizeof(C));int i=0;
  for(;i<N&&cur.size();i++){nx.clear();int left=N-1-i;
   for(int a=0;a<(int)cur.size();a++){const S&s=cur[a].b;int top=0,sum=0;R b[H+4]={0};for(int y=0;y<20;y++){b[y]=s.r[y];if(b[y])top=y+1;sum+=__builtin_popcount(b[y]);}
    for(int oi=0;oi<(int)P[q[i]].size();oi++){const O&o=P[q[i]][oi];int nxs=11-o.w;R reach=(1<<nxs)-1;
     auto valid=[&](int y){R m=0;for(int x=0;x<nxs;x++){bool ok=true;for(int j=0;j<o.h&&ok;j++)ok=!(b[y+j]&(o.m[j]<<x));if(ok)m|=1<<x;}return m;};
     R here=reach;for(int y=top;y>=0;y--){R below=y?valid(y-1):0;R rest=here&~below;
      for(R z=rest;z;z&=z-1){int x=__builtin_ctz(z);S n=s;R f[H+4];memcpy(f,b,sizeof f);for(int j=0;j<o.h;j++)f[y+j]|=o.m[j]<<x;int full=0;for(int j=0;j<o.h;j++)full+=f[y+j]==1023;
       int cells=sum+4;if(full){if(full!=4)continue;for(int j=y;j<H;j++)f[j]=f[j+4];for(int j=H;j<H+4;j++)f[j]=0;cells-=40;}
       int mx=0;for(int j=0;j<H;j++)if(f[j])mx=j+1;int t=(cells+4*left)/40;if(mx>min(CAP,4*t)||Il[i+1]<t)continue;
       for(int j=0;j<20;j++)n.r[j]=f[j];int h[10],holes=0;R cov=0;for(int j=0;j<10;j++)h[j]=0;for(int j=mx-1;j>=0;j--){holes+=__builtin_popcount(cov&~f[j]);R nw=f[j]&~cov;for(R u=nw;u;u&=u-1)h[__builtin_ctz(u)]=j+1;cov|=f[j];}
       float sc=4.f*holes;int zc=0;for(int j=1;j<10;j++)if(h[j]<h[zc])zc=j;int p=-1;for(int j=0;j<10;j++){if(j==zc)continue;if(p>=0){int d=abs(h[j]-h[p]);sc+=d<=1?d*.5f:d==2?2.f:d*d*.6f;}p=j;}if(zc>0&&zc<9)sc+=1.5f;sc+=.15f*mx+(nz()&1023)/700.f;
       uint64_t k=1469598103934665603ull;for(int j=0;j<20;j++)k=(k^n.r[j])*0x9E3779B97F4A7C15ull,k^=k>>29;
       C e;e.k=k;e.s=sc;e.p=a;e.o=oi;e.x=x;e.y=y;e.b=n;nx.push_back(e);}
      if(!y)break;here&=below;for(;;){R g=here|((here<<1|here>>1)&below);if(g==here)break;here=g;}if(!here)break;}}}
   vector<int> ix(nx.size());iota(ix.begin(),ix.end(),0);sort(ix.begin(),ix.end(),[&](int a,int b){return nx[a].k<nx[b].k;});ix.erase(unique(ix.begin(),ix.end(),[&](int a,int b){return nx[a].k==nx[b].k;}),ix.end());
   if((int)ix.size()>W){nth_element(ix.begin(),ix.begin()+W,ix.end(),[&](int a,int b){return nx[a].s<nx[b].s;});ix.resize(W);}
   vector<C> k2;k2.reserve(ix.size());vector<array<int,4>> l;for(int j:ix){k2.push_back(nx[j]);l.push_back({nx[j].p,nx[j].o,nx[j].x,nx[j].y});}tr.push_back(l);cur.swap(k2);}
  games++;{int g=min(I,20);by[g][1]++;by[g][0]+=(i==N&&cur.size());}if(i==N&&cur.size()){won++;if(first.empty()){int a=0;vector<string> m;for(int j=N-1;j>=0;j--){auto&e=tr[j][a];string t=to_string(q[j]);const O&o=P[q[j]][e[1]];for(int z=0;z<o.h;z++)for(int x=0;x<o.w;x++)if(o.m[z]>>x&1)t+=" "+to_string(e[2]+x)+","+to_string(e[3]+z);m.push_back(t);a=e[0];}for(int j=N-1;j>=0;j--)first+=m[j]+"\n";}}else dead.push_back(i);}
 printf("%d pieces, width %d: %d of %d solved (%.1f%%)",N,W,won,games,100.*won/games);if(dead.size()){sort(dead.begin(),dead.end());printf("  failures at piece: min %d median %d",dead[0],dead[dead.size()/2]);}printf("  cap %d\n   by long pieces:",CAP);for(auto&z:by)printf(" %d:%d/%d",z.first,z.second[0],z.second[1]);puts("");
 ofstream("sol"+to_string(N)+"_"+to_string(seed)+".txt")<<first;}
