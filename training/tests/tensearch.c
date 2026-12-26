// TENSEARCH in src/zen.c against src/tentime.c: plays the same games, down to 12 pieces to come, and prints the chance before each piece. tests/tensearch.sh compares them. tensearch FIRST GAMES MODEL
#define TENSEARCH 1
#include "zen.c"
int main(int argc,char**argv){
 assert(argc==4);init(5);FILE*f=fopen(argv[3],"rb");assert(f&&fread(&s.net,sizeof(Net),1,f)==1);s.target=s.net;build(&s.net,&online);build(&s.target,&slow);tenSetup();seekSetup();seekAge=1;double t0=now();
 for(int g=atoi(argv[1]),e=g+atoi(argv[2]);g<e;g++){
  uint64_t z=g+0x7e4ull;Pieces r={mix64(z)};Board b={0};float v;
  for(int h=100;h>12&&!b.finished&&!tenKnown(&b,h,&v);h--){b.horizon=h;printf("%d %d %.5g\n",g,h,seekValue(&b,h)/TENPAY);b=seekMove(&b,nextPiece(&r));}}
 fprintf(stderr,"%ld moves, %.3f ms each, searched %.3f, other landing %.3f\n",seekMoves,1e3*(now()-t0)/seekMoves,(double)seekLooked/seekMoves,(double)seekOther/seekMoves);
}
