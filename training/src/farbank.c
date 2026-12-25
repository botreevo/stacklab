// farbank bank SEED POSITIONS THIN model > BANK : the moves src/thinkbank.c sampled, with their landings, for trying cheaper looks (PLAN.md, "A cheap look four ahead")
//   For each move ints race, left, piece, landings k, then the board, then for each landing: board, floats: behind by the player's own search, two ahead, three ahead (mass .95). k is 1 where no rival is within 120 points two ahead.
// farbank try BANK SETTINGS model : a line for each setting, move and landing: setting, move, landing, value, microseconds. SETTINGS lines: name depth gate mass0 mass1 mass2 mass3 keep1 keep2 keep3 drop1 drop2 drop3.
//   depth 2 looks three ahead, 3 four. Rivals more than gate behind by the player's own search are left out. The remembered values are kept from move to move, as in play.
#define ROOTED 1
#define main race_main
#include "race.c"
#undef main
#include "farlook.h"
enum {Most=10};typedef struct {Board b;float own,two,three;} Landing;
int main(int argc,char **argv){
 assert(argc>=5);loadNetwork(argv[argc-1]);pruneSetup();adaptiveSetup();float usual=massReplies;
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
