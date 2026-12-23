// Checks that a way of dealing the end of the game leaves perfect play alone. Not part of the page.
//
//   g++ -O3 -march=native -fopenmp -std=c++17 -o tree tree.cpp && ./tree 5 4 3 > sample.jsonl && node tree-check.js sample.jsonl
//
// The arguments are how many pieces from the end to go back with one, two and three tricks still wanted. Progress and results go to stderr.
//
// It builds every board from which a myth is still possible with that many pieces left, working back from the empty board. The cells left are
// exactly those of full rows, four for each trick, so nothing may go above them and nothing but four rows at once may clear. Perfect play is
// the placement with the best chance of a myth, for each board and piece, when every type is as likely as the others and the last piece is
// long. For each policy it works that out again and compares the whole set of best placements, ties included.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <parallel/algorithm>
#include <random>
#include <string>
#include <vector>
using namespace std;
typedef unsigned __int128 Bits; // cell (y from the floor, column j) at bit y*10+j
typedef uint64_t u64;
const int MOST=3,DEEP=8;
const int GRIDS[7][4]={{0x00F0,0x2222},{0x0660},{0x0E20,0x44C0,0x8E00,0x6440},{0x0E80,0xC440,0x2E00,0x4460},{0x06C0,0x4620},{0x0C60,0x2640},{0x0E40,0x4C40,0x4E00,0x4640}},TURNS[7]={2,1,4,4,2,2,4};
int CELL[7][4][4][2];
const Bits ONE=1,ROW=1023;

// ---------------------------------------------------------------- moves, as rules.js has them: fall a row, slide a column, turn in place
int landings(Bits b,int high,int p,Bits*out){ // only those wholly within the lowest `high` rows
  uint32_t cols[10]={};for(int y=0;y<high;y++)for(int j=0;j<10;j++)if(b>>(y*10+j)&1)cols[j]|=1u<<y;
  uint32_t open[4][14]={},reach[4][14]={};int T=TURNS[p]; // a bit for each row the grid's top can be at, 19-row, with room above the board
  for(int t=0;t<T;t++)for(int c=-2;c<10;c++){uint32_t no=0;for(auto&x:CELL[p][t]){int j=c+x[1];if(j<0||j>9){no=0xffffff;break;}no|=cols[j]<<x[0]|((1u<<x[0])-1);}
    open[t][c+3]=0xffffff&~no;int top=no?32-__builtin_clz(no):0;reach[t][c+3]=0xffffffu<<top&0xffffff;}
  for(bool more=true;more;){more=false;for(int t=0;t<T;t++)for(int k=1;k<13;k++){uint32_t o=open[t][k];if(!o)continue;uint32_t was=reach[t][k],r=was;
    for(;;){uint32_t n=r|(o&(r>>1));if(n==r)break;r=n;}
    r|=o&(reach[t][k-1]|reach[t][k+1]|reach[(t+1)%T][k]|reach[(t+T-1)%T][k]);if(r!=was){reach[t][k]=r;more=true;}}}
  int n=0;for(int t=0;t<T;t++)for(int k=1;k<13;k++){uint32_t rest=reach[t][k]&~(open[t][k]<<1);while(rest){int y=__builtin_ctz(rest);rest&=rest-1;Bits m=0;bool in=true;
    for(auto&x:CELL[p][t]){int at=y-x[0];if(at>=high){in=false;break;}m|=ONE<<(at*10+k-3+x[1]);}if(in)out[n++]=m;}}
  return n;}
// Full rows taken out. Returns how many.
int cleared(Bits&b,int high){int n=0;Bits r=0;int to=0;for(int y=0;y<high;y++){Bits w=b>>(y*10)&ROW;if(w==ROW)n++;else r|=w<<(10*to++);}b=r;return n;}

// ---------------------------------------------------------------- policies: the odds of each type before it is dealt
double table_[DEEP+1][MOST+1][2]; // as chance() in rules.js
double chance(int n,int k,int t,bool longs,bool evens){if(!longs)k=0;return table_[n][k][t]+(evens?0:table_[n][k][1-t]);}
struct Policy{const char*name;bool longs,evens;int finish;}; // finish: 0 none, 1 piece 99 only, 2 the pruning rule, 3 as ?finish=3, 4 pruning unless two long pieces are owed
const Policy POLICIES[]={{"even odds, last piece long",false,false,0},{"finish=2 as it was: piece 99 only",false,false,1},{"pruning 6, 6 and 3",false,false,2},{"finish=3",false,false,3},
 {"pruning, even Ts on (then only 2 left is pruned)",false,true,2},{"pruning, 10 long pieces on",true,false,2},{"even Ts only",false,true,0},{"10 long pieces only",true,false,0},{"both, as the normal game",true,true,0},
 {"pruning, 10 long on, also when one is owed",true,false,4}};
