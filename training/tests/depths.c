// The value of a placement must be about the same whether it is read off the network or searched one or
// two pieces ahead. Catches a search that plans for the wrong number of pieces, gets units wrong, or
// counts points twice. usage: depths model
#define SEARCH 3
#define REPLIES 3
#define main race_main
#include "race.c"
#undef main
int main(int argc,char **argv){
 assert(argc==2);
#if GENERATOR
 initTables();assert(gen_load(argv[1]));fastSetup();
#else
 char *args[]={argv[0],"0",argv[1]};setup(3,args);
#endif
 double sum[3]={0},off[3]={0};int n=0;Pieces r={424242};
 for(int game=0;game<4;game++){
  Board b={0};
  for(int h=RACE_H;h>20&&!b.finished;h--){
   int piece=nextPiece(&r),plan=h<PLAN?h:PLAN;
   if(h%16==4){
    Board a[MAXC];float u[MAXC];int o[MAXC],k=ranked(&b,piece,plan-1,a,u,o,3,0,1);
    for(int i=0;i<k;i++){
     Board *c=a+o[i];if(c->finished)continue;
     double v[3]={u[o[i]]};for(int d=1;d<3;d++)v[d]=(c->score-b.score)+ahead(*c,plan-1,d-1);
     for(int d=0;d<3;d++){sum[d]+=v[d];off[d]+=fabs(v[d]-v[0]);}
     n++;
    }
   }
   b=play(b,piece,plan);
  }
 }
 printf("%d placements: mean value %.0f from the network, %.0f one piece ahead, %.0f two; mean difference %.1f%% and %.1f%%\n",
  n,sum[0]/n,sum[1]/n,sum[2]/n,100*off[1]/sum[0],100*off[2]/sum[0]);
 assert(n>100&&off[1]<.05*sum[0]&&off[2]<.05*sum[0]);
}
