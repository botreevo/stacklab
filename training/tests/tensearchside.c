// TENSEARCH with SIDE=1 (src/tensearch.h): a board and its mirror image are worth exactly the same to the search, whichever way the well is. Its games go from one side to the other, turned on a coin toss.
//   gcc as tests/tensearch.sh, with -DSIDE=1; TEN_TABLE, PRUNER_NET, BELIEVE and TENSEARCH_AS in the environment. tensearchside FIRST GAMES MODEL (well on the left). Prints the first piece's value too, near what the network makes
#define TENSEARCH 1
#include "zen.c"
int main(int argc,char**argv){
 assert(argc==4);init(5);FILE*f=fopen(argv[3],"rb");assert(f&&fread(&s.net,sizeof(Net),1,f)==1);s.target=s.net;build(&s.net,&online);build(&s.target,&slow);tenSetup();seekSetup();seekAge=1;long same=0,level=0,off=0,left=0,made=0;double t0=now(),sum=0;Pieces coin={77};
 for(int g=atoi(argv[1]),e=g+atoi(argv[2]);g<e;g++){Pieces r={mix64(g+0x7e4ull)};Board b={0};float v;int h=100;
  for(;h>0&&!b.finished&&!tenKnown(&b,h,&v);h--){b.horizon=h;if(uniform(&coin)<.5)b=flipped(b);Board m=flipped(b);
   for(int more=0;more<2;more++){seekAge=2*(g*200l+h)+1;float x=seekOn(&b,h,more,seekShape+more);seekAge++;float y=seekOn(&m,h,more,seekShape+more);if(!edges(&b))level+=x!=y;else if(x==y)same++;else{off++;if(off<5)printf("game %d, %d to come: %.8g and %.8g\n",g,h,x,y);}}
   left+=edges(&b)<0;made++;b=seekMove(&b,nextPiece(&r));}
  if(!b.finished&&tenKnown(&b,h,&v))sum+=v;}
 printf("the same %ld, not the same %ld; level edges that differ %ld; the lower edge on the left in %.3f of boards; tens x 12.25: %.3f%%; %.0f s\n",same,off,level,(double)left/made,1225*sum/atoi(argv[2]),now()-t0);assert(!off);return 0;}