const int P=sizeof POLICIES/sizeof*POLICIES;
// left: pieces to come, this one included. short_: long pieces still owed before the last. odd: whether the Ts so far are odd. works: the types that keep a myth possible.
void odds(const Policy&q,int left,int short_,int odd,int works,double*out){
  int c=__builtin_popcount(works);if(left==1){for(int p=0;p<7;p++)out[p]=p==0;return;}
  if((q.finish&&left==2)||(q.finish==3&&left==3)){for(int p=0;p<7;p++)out[p]=works>>p&1?1./c:0;return;}
  if(left==3&&!q.evens&&(q.finish==2?!(q.longs&&short_):q.finish==4&&short_<2)){for(int p=0;p<7;p++)out[p]=works>>p&1?(c>4?1./c:.25):c<4?(1-c/4.)/(7-c):0;return;}
  double sum=0;for(int p=0;p<7;p++){int f=left-2;sum+=out[p]=q.longs||q.evens?chance(f,max(0,short_-(p==0)),p==6?1-odd:odd,q.longs,q.evens):1;}
  for(int p=0;p<7;p++)out[p]/=sum;}
int oddTs(Bits b,int high){int d=0;for(int y=0;y<high;y++)for(int j=0;j<10;j++)if(b>>(y*10+j)&1)d+=(y+j)&1?1:-1;return abs(d)/2&1;} // a T covers three cells of one colour, every other piece two of each

// ---------------------------------------------------------------- the tree
struct Level{vector<Bits>boards;vector<u64>ways;vector<uint8_t>works;vector<double>value;}; // ways: sequences a perfect player ends in a myth, of 7 for each piece but the last
Level tree[MOST+1][DEEP+1];
long find(const Level&l,Bits b){auto i=lower_bound(l.boards.begin(),l.boards.end(),b);return i!=l.boards.end()&&*i==b?i-l.boards.begin():-1;}
struct Child{int need;long at;};
Child child(Bits b,Bits m,int need,int left){Bits r=b|m;int n=cleared(r,4*need);if(n&&n!=4)return{0,-1};int w=need-(n==4);if(!w)return{0,left==1?0:-1};return{w,left>1?find(tree[w][left-1],r):-1};}
string text(Bits b,int need){string s;for(int y=4*need-1;y>=0;y--)for(int j=0;j<10;j++)s+=b>>(y*10+j)&1?'X':'.';return s;}
struct Tally{u64 choices=0,differ=0;double low=1e9,high=0,gap=1e9;Bits board=0;int piece=-1;};

