// Plays the same games as the page: native NETWORK PRUNER JUDGE PRICE LOW HIGH DISCOUNT REBORN KEEP TWO_ABOVE NEXT ODDS ALL_ABOVE SEED PIECES STRENGTH. One game a seed, counting up from SEED.
// Prints a running check of every move and its risk after every 100,000 pieces.
#include "player.c"
#include <stdio.h>
#include <stdlib.h>
static int filled(const char *name,void *to,size_t size){FILE *f=fopen(name,"rb");return f&&fread(to,1,size,f)==size&&fgetc(f)==EOF;}
int main(int argc,char **a){
 if(argc!=17)return 2;
 if(!filled(a[1],&net,sizeof net)||!filled(a[2],&pruneNet,sizeof pruneNet)||!filled(a[3],&judgeNet,sizeof judgeNet))return 1;
 ready(atof(a[5]),atof(a[6]),atof(a[7]),atoi(a[8]));think(atoi(a[9]),atof(a[10]),atoi(a[11]),atof(a[12]),atof(a[13]));setPrice(atof(a[4]));
 double strength=atof(a[16]);uint32_t seed=atoi(a[14]);long most=atol(a[15]),deep=0,quads=0,lines=0;int over=0;begin(seed);
 for(long n=0;n<most;){
  int k=play(most-n<1000?most-n:1000,strength);uint32_t check=game.check;for(int i=0;i<k;i++){deep+=moves[i].flags&1;quads+=moves[i].lines==4;lines+=moves[i].lines;}
  n+=k;if(moves[k-1].flags&2){over++;printf("over %u %ld\n",seed,n);begin(++seed);game.check=check;}
  if(n%100000<k)printf("%ld %u %08x %ld %ld %ld %d\n",n,seed,game.check,deep,lines,quads,over);
 }
}
