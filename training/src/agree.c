// Do search and longer training fix the same mistakes? Three steps, each reading and writing lines of text (tools/agree.py runs the sums).
//   agree positions SEED RACES STEP model > p.txt        boards from the searching player's own 340-piece races (ADAPT, PRICE), one every STEP pieces
//   agree choose p.txt model > c.txt                     the landing this network picks on each: no search; best 3 one ahead; then each ADAPT:PRICE in
//                                                        SETTINGS="two.txt:.01 two.txt:.002 three.txt:.001"
//   agree judge p.txt DEPTH model [model] c1.txt [c2.txt ...]   values every distinct landing picked, by the mean of the models, DEPTH pieces ahead (1-3)
// A position: race left piece rows. A landing: the points it scores, 1 if it ends the game, then the rows after it.
#define main race_main
#include "race.c"
#undef main
#if !PRUNER || !ADAPTIVE
#error "build with -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3"
#endif
static void showRows(const Board *b){for(int i=0;i<20;i++)printf("%03x",b->rows[i]);}
static Board fromRows(const char *s){Board b={0};assert(strlen(s)==60);for(int i=0;i<20;i++){unsigned v;assert(sscanf(s+3*i,"%3x",&v)==1);for(int j=0;j<10;j++)if(v>>(9-j)&1)flip(&b,i,j);}return b;}
static void landed(const Board *a){printf(" %d %d ",a->score,a->finished);showRows(a);}
static Board best3(Board b,int piece,int h){
 Board a[MAXC];float u[MAXC],top=-INFINITY;int order[MAXC],k=ranked(&b,piece,h-1,a,u,order,3,0,1),best=0;if(!k){b.finished=1;return b;}
 for(int i=0;i<k;i++){Board *c=a+order[i];float v=(c->score-b.score)+ahead(*c,h-1,0);if(v>top){top=v;best=order[i];}}
 return a[best];
}
int main(int argc,char **argv){
 assert(argc>3);const char *mode=argv[1];char rows[64];int race,left,piece;
 if(!strcmp(mode,"positions")){
  assert(argc==6);loadNetwork(argv[5]);pruneSetup();adaptiveSetup();uint32_t seed=atoi(argv[2]);int step=atoi(argv[4]);
  for(int g=0;g<atoi(argv[3]);g++){
   Pieces p={(uint32_t)mix64(((uint64_t)seed<<32)+g+0x51ull)};Board b={0};
   for(int h=RACE_H;h>1&&!b.finished;h--){
    int q=nextPiece(&p);if((RACE_H-h)%step==(g*7)%step){printf("%d %d %d ",g,h,q);showRows(&b);putchar('\n');}
    showGame(&b,h);b=adaptive(b,q,h);
   }
  }
  return 0;
 }
 FILE *f=fopen(argv[2],"r");assert(f);
 if(!strcmp(mode,"choose")){
  loadNetwork(argv[3]);pruneSetup();enum {Most=8};static __typeof__(fitted) table[Most];float cost[Most];int n=0;
  char *s=strdup(getenv("SETTINGS"));for(char *t=strtok(s," ");t;t=strtok(0," ")){char *c=strrchr(t,':');assert(c&&n<Most);*c=0;setenv("ADAPT",t,1);setenv("PRICE",c+1,1);adaptiveSetup();table[n]=fitted;cost[n++]=price;}
  while(fscanf(f,"%d %d %d %63s",&race,&left,&piece,rows)==4){
   Board b=fromRows(rows),c;showGame(&b,left);c=play(b,piece,left);landed(&c);c=best3(b,piece,left);landed(&c);
   for(int i=0;i<n;i++){fitted=table[i];price=cost[i];c=adaptive(b,piece,left);landed(&c);}
   putchar('\n');
  }
  return 0;
 }
#if !GENERATOR
 assert(!strcmp(mode,"judge"));int depth=atoi(argv[3]),nets_=0;while(4+nets_<argc&&strstr(argv[4+nets_],".bin"))nets_++;
 char *args[66]={"","0"};for(int i=0;i<nets_;i++)args[i+2]=argv[4+i];setup(nets_+2,args);pruneSetup();
 int files=argc-4-nets_;FILE *in[8];assert(files>0&&files<=8);for(int i=0;i<files;i++)assert((in[i]=fopen(argv[4+nets_+i],"r")));
 // out: race left piece, then for each file and setting the judge's value of its landing
 while(fscanf(f,"%d %d %d %63s",&race,&left,&piece,rows)==4){
  Board b=fromRows(rows);showGame(&b,left);char seen[64][64];int points[64],over[64],n=0;float v[64];printf("%d %d %d",race,left,piece);
  for(int i=0;i<files;i++){
   static char line[4096];assert(fgets(line,sizeof line,in[i]));int at=0,used,gain,end;char r[64];
   while(sscanf(line+at,"%d %d %63s%n",&gain,&end,r,&used)==3){
    at+=used;int k=0;while(k<n&&(strcmp(seen[k],r)||points[k]!=gain||over[k]!=end))k++;
    if(k==n){strcpy(seen[n],r);points[n]=gain;over[n]=end;v[n]=NAN;n++;}
    printf(" %d",k);
   }
   printf(" |");
  }
  for(int k=0;k<n;k++){Board a=fromRows(seen[k]);if(n>1)v[k]=points[k]+(over[k]?0:ahead(a,left-1,depth-1));printf(" %.2f",v[k]);}
  putchar('\n');fflush(stdout);
 }
#endif
}
