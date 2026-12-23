// tenshare.cpp: what share of 100-piece deals allow ten Tetrises ending on an empty board, if every piece is known?
//   g++ -O3 -march=native -o tenshare tools/tenshare.cpp
//   ./tenshare KIND FIRST LAST STEP WIDTH [TRIES] [IDS]     deals FIRST, FIRST+STEP, ... up to LAST, or those listed in the file IDS
// KIND 0 is any deal, 1 has an I last, 2 also has at least 10 I and an even number of T, and 3 also has no S or Z second last. A deal depends only on KIND and its number.
// All 400 cells have to go in ten four-line clears, so only those are allowed. A stack over 15 after a landing ends the game.
//
// Three answers for each deal:
//   ruled out, by proof. counts: an odd number of T (colour the board like a chessboard: only T is uneven, and a Tetris moves rows by 4), no
//     I last, or no way to time ten Tetrises: after n pieces t Tetrises need 40t <= 4n, a board of at most 135 cells left (15 rows, none full),
//     and an I for each. end: every board from which the last pieces could still finish is listed backwards, and the list runs out. The same between places where the counts leave
//     only an empty board
//   solved: a beam search of WIDTH boards a step found ten. Its moves go on the line, for tools/tenscheck.c to replay by the game's own rules
//   open: neither
// A line for each deal: kind,deal,I pieces,T pieces,answer (counts, end, solved, open),seconds,furthest piece,deal as digits,moves
// Pieces are 0-6 for IOJLSZT, as in board.h. A move is the four cells, as column and row from the bottom in base 36.
//
// With -DGUIDE and src/tenguide.c linked in, the ten player's own chance judges the boards, for the player named by PLAYER, and also:
//   BUDGET=n   opens the likeliest board found so far, wherever it is in the game, until ten is found or n boards have been valued. No beam
//   ENDS=0     leaves out the lists from the end
//   BEST=1     with BUDGET and KIND 4, goes on for the board with the best chance under the kinder ending, until it is 1. Then the column that says
//              whether an unsolved deal was searched to the end is that chance, and the boards valued are those valued when it was found
//   KIND 4 is a deal whose ending isn't fixed: 97 pieces, then two of any kind and an I. Solved means a board after 97 that can still make ten
//   two columns more, before the moves: boards valued, and 1 if an unsolved deal was searched to the end (which proves it impossible)
#include <bits/stdc++.h>
using namespace std;typedef uint16_t R;typedef uint64_t U;enum {N=100,Top=15,Rows=20};
struct B{R r[16];bool operator==(const B&o)const{return !memcmp(r,o.r,32);}};
static U hashOf(const B&b){U w[4];memcpy(w,b.r,32);U k=0x243F6A8885A308D3ull;for(int i=0;i<4;i++){k=(k^w[i])*0x9E3779B97F4A7C15ull;k^=k>>31;}return k;}
struct O{int h,w;R m[4];};static vector<O> P[7]; // m[0] is the bottom row, bit 0 the leftmost column
static void add(int p,vector<string> g){O o{(int)g.size(),(int)g[0].size(),{0}};for(int i=0;i<o.h;i++)for(int j=0;j<o.w;j++)if(g[o.h-1-i][j]=='#')o.m[i]|=1<<j;P[p].push_back(o);}
static void shapes(){vector<vector<string>> b={{"####"},{"##","##"},{"#..","###"},{"..#","###"},{".##","##."},{"##.",".##"},{"###",".#."}};int turns[]={2,1,4,4,2,2,4};
 for(int p=0;p<7;p++){auto g=b[p];for(int t=0;t<turns[p];t++){add(p,g);vector<string> z(g[0].size(),string(g.size(),'.'));for(size_t i=0;i<g.size();i++)for(size_t j=0;j<g[0].size();j++)z[j][g.size()-1-i]=g[i][j];g=z;}}}
