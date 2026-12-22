// Plays the same games as the page: native NETWORK JUDGE PRICE ABOVE KEEP LOW HIGH DISCOUNT REBORN SEED PIECES STRENGTH. One game a seed, counting up from SEED.
// Prints a running check of every move and its risk after every 100,000 pieces.
#include "player.c"
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char **argv){
 if(argc!=13)return 2;
 FILE *f=fopen(argv[1],"rb");if(!f||fread(&net,1,sizeof net,f)!=sizeof net)return 1;
 f=fopen(argv[2],"rb");if(!f||fread(&judgeNet,1,sizeof judgeNet,f)!=sizeof judgeNet)return 1;
 double strength=atof(argv[12]);
 ready(atof(argv[4]),atoi(argv[5]),atof(argv[6]),atof(argv[7]),atof(argv[8]),atoi(argv[9]));setPrice(atof(argv[3]));uint32_t seed=atoi(argv[10]);long most=atol(argv[11]),searched=0,quads=0,lines=0;int over=0;begin(seed);
 for(long n=0;n<most;){
  int k=play(most-n<1000?most-n:1000,strength);uint32_t check=game.check;for(int i=0;i<k;i++){searched+=moves[i].flags&1;quads+=moves[i].lines==4;lines+=moves[i].lines;}
  n+=k;if(moves[k-1].flags&2){over++;printf("over %u %ld\n",seed,n);begin(++seed);game.check=check;}
  if(n%100000<k)printf("%ld %u %08x %ld %ld %ld %d\n",n,seed,game.check,searched,lines,quads,over);
 }
}
