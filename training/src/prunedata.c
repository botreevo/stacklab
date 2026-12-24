// Labels for the pruning network: prunedata SEED SECONDS model > records. Boards a one- or two-piece
// search would meet in the network's own 340-piece races, with every landing of all seven pieces valued.
// In races longer than the plan a board is labelled as a search from there meets it: the plan's pieces left, and the lines of the game shown.
// With LATER=1 (src/eval.c) the pieces after the plan are worth LATER_WORTH each, as in race.c.
// record: u16 rows[20], u16 lines, u16 pieces left, float16 regret[380] (-1 = no such landing), regret against that piece's best
#ifndef PRUNER
#define PRUNER 1
#endif
#define main race_main
#include "race.c"
#undef main
#include "pruner.h"
static double rnd(Pieces *r){return uniform(r);}
static int label(Board b,int n,Pieces *r,Board *next){ // writes one record; next = random good reply to a random piece
 int lines=linesFor(&b,n);
 uint16_t head[22];memcpy(head,b.rows,40);head[20]=lines;head[21]=n;
 _Float16 out[LANDINGS];for(int i=0;i<LANDINGS;i++)out[i]=-1;
 int chosen=nextPiece(r),ok=0,want=(int)(rnd(r)*3);
 for(int q=0;q<7;q++){
  int pg[MAXC],pr[MAXC],pc[MAXC],h[10];float u[MAXC];Board a[MAXC];
  int k=placements(&b,q,pg,pr,pc,h);float top=-INFINITY;
  for(int j=0;j<k;j++){a[j]=after(&b,pg[j],pr[j],pc[j]);u[j]=(a[j].score-b.score)+value(a[j],n-1);if(u[j]>top)top=u[j];}
  for(int j=0;j<k;j++){int s=landing(h,q,pg[j],pr[j],pc[j]);float g=top-u[j];if(g>60000)g=60000;if(out[s]<0||g<out[s])out[s]=g;}
  if(q==chosen&&k){
   int best=0;for(int t=0;t<=want&&t<k;t++){best=0;for(int j=1;j<k;j++)if(u[j]>u[best])best=j;if(t<want&&t<k-1)u[best]=-INFINITY;}
   *next=a[best];ok=!a[best].finished&&n>1;
  }
 }
 fwrite(head,2,22,stdout);fwrite(out,2,LANDINGS,stdout);
 return ok;
}
int main(int argc,char **argv){
 assert(argc==4);loadNetwork(argv[3]);indexLandings();
 Pieces r={(uint32_t)atoll(argv[1])};time_t end=time(0)+atoi(argv[2]);long n=0,games=0;
 while(time(0)<end){
  Board b={0};games++;
  for(int left=RACE_H;left>1&&!b.finished&&time(0)<end;left--){
   int h=left<PLAN?left:PLAN;
#if RACE_H>PLAY_H
   showGame(&b,h);
#endif
#if LATER
   laterWorth=(left-h)*(getenv("LATER_WORTH")?atof(getenv("LATER_WORTH")):0);
#endif
   Board a[MAXC];float u[MAXC];int o[MAXC],k=ranked(&b,nextPiece(&r),h-1,a,u,o,5,0,1);if(!k)break;
   if(rnd(&r)<1./3){
    Board c=a[o[(int)(rnd(&r)*k)]],d;
    if(!c.finished){n++;if(label(c,h-1,&r,&d)&&h>2){Board e;n++;label(d,h-2,&r,&e);}}
   }
   int t=rnd(&r)<.05?(int)(rnd(&r)*(k<3?k:3)):0;b=a[o[t]];
  }
 }
 fprintf(stderr,"%ld records %ld games\n",n,games);
}
