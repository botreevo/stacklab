// tenfinish.cpp: the best chance of finishing ten Tetrises with k pieces left, not knowing them, the last a sure I. As finish.cpp's MODE 0, but
// over every board, however many Tetrises are still to make, and with the game's own turning and sliding (tenshare.cpp).
//   g++ -O3 -march=native -o tenfinish tools/tenfinish.cpp      ./tenfinish K
#define main tenshareMain
#include "tenshare.cpp"
#undef main
struct V{U k;B b;float v;int8_t p;};
int main(int c,char**v){
 shapes();grids();vector<pair<B,float>> now(1);memset(&now[0].first,0,sizeof(B));now[0].second=1;
 for(int k=1;k<=atoi(v[1]);k++){
  vector<V> e;
  for(auto&[b,val]:now){
   int h=heightOf(b);
   for(int p=k==1?0:0;p<(k==1?1:7);p++)for(int oi=0;oi<(int)P[p].size();oi++)for(int y=0;y+P[p][oi].h<=h;y++)for(int x=0;x+P[p][oi].w<=10;x++){
    const O&o=P[p][oi];bool in=true;for(int j=0;j<o.h&&in;j++){R z=o.m[j]<<x;in=(b.r[y+j]&z)==z;}if(!in)continue;
    B a=b;for(int j=0;j<o.h;j++)a.r[y+j]^=o.m[j]<<x;bool rests=!y;for(int j=0;j<o.h&&!rests;j++)rests=y+j&&(a.r[y+j-1]&(o.m[j]<<x));if(rests&&gets(a,p,oi,x,y))e.push_back({hashOf(a),a,val,(int8_t)p});
   }
   if(h+4<=Top)for(int y=0;y<=h;y++)for(int x=0;x<10;x++){
    if(y&&!(b.r[y-1]>>x&1))continue;
    B a;memset(&a,0,sizeof a);for(int j=0;j<y;j++)a.r[j]=b.r[j];for(int j=0;j<4;j++)a.r[y+j]=1023^1<<x;for(int j=y;j<h;j++)a.r[j+4]=b.r[j];if(gets(a,0,1,x,y))e.push_back({hashOf(a),a,val,0});
   }
  }
  sort(e.begin(),e.end(),[](const V&a,const V&b){return a.k!=b.k?a.k<b.k:a.p!=b.p?a.p<b.p:a.v>b.v;});now.clear();map<int,double> best;size_t n=0;
  for(size_t i=0;i<e.size();){size_t j=i;int last=-1;double s=0;for(;j<e.size()&&e[j].k==e[i].k;j++)if(e[j].p!=last){last=e[j].p;s+=e[j].v/(k==1?1:7.);}int t=(cellsOf(e[i].b)+4*k)/40;best[t]=max(best[t],s);now.push_back({e[i].b,(float)s});n++;i=j;}
  printf("%d left: %zu boards;",k,n);for(auto&[t,x]:best)printf(" best with %d to make %.4f",t,x);puts("");fflush(stdout);
 }
}
