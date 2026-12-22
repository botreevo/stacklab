// The second network must value every board as the first values its mirror image. usage: mirrored - A.bin B.bin [A.bin B.bin ...]
#define ONLYVAL
#include "../src/eval.c"
int main(int argc,char **argv){
 assert(argc>=4&&argc%2==0);setup(argc,argv);double worst=0,plain=0;long boards=0;Pieces rng={3};Board b={0};
 for(int t=0;t<4000;t++){
  Board m=flipped(b);b.horizon=m.horizon=1+t%340;
  for(int j=0;j<count;j+=2){Cache c;
   float v=forward(&b,nets+j,tab+j,&c),w=forward(&m,nets+j+1,tab+j+1,&c),u=forward(&b,nets+j+1,tab+j+1,&c);
   double d=fabsf(v-w)/(1+fabsf(v)),e=fabsf(v-u)/(1+fabsf(v));if(d>worst)worst=d;if(e>plain)plain=e;}
  boards++;Board x[MAXC];int n=choices(&b,nextPiece(&rng),x);if(!n){b=(Board){0};continue;}b=x[(int)(uniform(&rng)*n)];if(b.finished)b=(Board){0};
 }
 printf("%ld boards, %d networks: largest relative difference %.1e; %.1e if the board isn't turned\n",boards,count/2,worst,plain);
 assert(worst<1e-4&&plain>1e-3);
}
