// farbank bank SEED POSITIONS THIN model > BANK : the moves src/thinkbank.c sampled, with their landings, for trying cheaper looks (PLAN.md, "A cheap look four ahead")
//   For each move ints race, left, piece, landings k, then the board, then for each landing: board, floats: behind by the player's own search, two ahead, three ahead (mass .95). k is 1 where no rival is within 120 points two ahead.
// farbank try BANK SETTINGS model : a line for each setting, move and landing: setting, move, landing, value, microseconds. SETTINGS lines: name depth gate mass0 mass1 mass2 mass3 keep1 keep2 keep3 drop1 drop2 drop3.
//   depth 2 looks three ahead, 3 four. Rivals more than gate behind by the player's own search are left out. The remembered values are kept from move to move, as in play.
// farbank moves SEED RACES model > MOVES : every move of that many races of the record player: ints race, left, piece, boards before and chosen.
// farbank pick MOVES model > PICKS : the board chosen at each by the player set in the environment (PRICE and so on, and CHEAP as src/farlook.h). Prints ms a move to stderr.
// farbank judge MOVES N model PICKS... : every pick that isn't the record's is played on beside it N times on the same pieces by the judge (ADAPT2, PRICE3), luck out as src/thinkbank.c does. A line for
//   each player and changed move: player (0 is the first PICKS), race, left, then gain in points after 10 and after 30 pieces. PART=i,n does every n-th race.
#define ROOTED 1
#define main race_main
#include "race.c"
#undef main
#include "farlook.h"
enum {Most=10};typedef struct {Board b;float own,two,three;} Landing;typedef struct {int race,left,piece;Board b,chosen;} Move;
static float pieceValues(const Board *b,int left,float *f,Board *to){ // as headroom.c; to: the greedy landing of each piece
 float z[Scores],sum=0;if(b->finished||left<=0){memset(f,0,7*sizeof*f);return 0;}
 prunePass(b,left,z);
#if SWIFT
 Skyline sky;skylineOf(b,&sky);
#endif
 for(int q=0;q<7;q++){Board a[MAXC];float u[MAXC];int o[1];
#if SWIFT
  skyline=&sky;
#endif
  int k=ranked(b,q,left-1,a,u,o,1,z,0);
#if SWIFT
  skyline=0;
#endif
  f[q]=k?u[o[0]]:0;if(k)to[q]=a[o[0]];else{to[q]=*b;to[q].finished=1;}sum+=f[q];}
 return sum/7;
}
int main(int argc,char **argv){
 assert(argc>=4);loadNetwork(!strcmp(argv[1],"judge")?argv[4]:argv[argc-1]);pruneSetup();adaptiveSetup();float usual=massReplies;
 if(!strcmp(argv[1],"bank")){
  uint32_t seed=atoi(argv[2]);int want=atoi(argv[3]),thin=atoi(argv[4]);Pieces g={(uint32_t)mix64(seed+0x7417ead0ull)};
  for(int position=0,race=0;position<want;race++){
   Pieces p={(uint32_t)mix64(((uint64_t)seed<<32)+race+0x7b1ull)};Board b={0};
   for(int h=RACE_H;h>1&&!b.finished&&position<want;h--){
    int piece=nextPiece(&p);Board chosen=decide(b,piece,h);
    if(!chosen.finished&&uniform(&g)*thin<1){
     Board a[MAXC];Landing c[Most]={{chosen}};float v[MAXC];int n=choices(&b,piece,a),k=1;moreHere=0;massReplies=usual;
     c[0].two=(chosen.score-b.score)+ahead(chosen,h-1,1);
     for(int i=0;i<n;i++)v[i]=a[i].finished||!memcmp(a[i].rows,chosen.rows,sizeof chosen.rows)?-INFINITY:(a[i].score-b.score)+ahead(a[i],h-1,1);
     while(k<Most&&n){int m=0;for(int i=0;i<n;i++)if(v[i]>v[m])m=i;if(!(v[m]>c[0].two-120))break;c[k].b=a[m];c[k++].two=v[m];v[m]=-INFINITY;}
     memset(memo,0,sizeof memo);massReplies=.95;for(int i=0;i<k;i++){c[i].three=k>1?(c[i].b.score-b.score)+ahead(c[i].b,h-1,2):0;c[i].own=-1e9;for(int j=0;j<rooted.n;j++)if(!memcmp(rooted.a[j].rows,c[i].b.rows,sizeof b.rows))c[i].own=rooted.score[j]-rooted.score[rooted.best];}
     memset(memo,0,sizeof memo);massReplies=usual;int head[4]={race,h,piece,k};fwrite(head,4,4,stdout);fwrite(&b,sizeof b,1,stdout);fwrite(c,sizeof *c,k,stdout);position++;
    }
    b=chosen;
   }
  }
  return 0;
 }
 if(!strcmp(argv[1],"moves")){
  uint32_t seed=atoi(argv[2]);for(int race=0;race<atoi(argv[3]);race++){Pieces p={(uint32_t)mix64(((uint64_t)seed<<32)+race+0x7b1ull)};Board b={0};
   for(int h=RACE_H;h>1&&!b.finished;h--){Move m={race,h,nextPiece(&p),b};m.chosen=b=decide(b,m.piece,h);fwrite(&m,sizeof m,1,stdout);}}
  return 0;
 }
 if(!strcmp(argv[1],"pick")){
  FILE *f=fopen(argv[2],"rb");assert(f);Move m;long n=0;double spent=0;cheapSetup();while(fread(&m,sizeof m,1,f)==1){clock_t t=clock();Board c=decideCheap(m.b,m.piece,m.left);spent+=clock()-t;n++;fwrite(&c,sizeof c,1,stdout);}
  fprintf(stderr,"%.3f ms a move, %ld moves, %ld asked, %ld and %ld landings looked at, %ld changed\n",1000*spent/CLOCKS_PER_SEC/n,n,farCalls,farLooked[0],farLooked[1],farChanged);return 0;
 }
 if(!strcmp(argv[1],"judge")){
  FILE *f=fopen(argv[2],"rb"),*g[16];int N=atoi(argv[3]),players=argc-5,part=0,parts=1;assert(f&&players<=16);for(int i=0;i<players;i++)assert(g[i]=fopen(argv[5+i],"rb"));if(getenv("PART"))sscanf(getenv("PART"),"%d,%d",&part,&parts);
  setenv("ADAPT",getenv("ADAPT2"),1);setenv("PRICE",getenv("PRICE3")?getenv("PRICE3"):"0.002",1);adaptiveSetup();moreHere=0;Move m;
  for(uint32_t at=0;fread(&m,sizeof m,1,f)==1;at++){
   Board c[17]={m.chosen};int which[16],k=1;double sum[17][2]={{0}};
   for(int i=0;i<players;i++){Board x;assert(fread(&x,sizeof x,1,g[i])==1);which[i]=0;while(which[i]<k&&memcmp(x.rows,c[which[i]].rows,sizeof x.rows))which[i]++;if(which[i]==k)c[k++]=x;}
   if(k<2||m.race%parts!=part)continue;
   for(int i=0;i<k;i++)for(int r=0;r<N;r++){
    Pieces q={(uint32_t)mix64(((uint64_t)at<<32)+r+0xf00d0000ull)};Board s=c[i],to[7];int left=m.left-1,done=0;float luck=0,v[7];
    for(int t=0;;t++){int end=s.finished||left<=0||t==30;float mean=pieceValues(&s,left,v,to);while(done<2&&(t==(done?30:10)||end))sum[i][done++]+=(s.score-m.b.score)-luck+mean;if(end)break;int x=nextPiece(&q);luck+=v[x]-mean;showGame(&s,left);s=adaptive(s,x,left);left--;}
   }
   for(int i=0;i<players;i++)if(which[i])printf("%d,%d,%d,%.3f,%.3f\n",i,m.race,m.left,(sum[which[i]][0]-sum[0][0])/N,(sum[which[i]][1]-sum[0][1])/N);
   fflush(stdout);
  }
  return 0;
 }
 FILE *f=fopen(argv[2],"rb"),*s=fopen(argv[3],"r");assert(f&&s);char name[64];int depth;float gate;
 while(fscanf(s,"%63s %d %f %f %f %f %f %d %d %d %f %f %f",name,&depth,&gate,far.mass,far.mass+1,far.mass+2,far.mass+3,far.keep+1,far.keep+2,far.keep+3,far.drop+1,far.drop+2,far.drop+3)==13){
  far.id++;rewind(f);memset(memo,0,sizeof memo);int head[4];
  for(int move=0;fread(head,4,4,f)==4;move++){
   Board b;Landing c[Most];assert(fread(&b,sizeof b,1,f)==1&&(int)fread(c,sizeof *c,head[3],f)==head[3]);int h=head[1],near=0;showGame(&b,h);moreHere=0;
   for(int i=1;i<head[3];i++)near+=c[i].own>-gate;if(!near)continue;
   for(int i=0;i<head[3];i++)if(!i||c[i].own>-gate){clock_t t=clock();float v=(c[i].b.score-b.score)+lookFar(c[i].b,h-1,depth);printf("%s,%d,%d,%.4f,%ld\n",name,move,i,v,(long)((clock()-t)*1000000/CLOCKS_PER_SEC));}
  }
 }
}