// Where a piece can come to rest under an overhang, turning and sliding as the game allows: the closure in placements() of src/board.h. Bit y of
// got[turn][x+3] is the 4x4 grid's bottom row at height y-3.
static const int GRID[7][4]={{0x00F0,0x2222},{0x0660},{0x0E20,0x44C0,0x8E00,0x6440},{0x0E80,0xC440,0x2E00,0x4460},{0x06C0,0x4620},{0x0C60,0x2640},{0x0E40,0x4C40,0x4E00,0x4640}};
static const int TURNS[]={2,1,4,4,2,2,4};
struct Reach{uint32_t got[4][14],fits[4][14];};
static void reachAll(const B&b,int p,Reach&z){
 enum {Mask=0xffffff};uint32_t col[10]={0};for(int y=0;y<Top;y++)for(R u=b.r[y];u;u&=u-1)col[__builtin_ctz(u)]|=1u<<(y+3);memset(&z,0,sizeof z);
 for(int t=0;t<TURNS[p];t++)for(int x=-2;x<=9;x++){
  uint32_t no=0;for(int k=0;k<16&&no!=Mask;k++)if(GRID[p][t]>>(15-k)&1){int j=x+k%4,up=3-k/4;if(j<0||j>=10){no=Mask;break;}no|=((col[j]|7)>>up)&Mask;}
  z.fits[t][x+3]=Mask&~no;int top=no?32-__builtin_clz(no):0;z.got[t][x+3]=top>=24?0:Mask<<top&Mask;
 }
 for(bool more=true;more;){more=false;for(int t=0;t<TURNS[p];t++)for(int x=1;x<13;x++){uint32_t h=z.got[t][x],n=h|(z.fits[t][x]&(h>>1|z.got[t][x-1]|z.got[t][x+1]|z.got[(t+1)%TURNS[p]][x]|z.got[(t+TURNS[p]-1)%TURNS[p]][x]));if(n!=h){z.got[t][x]=n;more=true;}}}
}
static bool open_(const B&a,const O&o,int x,int y){for(int j=0;j<o.h;j++)for(int k=y+j;k<Top;k++)if(a.r[k]&(o.m[j]<<x))return false;return true;} // nothing above it
// The grid's cells as rows from its lowest cell: which of P's shapes is it?
static int8_t shapeOf[7][4],downOf[7][4],leftOf[7][4];
static void grids(){for(int p=0;p<7;p++)for(int t=0;t<TURNS[p];t++){int m[4]={0},lo=4,le=4;for(int k=0;k<16;k++)if(GRID[p][t]>>(15-k)&1){lo=min(lo,3-k/4);le=min(le,k%4);}for(int k=0;k<16;k++)if(GRID[p][t]>>(15-k)&1)m[3-k/4-lo]|=1<<(k%4-le);int f=-1;for(int i=0;i<(int)P[p].size();i++){bool same=true;for(int j=0;j<4;j++)same&=P[p][i].m[j]==m[j];if(same)f=i;}assert(f>=0);shapeOf[p][t]=f;downOf[p][t]=lo;leftOf[p][t]=le;}}
static bool gets(const B&a,int p,int oi,int x,int y){if(open_(a,P[p][oi],x,y))return true;Reach z;reachAll(a,p,z);for(int t=0;t<TURNS[p];t++)if(shapeOf[p][t]==oi&&z.got[t][x-leftOf[p][t]+3]>>(y-downOf[p][t]+3)&1)return true;return false;}
static U mix(U x){x+=0x9E3779B97F4A7C15ull;x=(x^x>>30)*0xBF58476D1CE4E5B9ull;x=(x^x>>27)*0x94D049BB133111EBull;return x^x>>31;}
static int q[N],after_[N+1]; // the deal, and how many I come at or after each place
static int Last=N,tLeft[N+1];static bool cut;static long valued; // pieces that are fixed, T at or after each place, whether the beam dropped a board
#ifdef GUIDE
extern "C" void guideSetup(char*);extern "C" float guide(const uint16_t*rows,int left);extern "C" float ending(const uint16_t*rows);static float best;
#endif
static int uneven(const B&b){int c=0;for(int y=0;y<Top;y++)c+=__builtin_popcount(b.r[y]&(y&1?0x2aa:0x155))-__builtin_popcount(b.r[y]&(y&1?0x155:0x2aa));return abs(c)/2;}
static void deal(int kind,int id){U s=mix(id*1000003ull+kind);for(;;){int I=0,T=0;for(int i=0;i<N;i++){s=mix(s);q[i]=kind&&i==N-1?0:(int)((unsigned __int128)s*7>>64);if(kind==3&&i==N-2){static const int five[]={0,1,2,3,6};q[i]=five[(int)((unsigned __int128)s*5>>64)];}I+=!q[i];T+=q[i]==6;}if(kind<2||kind==4||(I>=10&&T%2==0))break;}}
static bool can[N+1][12]; // can[n][t]: n pieces down and t Tetrises made can still end in ten, by the counts
static bool counts(){
 int T=0;for(int i=0;i<N;i++)T+=q[i]==6;if((T%2&&Last==N)||q[N-1])return false;tLeft[N]=0;for(int i=N-1;i>=0;i--)tLeft[i]=tLeft[i+1]+(i<Last?q[i]==6:i<N-1);after_[N]=0;for(int i=N-1;i>=0;i--)after_[i]=after_[i+1]+!q[i];
 auto fits=[](int n,int t){int c=4*n-40*t;return c>=0&&c<=135&&c<=36*(10-t);};memset(can,0,sizeof can);can[N][10]=1;
 for(int n=N-1;n>=0;n--)for(int t=0;t<=10;t++)can[n][t]=fits(n,t)&&(can[n+1][t]||((!q[n]||n>=Last)&&can[n+1][t+1]));
 return can[0][0];
}
static int cellsOf(const B&b){int c=0;for(int y=0;y<Top;y++)c+=__builtin_popcount(b.r[y]);return c;}
static int heightOf(const B&b){int h=Top;while(h&&!b.r[h-1])h--;return h;}
struct Hash{size_t operator()(const B&b)const{return hashOf(b);}};
// winning[n]: hashes of every board that can still finish once n pieces are down, sorted, or nothing where the list got too long. It's worked out
// backwards from the end, and afresh from any place where the counts leave only an empty board. A wrong match of hashes only keeps a board too many.
static vector<U> winning[N+1];
static bool endings(size_t most){ // false if a list runs out: then the deal is impossible
 for(auto&l:winning)l.clear();
 vector<B> now(1);memset(&now[0],0,sizeof(B));winning[N]={hashOf(now[0])};bool known=true;
 for(int n=N-1;n>=0;n--){
  vector<B> old,next;vector<U> seen;bool full=!known;
  if(known)for(int p=0;p<7&&!full;p++)if(n<Last||n==N-1?p==q[n]:true)for(const B&b:now){
   int c=cellsOf(b),t=(4*(n+1)-c)/40,h=heightOf(b); // t Tetrises made after piece n
   if(can[n][t])for(int oi=0;oi<(int)P[p].size();oi++)for(int y=0;y+P[p][oi].h<=h;y++)for(int x=0;x+P[p][oi].w<=10;x++){
    const O&o=P[p][oi];bool in=true;for(int j=0;j<o.h&&in;j++){R z=o.m[j]<<x;in=(b.r[y+j]&z)==z;}if(!in)continue;
    B a=b;for(int j=0;j<o.h;j++)a.r[y+j]^=o.m[j]<<x;bool rests=!y;for(int j=0;j<o.h&&!rests;j++)rests=y+j&&(a.r[y+j-1]&(o.m[j]<<x));if(rests&&gets(a,p,oi,x,y))old.push_back(a);
   }
   if(!p&&t&&can[n][t-1]&&h+4<=Top)for(int y=0;y<=h;y++)for(int x=0;x<10;x++){
    if(y&&!(b.r[y-1]>>x&1))continue;
    B a;memset(&a,0,sizeof a);for(int j=0;j<y;j++)a.r[j]=b.r[j];for(int j=0;j<4;j++)a.r[y+j]=1023^1<<x;for(int j=y;j<h;j++)a.r[j+4]=b.r[j];if(gets(a,0,1,x,y))old.push_back(a);
   }
   if(n<Last&&old.size()>most*3){full=true;break;}
  }
  if(!full){
   vector<pair<U,uint32_t>> k(old.size());for(size_t i=0;i<old.size();i++)k[i]={hashOf(old[i]),(uint32_t)i};sort(k.begin(),k.end());
   for(size_t i=0;i<k.size();i++)if(!i||k[i].first!=k[i-1].first){seen.push_back(k[i].first);next.push_back(old[k[i].second]);}
   if(seen.empty())return false;
   full=n<Last&&seen.size()>most;
  }
  known=!full;
  int only=0,at=0;for(int t=0;t<=10;t++)if(can[n][t]){only++;at=t;}
  if(only==1&&4*n==40*at){ // the board has to be empty here
   next.assign(1,B{});memset(&next[0],0,sizeof(B));U e=hashOf(next[0]);if(!full&&!binary_search(seen.begin(),seen.end(),e))return false;
   seen={e};known=true;
  }
  if(known){winning[n]=seen;now.swap(next);}
 }
 assert(winning[Last].size());return true;
}
struct Move{int32_t from;int8_t o,x,y,t;};struct Next{U k;float s;Move m;B b;};
static float w[]={4.f,.5f,2.f,.6f,1.5f,.15f,1.4f,3.f}; // hole, step of 1, of 2, of more (squared), well off the edge, height, noise, buried rows
static float judged(const B&b,int mx,mt19937&dice){
 int h[10]={0},holes=0,bad=0;R cov=0;for(int j=mx-1;j>=0;j--){R g=cov&~b.r[j];holes+=__builtin_popcount(g);bad+=g!=0;R nw=b.r[j]&~cov;for(R u=nw;u;u&=u-1)h[__builtin_ctz(u)]=j+1;cov|=b.r[j];}
 float s=w[0]*holes+w[7]*bad;int zc=0;for(int j=1;j<10;j++)if(h[j]<h[zc]||(j==9&&h[j]==h[zc]&&zc))zc=j;
 int p=-1;for(int j=0;j<10;j++){if(j==zc)continue;if(p>=0){int d=abs(h[j]-h[p]);s+=d<=1?d*w[1]:d==2?w[2]:d*d*w[3];}p=j;}
 return s+(zc>0&&zc<9?w[4]:0)+w[5]*mx+(dice()&1023)*(w[6]/1024);
}
static int furthest;
// Every board that piece i can leave and that isn't ruled out, added to nx.
static void landings(const B&s,int a,int made,int i,mt19937&dice,vector<Next>&nx){
   const vector<U>*end=winning[i+1].size()?&winning[i+1]:0;
   int top=heightOf(s);R b[Rows+4]={0};memcpy(b,s.r,Top*2);
   auto land=[&](int oi,int x,int y){
    const O&o=P[q[i]][oi];R f[Rows+4];memcpy(f,b,sizeof f);for(int j=0;j<o.h;j++)f[y+j]|=o.m[j]<<x;int full=0;for(int j=0;j<o.h;j++)full+=f[y+j]==1023;
    if(full&&full!=4)return;
    if(full)for(int j=y;j<Rows;j++)f[j]=f[j+4];
    int t=made+(full==4),mx=Rows;while(mx&&!f[mx-1])mx--;
    if(!can[i+1][t]||mx>min((int)Top,4*(10-t)))return;
    Next e;memset(&e.b,0,sizeof e.b);memcpy(e.b.r,f,Top*2);e.k=hashOf(e.b);if(end&&!binary_search(end->begin(),end->end(),e.k))return;
    if(tLeft[i+1]<uneven(e.b))return;
#ifndef GUIDE
    e.s=judged(e.b,mx,dice);
#endif
    e.m={a,(int8_t)oi,(int8_t)x,(int8_t)y,(int8_t)t};nx.push_back(e);
   };
   R cover=0;bool over=false;for(int y=top-1;y>=0;y--){over|=(cover&~b[y])!=0;cover|=b[y];}
   if(over){Reach z;int p=q[i];reachAll(s,p,z);for(int t=0;t<TURNS[p];t++)for(int x=0;x<14;x++)for(uint32_t u=z.got[t][x]&~(z.fits[t][x]<<1);u;u&=u-1){int y=__builtin_ctz(u)-3+downOf[p][t];if(y>=0)land(shapeOf[p][t],x-3+leftOf[p][t],y);}}
   else for(int oi=0;oi<(int)P[q[i]].size();oi++){
    const O&o=P[q[i]][oi];for(int x=0;x+o.w<=10;x++){int y=0;for(int j=0;j<o.h;j++)for(int k=top-1;k>=0;k--)if(b[k]&(o.m[j]<<x)){y=max(y,k+1-j);break;}land(oi,x,y);}
   }
}
static string cellsAt(int p,int oi,int x,int y){string l;const O&o=P[p][oi];for(int j=0;j<o.h;j++)for(int k=0;k<o.w;k++)if(o.m[j]>>k&1){l+="0123456789"[x+k];l+="0123456789abcdefghijklmn"[y+j];}return l;}
struct Seek{U k;B b;int32_t from;int8_t o,x,y,t;uint8_t n;};
static bool beam(int width,unsigned seed,string&moves){
 static vector<Next> nx,cur,keep;static vector<vector<Move>> trail;trail.clear();mt19937 dice(seed);cur.assign(1,Next{});memset(&cur[0],0,sizeof(Next));
 for(int i=0;i<Last;i++){
  nx.clear();
  for(int a=0;a<(int)cur.size();a++){
   landings(cur[a].b,a,cur[a].m.t,i,dice,nx);
  }
  if(nx.empty()){furthest=max(furthest,i);return false;}
  // distinct boards, then an equal share of the width for each number of Tetrises made, and what one leaves the others take
  static vector<uint32_t> ix;ix.resize(nx.size());iota(ix.begin(),ix.end(),0);sort(ix.begin(),ix.end(),[&](uint32_t a,uint32_t b){return nx[a].k<nx[b].k;});ix.erase(unique(ix.begin(),ix.end(),[&](uint32_t a,uint32_t b){return nx[a].k==nx[b].k;}),ix.end());
#ifdef GUIDE
  {size_t k=0;for(uint32_t j:ix){float v=i+1==Last?1:guide(nx[j].b.r,N-i-1);valued++;nx[j].s=-v;if(v>0)ix[k++]=j;}ix.resize(k);if(!k){furthest=max(furthest,i);return false;}}
  if((int)ix.size()>width){cut=true;nth_element(ix.begin(),ix.begin()+width,ix.end(),[&](uint32_t a,uint32_t b){return nx[a].s<nx[b].s;});ix.resize(width);}
#endif
  if((int)ix.size()>width){
   vector<uint32_t> g[11],out;for(uint32_t j:ix)g[(int)nx[j].m.t].push_back(j);vector<int> by;for(int t=0;t<=10;t++)if(g[t].size())by.push_back(t);sort(by.begin(),by.end(),[&](int a,int b){return g[a].size()<g[b].size();});
   int room=width,left=by.size();for(int t:by){int take=min<int>(g[t].size(),room/left);if(take<(int)g[t].size())nth_element(g[t].begin(),g[t].begin()+take,g[t].end(),[&](uint32_t a,uint32_t b){return nx[a].s<nx[b].s;});out.insert(out.end(),g[t].begin(),g[t].begin()+take);room-=take;left--;}
   ix.swap(out);
  }
  keep.clear();trail.emplace_back();for(uint32_t j:ix){keep.push_back(nx[j]);trail.back().push_back(nx[j].m);}cur.swap(keep);
 }
 furthest=Last;moves.clear();vector<string> l(Last);int a=0;for(int i=Last-1;i>=0;i--){Move e=trail[i][a];l[i]=cellsAt(q[i],e.o,e.x,e.y);a=e.from;}
 for(auto&s:l)moves+=s;return true;
}
#ifdef GUIDE
// The likeliest board first. Equal boards after the same piece are opened once.
static bool likeliest(long budget,string&moves){
 static const bool on=getenv("BEST")&&Last<N;long at_=0;best=0;
 static vector<Seek> all;static vector<Next> nx;static mt19937 dice;static unordered_set<U> seen;all.clear();seen.clear();priority_queue<pair<float,int32_t>> open;
 all.push_back({});open.push({1,0});
 while(open.size()&&valued<budget){
  int at=open.top().second;open.pop();Seek s=all[at];nx.clear();landings(s.b,at,s.t,s.n,dice,nx);
  for(const Next&e:nx){
   if(!seen.insert(mix(e.k+s.n)).second)continue;
   bool done=s.n+1==Last;float v=done?1:guide(e.b.r,N-s.n-1);valued++;if(v<=0)continue;
   all.push_back({e.k,e.b,at,e.m.o,e.m.x,e.m.y,e.m.t,(uint8_t)(s.n+1)});furthest=max(furthest,s.n+1);
   if(done){if(on){float c=ending(e.b.r);all.pop_back();if(c<=best)continue;best=c;at_=valued;all.push_back({e.k,e.b,at,e.m.o,e.m.x,e.m.y,e.m.t,(uint8_t)(s.n+1)});}moves.clear();vector<string> l(Last);for(int a=all.size()-1;a;a=all[a].from)l[all[a].n-1]=cellsAt(q[all[a].n-1],all[a].o,all[a].x,all[a].y);for(auto&x:l)moves+=x;if(on&&best<.9999f){all.pop_back();continue;}return true;}
   open.push({v,(int32_t)all.size()-1});
  }
 }
 cut=open.size()>0;if(best>0)valued=at_;return best>0;
}
#endif
int main(int c,char**v){
 assert(c>=6);shapes();grids();int kind=atoi(v[1]);if(kind==4)Last=N-3;int width=atoi(v[5]),tries=c>6?atoi(v[6]):1;vector<int> ids;
 if(c>7){ifstream f(v[7]);int x;while(f>>x)ids.push_back(x);}else for(int i=atoi(v[2]);i<=atoi(v[3]);i+=atoi(v[4]))ids.push_back(i);
 if(c>7){vector<int> k;for(size_t i=atoi(v[2]);i<ids.size();i+=atoi(v[4]))k.push_back(ids[i]);ids=k;}
 if(getenv("W")){stringstream s(getenv("W"));for(float&x:w)s>>x;} 
#ifdef GUIDE
 guideSetup(getenv("PLAYER"));
#endif
 size_t most=getenv("ENDS")?atol(getenv("ENDS")):300000;
 for(int id:ids){
  auto t0=chrono::steady_clock::now();deal(kind,id);furthest=0;cut=false;valued=0;
#ifdef GUIDE
  best=0;
#endif
 string answer="counts",moves="-";
  if(counts()){answer="end";if(endings(most)){answer="open";
#ifdef GUIDE
   if(getenv("BUDGET")){if(likeliest(atol(getenv("BUDGET")),moves))answer="solved";}else
#endif
   for(int k=0;k<tries;k++)if(beam(width,id*31+k,moves)){answer="solved";break;}}}
  int I=0,T=0;string d;for(int i=0;i<Last;i++){I+=!q[i];T+=q[i]==6;d+=char('0'+q[i]);}
  #ifdef GUIDE
  moves=to_string(valued)+","+(best>0?to_string(best):answer=="open"&&!cut?"1":"0")+","+moves;
#endif
  printf("%d,%d,%d,%d,%s,%.2f,%d,%s,%s\n",kind,id,I,T,answer.c_str(),chrono::duration<double>(chrono::steady_clock::now()-t0).count(),furthest,d.c_str(),moves.c_str());fflush(stdout);
 }
}
