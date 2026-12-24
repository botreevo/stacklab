// ownmoves SEED POSITIONS model : moves from a player's own races where it has something to choose between, for fitted/searchfit.c.
// It plays 340-piece races at ADAPT and PRICE. Every STEP pieces (4) it prints its choice and the next best landings, up to three, that it values
// within GAP points (75) of the choice one piece ahead (DEEPER=1: two). Moves without one are passed over. A line is a landing, as playfit.c reads,
// with the last four columns 0: seed,race,position,left,candidate,points,value,before,after,0,0,0,0. src/revalue.c with a teacher's network gives targets.
// On stderr, how many moves had more rivals than fit. Build as headroom.c.
#define main race_main
#include "race.c"
#undef main
#ifndef BEST
#define BEST 10
#endif
#ifndef DEEPER
#define DEEPER 0
#endif
enum {Most=4};
static void rows(const Board *b){for(int y=0;y<20;y++)printf("%03x",b->rows[y]);}
int main(int argc,char **argv){
 assert(argc==4);loadNetwork(argv[3]);pruneSetup();adaptiveSetup();
 uint32_t seed=atoi(argv[1]);int want=atoi(argv[2]),step=getenv("STEP")?atoi(getenv("STEP")):4;float gap=getenv("GAP")?atof(getenv("GAP")):75;long looked=0,over=0;
 Pieces g={(uint32_t)mix64(seed+0x4ead400dull)};
 for(int position=0,race=0;position<want;race++){
  Pieces p={(uint32_t)mix64(((uint64_t)seed<<32)+race+0x51ull)};Board b={0};int next=(int)(uniform(&g)*step);
  for(int h=RACE_H;h>1&&!b.finished&&position<want;h--){
   int piece=nextPiece(&p);showGame(&b,h);Board chosen=adaptive(b,piece,h);
   if(RACE_H-h==next){next+=step;
    if(!chosen.finished){
     Board a[MAXC],c[Most]={chosen};float v[MAXC],own[Most];float u[MAXC];int o[MAXC],n=ranked(&b,piece,h-1,a,u,o,BEST,0,1),k=1,rivals=0;looked++; // only the best by plain value are looked at
     own[0]=(chosen.score-b.score)+ahead(chosen,h-1,DEEPER);
     for(int i=0;i<n;i++){Board *x=a+o[i];v[i]=x->finished||!memcmp(x->rows,chosen.rows,sizeof chosen.rows)?-INFINITY:(x->score-b.score)+ahead(*x,h-1,DEEPER);rivals+=v[i]>own[0]-gap;}
     while(k<Most){int m=0;for(int i=0;i<n;i++)if(v[i]>v[m])m=i;if(!(v[m]>own[0]-gap))break;c[k]=a[o[m]];own[k++]=v[m];v[m]=-INFINITY;}
     over+=rivals>Most-1;
     if(k>1){for(int i=0;i<k;i++){printf("%u,%d,%d,%d,%d,%d,%.1f,",seed,race,position,h,i,c[i].score-b.score,own[i]);rows(&b);putchar(',');rows(c+i);puts(",0,0,0,0");}position++;}
    }}
   b=chosen;
  }
 }
 fprintf(stderr,"%d positions of %ld moves, %ld with more than %d rivals\n",want,looked,over,Most-1);
}
