/* Does a way of asking the network pick blunders early in a lucky game? Three ways: 0 the first network one way round, as the app had it; 1 the second, both ways with the cap, the larger; 2 the second, the way its lower edge says (src/tenboth.c's `sided`).
     tenblunder OLD.bin NEW.bin FIRST GAMES TRIES
   Games at luck +12 by the player's own claims (.70464 for 0, .7249 for the others), the largest claim played, no search. Player: game % 3. Kind: game / 3 % 3: 0 plain, 1 changes sides after 10 to 25 pieces (all it's asked is mirrored from there),
   2 careless: one landing in ten is any with at least a tenth of the best claim. One position a game, in the first 45 pieces.
     P,game,player,kind,to come,then for each of the three best landings and the one played: its chance x 12.25 by TRIES games with even pieces (half by way 0, half by way 2, exact at the end), its error, and its claims by the three. Four of five positions where all three agree aren't played on: -1
     J,game,player,kind,to come,claims by the three of the board, for every piece placed
   Build as src/tenboth.c. TEN_TABLE */
#define INSIDE
#include "tenpick.c"
#undef main
static float three(int w,const Board*b,int n){rule[1]=w;rule[0]=0;return w?claim(1,b,n):claim(0,b,n);}
static double tryOut(Board b,int n,int w,uint64_t seed){Pieces r={mix64(seed)};float v;while(!tenKnown(&b,n,&v)){Board a[MAXC];int m=choices(&b,nextPiece(&r),a),best=-1;float top=0;n--;for(int i=0;i<m;i++){float u;if(dead(a+i,n))continue;if(tenKnown(a+i,n,&u))u*=12.25f;else u=three(w,a+i,n);if(u>top)top=u,best=i;}if(best<0)return 0;b=a[best];}return 12.25*v;}
static double worth(const Board*b,int n,int tries,uint64_t seed,double*se){double s=0,q=0;if(dead(b,n)){*se=0;return 0;}for(int i=0;i<tries;i++){double x=tryOut(*b,n,i&1?2:0,seed+i/2);s+=x;q+=x*x;}s/=tries;*se=sqrt((q/tries-s*s)/tries);return s;}
int main(int argc,char**argv){
 assert(argc==6);init(1);tenSetup();tenDepth=8;for(int k=0;k<2;k++){FILE*f=fopen(argv[1+k],"rb");assert(f&&fread(net+k,sizeof*net,1,f)==1);fclose(f);build(net+k,tab+k);}
 int first=atoi(argv[3]),games=atoi(argv[4]),tries=atoi(argv[5]);
 for(int g=first;g<first+games;g++){
  int w=g%3,kind=g/3%3;Pieces r={mix64(g+0x7e4ull)};Board b={0};int turn=kind==1?10+(int)(16*uniform(&r)):1000,at=100-(int)(45*uniform(&r));
  for(int h=100;h>55;h--){static Board a[7][MAXC];static float u[7][MAXC];int m[7],best[7];float top[7],t=0;
   if(100-h==turn){Board z;mirror(&b,&z);b=z;} // the player's network now sees the side it doesn't expect: the same as changing sides
   for(int q=0;q<7;q++){m[q]=choices(&b,q,a[q]);top[q]=0;best[q]=-1;for(int i=0;i<m[q];i++){u[q][i]=three(w,a[q]+i,h-1);if(u[q][i]>top[q])top[q]=u[q][i],best[q]=i;}t=fmaxf(t,top[q]);}
   double c[7],sum=0;for(int q=0;q<7;q++)sum+=c[q]=t>0?pow(fmax(top[q]/t,.001),w?.7249:.70464):1;double x=uniform(&r)*sum;int p;for(p=0;p<6&&(x-=c[p])>=0;p++);
   if(best[p]<0)break;int k=best[p];
   if(kind==2&&uniform(&r)<.1){int n=0;for(int i=0;i<m[p];i++)n+=u[p][i]>=.1f*top[p];int j=(int)(uniform(&r)*n);for(int i=0;i<m[p];i++)if(u[p][i]>=.1f*top[p]&&!j--){k=i;break;}}
   if(h==at){int pick[4];pick[3]=k;for(int z=0;z<3;z++){float most=0;pick[z]=k;for(int i=0;i<m[p];i++){float v=three(z,a[p]+i,h-1);if(v>most)most=v,pick[z]=i;}}
    double v[4],e[4];for(int z=0;z<4;z++){int y;for(y=0;y<z&&pick[y]!=pick[z];y++);if(y<z)v[z]=v[y],e[z]=e[y];else if(g%5&&pick[0]==pick[1]&&pick[0]==pick[2])v[z]=-1,e[z]=0;else v[z]=worth(a[p]+pick[z],h-1,tries,g*1000ull,&e[z]);}
    printf("P,%d,%d,%d,%d",g,w,kind,h-1);for(int z=0;z<4;z++)printf(",%.5g,%.3g,%.4g,%.4g,%.4g",v[z],e[z],three(0,a[p]+pick[z],h-1),three(1,a[p]+pick[z],h-1),three(2,a[p]+pick[z],h-1));puts("");fflush(stdout);}
   b=a[p][k];printf("J,%d,%d,%d,%d,%.4g,%.4g,%.4g\n",g,w,kind,h-1,three(0,&b,h-1),three(1,&b,h-1),three(2,&b,h-1));
  }}
}
