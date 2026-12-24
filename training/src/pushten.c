/* Luck as push in the hunt for a perfect ten: 100 pieces, ten Tetrises, worth = ln(the chance of ten after the piece's best landing) as app-luck/ten-luck.js reckons it, by the same network that plays, exact from 8 pieces to come with one Tetris to make.
     pushten S FIRST GAMES LOOK MODEL     x = S x (worth less the seven's average). env: UNDER=.001, no piece counts for less than this share of the best one's chance. EACH, DEALS (push.h). The player's as tenplay.c: TEN_TABLE with 8 layers, KIND doesn't matter, REPLIES, MARGIN, PRUNE, PRUNER_NET
   The player isn't told of any luck. Deals are counted, and lucky, before the last three pieces and while some piece keeps ten possible. A game ends once ten is impossible or three pieces are left.
   A line: game,pieces dealt,works (the types that can still lead to ten with three to come: the game deals each of them 1 time in 4, so the chance of ten is works/4. If the third from last never ends the hope, as ten-luck.js has it above level 0, it's 1 when works > 0),
   deals counted,then sums over them: mean square of x,ln(7p) of the piece dealt,what that could be expected to be,mean square of worth less its average,the part of the first from pieces at the floor,deals with some piece at the floor */
#define TENPLAY_MAIN
#include "tenplay.c"
#include "push.h"
int main(int argc,char**argv){
 assert(argc==6);double s=atof(argv[1]);int first=atoi(argv[2]),games=atoi(argv[3]),look=atoi(argv[4]);setup(3,argv+3);tenSetup();searchSetup();pushSetup();double under=getenv("UNDER")?atof(getenv("UNDER")):.001;
 int solved=tenDepth;assert(solved==8);double spent=0;long long moves=0;
 for(int g=first;g<first+games;g++){
  Pieces r={mix64(g+0x9c57ull)};Board b={0};Push t={0};int works=0,floored=0,dealt=0;
  for(int h=100;h>=3;h--){
   static Board a[7][MAXC];int m[7],low[7]={0};double best[7],w[7],x[7],p[7],top=0;
   tenDepth=solved-1; // the dealer asks the network with 9 to come, as ten-luck.js does
   for(int q=0;q<7;q++){m[q]=choices(&b,q,a[q]);best[q]=0;for(int j=0;j<m[q];j++){double u=h==3?exact(a[q]+j,2):value(a[q][j],h-1)/TENPAY;if(u>best[q])best[q]=u;}if(best[q]>top)top=best[q];}
   tenDepth=solved;if(!(top>0))break;
   if(h==3){for(int q=0;q<7;q++)works+=best[q]>0;assert(works<=4);break;}
   int any=0;for(int q=0;q<7;q++){low[q]=best[q]<=top*under;any|=low[q];w[q]=log(low[q]?top*under:best[q]);}floored+=any;
   double var=pushOdds(w,s,x,p),c=uniform(&r);int k=0;for(;k<6&&(c-=p[k])>=0;k++);
   pushCount(&t,x,p,var,k,low);dealt++;if(!m[k])break;
   struct timespec t0,t1;clock_gettime(CLOCK_MONOTONIC,&t0);
   float u[MAXC];int at=0;for(int j=0;j<m[k];j++){u[j]=value(a[k][j],h-1);if(u[j]>u[at])at=j;}
   if(look&&u[at]>0){ // tenplay.c's search
    float high=-1,least=u[at]*expf(-margin);int pick=at,close=0;for(int j=0;j<m[k];j++)close+=u[j]>=least;
    if(close>1)for(int n=0;n<look&&n<m[k];n++){int i=0;for(int j=1;j<m[k];j++)if(u[j]>u[i])i=j;if(n&&u[i]<least)break;u[i]=-INFINITY;float v=reply(a[k]+i,h-1,replies>0);if(v>high)high=v,pick=i;}
    at=pick;}
   clock_gettime(CLOCK_MONOTONIC,&t1);spent+=t1.tv_sec-t0.tv_sec+1e-9*(t1.tv_nsec-t0.tv_nsec);moves++;
   b=a[k][at];if(b.finished)break;}
  printf("%d,%d,%d,%d,%.6f,%.6f,%.6f,%.6f,%.6f,%d\n",g,dealt,works,t.n,t.ms,t.got,t.due,t.var,t.low,floored);}
 fprintf(stderr,"%lld moves, %.1f us each\n",moves,1e6*spent/moves);
}
