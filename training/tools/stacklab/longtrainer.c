// How often the page's long-game player (player.c, PRUNE=1, floats) and the trainer's own (src/both.c, PRUNED=1) choose differently, asked about the same boards.
// usage: longtrainer NETWORK PRUNER PRICE CONVERTED SEED PIECES     CONVERTED is written: the network with its fixed inputs folded into one, as the page reads it
// The search's settings come from the environment, as for doomboth.c. STARTS=file goes on from doomboth.c's spells, a new one every 30 pieces, for boards in danger.
#define NO_MAIN
#include "doomboth.c"
extern void *P_network(void),*P_played(void),*P_pruneNetwork(void),P_resume(void);extern int P_networkSize(void),P_pruneSize(void);extern void P_ready(double,int,double,double,double,int),P_setPrice(double),P_begin(uint32_t),P_deepen(double,int,double,double);extern int P_playPicked(int);
extern struct {uint64_t random;uint8_t color[200];uint32_t check;} *P_state(void);
typedef struct {int8_t slot,row,col,lines;int32_t flags;float risk;} Move;
int main(int argc,char **argv){
 assert(argc==7);setenv("PRICE",argv[3],1);setenv("PRUNER_NET",argv[2],1);openNet(argv[1]);int keep=always();
 Net *net=P_network();assert(P_networkSize()==sizeof(Net));*net=s.target;
 for(int j=0;j<D;j++){double z=0;for(int i=0;i<INPUTS;i++){z+=(double)basis[1][i]*s.target.dense[Spatial+i][j];net->dense[Spatial+i][j]=0;}net->dense[Spatial+INPUTS-1][j]=z;}
 FILE *f=fopen(argv[4],"wb");assert(f&&fwrite(net,sizeof *net,1,f)==1);fclose(f);
 int size[3];f=fopen(argv[2],"rb");assert(f&&fread(size,4,3,f)==3&&fread(P_pruneNetwork(),P_pruneSize(),1,f)==1&&fgetc(f)==EOF);fclose(f);
 P_ready(searchAbove,keep,1,10,DISCOUNT,REBORN);P_setPrice(price);P_deepen(deepAbove,searchNext,pruneMass,pruneBelow);P_begin(1);
 ENDLESS(rng,atoi(argv[5]));long most=atol(argv[6]),differ[2]={0},n[2]={0},deep[2]={0};Board b={0};
 static char spell[100000][96];int spells=0;if(getenv("STARTS")){f=fopen(getenv("STARTS"),"r");while(spells<100000&&fgets(spell[spells],96,f))spells++;fclose(f);}
 for(long i=0;i<most;i++){
  int piece=nextLongPiece(&rng);
  if(spells&&i%30==0){char rows[80];assert(sscanf(spell[mix64(i+atoi(argv[5]))%spells],"%60[^,],%d",rows,&piece)==2);b=fromRows(rows);}
  b.horizon=1;for(int y=0;y<20;y++)for(int j=0;j<10;j++)P_state()->color[y*10+j]=b.rows[y]>>(9-j)&1;
  P_resume();P_playPicked(piece);Move *m=P_played();Board mine=after(&b,GRIDS[m->slot],m->row,m->col),a;Base base;Cache scratch;ready(&b,&s.target,&slow,&base,&scratch);long was=searchedDeep;
  pickAhead(&b,piece,&base,keep,&a);int d=searchedDeep>was,same=!memcmp(a.rows,mine.rows,sizeof a.rows)||(m->flags&2&&a.finished);
  int risky=m->risk>-12;n[risky]++;differ[risky]+=!same;deep[risky]+=d;
  b=a.finished?(Board){0}:clean(a);
 }
 for(int k=0;k<2;k++)printf("log risk %s -12: %ld moves, %ld two ahead, %ld chosen differently (%.3f%%)\n",k?"above":"up to",n[k],deep[k],differ[k],n[k]?100.*differ[k]/n[k]:0);
 printf("inputs:");for(int i=0;i<INPUTS;i++)printf(" %g",basis[1][i]);puts("");
}
