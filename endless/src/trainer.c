// How often this player and the trainer's own (src/both.c, AVX-512, sums in another order) choose differently, asked about the same boards.
// And how often this copy of the adversary's judge ranks the pieces, or deals one, unlike the original (src/judge.c).
// Built twice: trainer for a network trained on normal scores, trainer-tetrises for one where only Tetrises score.
// usage: trainer NETWORK JUDGE JUDGE.so PRICE ABOVE KEEP SEED PIECES STRENGTH
#define TESTING
#include "both.c"
#include <dlfcn.h>
#include "tilt.h"
extern void *P_network(void),*P_played(void),*P_state(void),*P_judgeNetwork(void);extern double *P_rankPieces(void);extern int P_judgeSize(void);extern void P_ready(double,double,int,int),P_begin(uint32_t);extern int P_play(int,double);
typedef struct {int8_t slot,row,col,lines;int32_t flags;float risk;} Move;
int main(int argc,char **argv){
 assert(argc==10);FILE *f=fopen(argv[1],"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1);memcpy(P_network(),&s.target,sizeof(Net));
 fclose(f);f=fopen(argv[2],"rb");assert(f&&fread(P_judgeNetwork(),P_judgeSize(),1,f)==1);
 void *lib=dlopen(argv[3],RTLD_NOW|RTLD_LOCAL);if(!lib)return puts(dlerror());void (*judgeOpen)(const char*)=dlsym(lib,"judgeOpen"),(*judgeRisks)(const uint16_t*,double*)=dlsym(lib,"judgeRisks");judgeOpen(argv[2]);argv+=2;
 double strength=atof(argv[7]);long rankings=0,deals=0;
 initTables();initBasis();build(&s.target,&slow);price=atof(argv[2]);searchAbove=atof(argv[3]);int keep=atoi(argv[4]);uint32_t seed=atoi(argv[5]);long most=atol(argv[6]);
 P_ready(price,searchAbove,keep,TETRIS_ONLY);P_begin(seed);Board b={0};long differ=0,searches=0,searchDiffer=0,searchOther=0;double worst=0;
 for(long n=0;n<most;n++){
  double x[7],p[7],*mineRanks=P_rankPieces();uint64_t luck=mix64(*(uint64_t*)P_state()+0x9e3779b97f4a7c15ull)>>32;int wrong=0;
  judgeRisks(b.rows,x);tilted(x,strength,p);for(int i=0;i<7;i++){int below=0,same=0;for(int j=0;j<7;j++){below+=x[j]<x[i];same+=x[j]==x[i];}wrong|=mineRanks[i]!=below+(same+1)/2.;}
  rankings+=wrong;double u=luck/4294967296.;int dealt=0;while(dealt<6&&(u-=p[dealt])>=0)dealt++;
  assert(P_play(1,strength)==1);Move *m=P_played();deals+=dealt!=m->slot/4;Base base;Board a,mine=after(&b,GRIDS[m->slot],m->row,m->col);long was=searched;b.horizon=1;
  pickAhead(&b,m->slot/4,&base,keep,&a);int other=searched>was,same=!memcmp(a.rows,mine.rows,sizeof a.rows)||(m->flags&2&&a.finished);
  searches+=m->flags&1;searchOther+=other!=(m->flags&1);differ+=!same;searchDiffer+=!same&&m->flags&1;
  if(!mine.finished){Cache c;mine.horizon=1;float r;bothAt(&base,&mine,&s.target,&slow,&r);worst=fmax(worst,fabs(r-m->risk));}
  if(m->flags&2){P_begin(++seed);b=(Board){0};}else{b=mine;b.linesCleared=b.score=b.tetrises=0;}
 }
 printf("strength %g: pieces ranked differently on %ld boards, dealt differently on %ld\n",strength,rankings,deals);
 printf("%ld moves, %ld searched: %ld chosen differently (%ld of them searching), %ld where only one searched, log risk differs by at most %.2g\n",most,searches,differ,searchDiffer,searchOther,worst);
}