int main(int argc,char**argv){
  int far[MOST+1]={0,argc>1?atoi(argv[1]):5,argc>2?atoi(argv[2]):4,argc>3?atoi(argv[3]):3},last=max({far[1],far[2],far[3]});
  if(last>DEEP){fprintf(stderr,"at most %d\n",DEEP);return 1;}
  for(int w=2;w<=MOST;w++)far[w-1]=max(far[w-1],far[w]-1); // a trick leads to a level with one fewer wanted
  for(int p=0;p<7;p++)for(int t=0;t<TURNS[p];t++){int n=0;for(int k=0;k<16;k++)if(GRIDS[p][t]>>(15-k)&1){CELL[p][t][n][0]=k>>2;CELL[p][t][n++][1]=k&3;}}
  for(int n=0;n<=DEEP;n++)for(int k=0;k<=MOST;k++)for(int t=0;t<2;t++)table_[n][k][t]=n?(table_[n-1][max(0,k-1)][t]+table_[n-1][k][1-t]+5*table_[n-1][k][t])/7:!k&&!t;
  mt19937_64 rng(1);
  Tally all[P];
  for(int left=1;left<=last;left++)for(int need=1;need<=min(left,MOST);need++){
    if(left>far[need])continue;
    int high=4*need;Level&here=tree[need][left];vector<Bits>maybe;
    // Every board that could lead to one already found: a piece taken off it, or four full rows put back less the column of the long piece that cleared them.
    if(left==1){for(int j=0;j<10;j++){Bits b=(ONE<<40)-1;for(int y=0;y<4;y++)b^=ONE<<(y*10+j);maybe.push_back(b);}sort(maybe.begin(),maybe.end());}
    else{
      vector<Bits>shapes;for(int p=0;p<7;p++)for(int t=0;t<TURNS[p];t++)for(int y=0;y<high+4;y++)for(int c=-2;c<10;c++){Bits m=0;bool in=true;for(auto&x:CELL[p][t]){int at=y-x[0],j=c+x[1];if(at<0||at>=high||j<0||j>9){in=false;break;}m|=ONE<<(at*10+j);}if(in)shapes.push_back(m);}
      const auto&a=tree[need][left-1].boards;
      #pragma omp parallel
      {vector<Bits>mine;auto tidy=[&]{sort(mine.begin(),mine.end());mine.erase(unique(mine.begin(),mine.end()),mine.end());};size_t mark=1<<22;
       #pragma omp for schedule(dynamic,1024)
       for(size_t i=0;i<a.size();i++){for(Bits m:shapes)if((a[i]&m)==m)mine.push_back(a[i]^m);if(mine.size()>mark){tidy();mark=max<size_t>(1<<22,mine.size()*2);}}
       tidy();
       #pragma omp critical
       maybe.insert(maybe.end(),mine.begin(),mine.end());}
      if(need>1)for(Bits b:tree[need-1][left-1].boards)for(int h=0;h<=high-4;h++)for(int j=0;j<10;j++){Bits low=(ONE<<(10*h))-1,gap=(ONE<<40)-1;for(int y=0;y<4;y++)gap^=ONE<<(y*10+j);maybe.push_back((b&low)|gap<<(10*h)|(b&~low)<<40);}
      __gnu_parallel::sort(maybe.begin(),maybe.end());maybe.erase(unique(maybe.begin(),maybe.end()),maybe.end());}
    vector<u64>ways(maybe.size());vector<uint8_t>works(maybe.size());
    #pragma omp parallel for schedule(dynamic,256)
    for(size_t i=0;i<maybe.size();i++){Bits l[200];for(int p=0;p<(left==1?1:7);p++){u64 best=0;int n=landings(maybe[i],high,p,l);for(int x=0;x<n;x++){Child c=child(maybe[i],l[x],need,left);if(c.at>=0)best=max(best,c.need?tree[c.need][left-1].ways[c.at]:1);}ways[i]+=best;works[i]|=(best>0)<<p;}}
    vector<Bits>dead;for(size_t i=0;i<maybe.size();i++)if(ways[i]){here.boards.push_back(maybe[i]);here.ways.push_back(ways[i]);here.works.push_back(works[i]);}else if(dead.size()<40||rng()%5000==0)dead.push_back(maybe[i]);
    vector<Bits>().swap(maybe);
    size_t N=here.boards.size();if(!N){fprintf(stderr,"No boards with %d left and %d wanted: nothing would be checked\n",left,need);return 1;}here.value.assign(N*P*need,0);size_t kinds[8]={};for(int w:here.works)kinds[__builtin_popcount(w)]++;
    Tally sum[P];
    #pragma omp parallel
    {Tally mine[P];Bits l[200];Child c[200];double v[200];
     #pragma omp for schedule(dynamic,256)
     for(size_t i=0;i<N;i++){Bits b=here.boards[i];int odd=oddTs(b,high);double even=here.ways[i]/pow(7,left-1);double*out=&here.value[i*P*need];static thread_local double o[P][MOST][7];
      for(int q=0;q<P;q++)for(int k=0;k<need;k++)odds(POLICIES[q],left,k,odd,here.works[i],o[q][k]);
      for(int p=0;p<7;p++){if(!(here.works[i]>>p&1))continue;int n=landings(b,high,p,l);u64 best=0;for(int x=0;x<n;x++){c[x]=child(b,l[x],need,left);if(c[x].at>=0)best=max(best,c[x].need?tree[c[x].need][left-1].ways[c[x].at]:1);}
       for(int q=0;q<P;q++)for(int k=0;k<(POLICIES[q].longs?need:1);k++){
        int k2=max(0,k-(p==0));double top=0;for(int x=0;x<n;x++){v[x]=c[x].at<0?0:c[x].need?tree[c[x].need][left-1].value[(c[x].at*P+q)*c[x].need+min(k2,c[x].need-1)]:1;top=max(top,v[x]);}
        bool same=true;for(int x=0;x<n;x++){bool was=c[x].at>=0&&(c[x].need?tree[c[x].need][left-1].ways[c[x].at]:1)==best,now=v[x]>=top*(1-1e-10);same&=was==now;if(!now)mine[q].gap=min(mine[q].gap,1-v[x]/top);}
        mine[q].choices++;if(!same){mine[q].differ++;if(mine[q].piece<0){mine[q].piece=p;mine[q].board=b;}}out[q*need+k]+=o[q][k][p]*top;}}
      for(int q=0;q<P;q++)for(int k=0;k<(POLICIES[q].longs?need:1);k++){double f=out[q*need+k]/even;mine[q].low=min(mine[q].low,f);mine[q].high=max(mine[q].high,f);}}
     #pragma omp critical
     for(int q=0;q<P;q++){sum[q].choices+=mine[q].choices;sum[q].differ+=mine[q].differ;sum[q].low=min(sum[q].low,mine[q].low);sum[q].high=max(sum[q].high,mine[q].high);sum[q].gap=min(sum[q].gap,mine[q].gap);if(sum[q].piece<0){sum[q].piece=mine[q].piece;sum[q].board=mine[q].board;}}}
    fprintf(stderr,"\n%d left, %d trick%s wanted: %zu boards. Types that work:",left,need,need>1?"s":"",N);for(int k=1;k<8;k++)if(kinds[k])fprintf(stderr," %d on %zu,",k,kinds[k]);fprintf(stderr,"\n");
    if(left>1)for(int q=0;q<P;q++){Tally&t=sum[q];fprintf(stderr,"  %-50s %10llu choices %9llu differ   chance of a myth x %.4f to %.4f\n",POLICIES[q].name,(unsigned long long)t.choices,(unsigned long long)t.differ,t.low,t.high);
      if(t.piece>=0&&all[q].piece<0){all[q].piece=t.piece;string s=text(t.board,need);fprintf(stderr,"      first difference, piece %c:\n","IOJLSZT"[t.piece]);for(int y=0;y<high;y++)fprintf(stderr,"        %s\n",s.substr(y*10,10).c_str());}
      all[q].choices+=t.choices;all[q].differ+=t.differ;all[q].gap=min(all[q].gap,t.gap);}
    // A sample for tree-check.js to go over with the page's own rules.
    vector<pair<Bits,long>>some;for(int x=0;x<60&&N;x++){long i=rng()%N;some.push_back({here.boards[i],i});}shuffle(dead.begin(),dead.end(),rng);for(size_t x=0;x<min<size_t>(20,dead.size());x++)some.push_back({dead[x],-1});
    for(auto&[b,i]:some){printf("{\"left\":%d,\"need\":%d,\"board\":\"%s\",\"works\":%d,\"ways\":%llu,\"odd\":%d,\"landings\":[",left,need,text(b,need).c_str(),i<0?0:here.works[i],i<0?0ull:(unsigned long long)here.ways[i],oddTs(b,high));
      Bits l[200];for(int p=0;p<7;p++){int n=landings(b,high,p,l);printf("%s[",p?",":"");for(int x=0;x<n;x++)printf("%s\"%s\"",x?",":"",text(l[x],need).c_str());printf("]");}
      printf("],\"odds\":[");for(int q=0;q<P;q++){double o[7];odds(POLICIES[q],left,need-1,oddTs(b,high),i<0?0:here.works[i],o);printf("%s[",q?",":"");if(i>=0)for(int p=0;p<7;p++)printf("%s%.12g",p?",":"",o[p]);printf("]");}printf("]}\n");}
  }
  fprintf(stderr,"\nIn all\n");for(int q=0;q<P;q++)fprintf(stderr,"  %-50s %10llu choices %9llu differ   %s   closest call that wasn't a tie: %.2g\n",POLICIES[q].name,(unsigned long long)all[q].choices,(unsigned long long)all[q].differ,all[q].differ?"CHANGES PERFECT PLAY":"perfect play unchanged",all[q].gap);
  return 0;}
