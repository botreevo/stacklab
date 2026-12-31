/* Networks that learn by playing together (PLAN.md, "Networks that learn by playing together"). For selfprice.c, built with TANDEM=1, CACHES=2 and one thread a network.

   COHORT=132,133,131,134 in the environment, one process of selfprice a seed in one folder, all with the same settings. Their number is even.
   Two partners take turns, a piece each, on every training board. Whose turn it is picks the landing by its own values and price. A board is told to a network as "I move next" (horizon 1,
   as every other program asks it, so alone it's always told its own) or "my partner does" (horizon 2). It learns what follows when the one to move makes its own choice, valued by the learner.
   Each process has boards of its own and plays both sides on them with a copy of its partner, renewed every Fresh updates. So both learn from play by both, as much as from boards they shared.
   Every EPOCH (500) updates all are paired afresh at random, the same draw in each process. Boards go on under the new partner.
   A network's own long games without random spells, which find its price and fill its bank of last boards, are played alone and teach nothing.
   Processes wait for each other at each renewal, so a run is the same each time, and can be stopped and carried on: mate-SEED-UPDATE.bin are kept for Back updates. */
#if THREADS>1 || CACHES<2 || DELTA!=2 || !SPATIAL || DIAL || BUDGETS || LUCKY || REBORN
#error "TANDEM needs one thread, CACHES=2, DELTA=2, SPATIAL and nothing else about luck, dials or budgets"
#endif
#include <unistd.h>
enum {Fresh=10,Back=6000,MostMates=64};
static struct {Net net;double price;} mate;static Table mateTable;static int mates,mateMe,mateNow=-1;static unsigned mateSeed[MostMates],cohort;static long epochLength=500,tandemStep; // boards moved before this update
static void mateName(char *x,unsigned seed,long r){sprintf(x,"mate-%u-%ld.bin",seed,r);}
static void tandemOpen(unsigned seed){
 const char *x=getenv("COHORT");assert(x);char *e;mateMe=-1;
 for(;;x=e+1){assert(mates<MostMates);mateSeed[mates]=strtoul(x,&e,10);assert(e>x);if(mateSeed[mates]==seed)mateMe=mates;cohort=cohort*1000003u+mateSeed[mates++];if(*e!=',')break;}
 assert(!*e&&mateMe>=0&&mates%2==0);if(getenv("EPOCH"))epochLength=atol(getenv("EPOCH"));assert(epochLength>0&&epochLength%Fresh==0);
 memcpy(basis[2],basis[1],sizeof basis[1]);int k=0;for(int i=1;i<INPUTS;i++)if(fabsf(basis[1][i])<fabsf(basis[1][k]))k=i;basis[2][k]+=1; // one input more says it's the partner's turn
}
static int partnerIn(long epoch){
 int o[MostMates];Pieces d={mix64(((uint64_t)cohort<<24)+epoch)};for(int i=0;i<mates;i++)o[i]=i;for(int i=mates-1;i;i--){int k=(int)(uniform(&d)*(i+1)),t=o[i];o[i]=o[k];o[k]=t;}
 for(int i=0;i<mates;i++)if(o[i]==mateMe)return o[i^1];assert(0);return 0;
}
// At the start of update r+1: leave a copy of the player for the others and take the partner's
static void tandemMeet(long r){
 if(r%Fresh)return;
 char x[80],y[90];mateName(x,mateSeed[mateMe],r);sprintf(y,"%s.part",x);FILE *f=fopen(y,"wb");assert(f&&fwrite(&s.target,sizeof(Net),1,f)==1&&fwrite(&price,sizeof price,1,f)==1&&!fclose(f)&&!rename(y,x));
 if(r>=Back){mateName(x,mateSeed[mateMe],r-Back);remove(x);}
 mateNow=partnerIn(r/epochLength);mateName(x,mateSeed[mateNow],r);
 while(!(f=fopen(x,"rb")))usleep(2000);
 assert(fread(&mate.net,sizeof(Net),1,f)==1&&fread(&mate.price,sizeof mate.price,1,f)==1);fclose(f);
 cacheAt=1;build(&mate.net,&mateTable);tabulate(&mate.net,&mateTable);cacheAt=0;
}
static int partnersTurn(long step){return (step/Streams+step%Streams)&1;}
// The partner's best landing of a board, and what the learner makes of it. No landing left is a death for both
static Pair partnerPicks(const Board *b,int piece,Board *out){
 Board c[MAXC];int n=choices(b,piece,c),best=-1;double top=-INFINITY;
 cacheAt=1;for(int i=0;i<n;i++)if(!c[i].finished){Cache w;c[i].horizon=2;double q=cached(c+i,&mate.net,&w),l=logit(&mate.net,&w),v=c[i].score-b->score+1000*q-mate.price*exp(fmin(0,l));if(v>top){top=v;best=i;}}cacheAt=0;
 if(best<0){*out=*b;out->finished=1;return (Pair){0,0};}
 *out=c[best];out->horizon=1;Pair k;k.points=bothAt(0,out,&s.target,&slow,&k.risk)+(out->score-b->score)*.001f;return k;
}
// The learner's own best landing, after which its partner moves
static Pair partnerNext(const Board *b,int piece,Board *out){Board a=*b;a.horizon=2;return pick(&a,piece,&s.target,&slow,0,out);}
