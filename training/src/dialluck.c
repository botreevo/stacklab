/* The luck of long races, judged by a dial (src/both.c). Like src/luck.c, but a race network sees only as far as its clock,
   and in a long race the costly luck is a death with thousands of pieces to go. A dial prices that: a life is worth the
   Tetrises still to come.

   dialluck GAMES MODEL RATES     GAMES is what race.c or both.c wrote with TIMES=file, RATES the dial's rate table

   For every piece, what the best landing is worth once the piece is known, less the average over the seven it could have been.
   A line for each race: block,race,points,tetrises,topped,luck,made,lost. luck is made + lost, in Tetrises: made from the
   Tetrises coming, lost from the chance of dying times the worth of the life. Each averages 0 whoever played.
   Build it as both.c, with the dial's flags. */
#define NOMAIN
#include "both.c"
int main(int argc,char **argv){
 assert(argc==4);initTables();initBasis();FILE *f=fopen(argv[2],"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.target,&slow);readRates(argv[3]);
 f=fopen(argv[1],"r");assert(f);static char line[400];int B=-1,R=-1,points=0,tetrises=0,last=0;double made=0,lost=0,set=1e-9;long pieces=0;clock_t start=clock();
 puts("block,race,points,tetrises,topped,luck,made,lost");
 for(;;){
  int block=-1,race=-1,left,piece,height,got,at;double us;
  int more=fgets(line,sizeof line,f)!=0;if(more&&!strncmp(line,"block",5))continue;
  if(more)assert(sscanf(line,"%d,%d,%d,%d,%d,%lf,%d,%n",&block,&race,&left,&piece,&height,&us,&got,&at)==7);
  if(!more||block!=B||race!=R){
   if(B>=0)printf("%d,%d,%d,%d,%d,%.4f,%.4f,%.4f\n",B,R,points,tetrises,last>1,made+lost,made,lost);
   if(!more)break;B=block;R=race;points=tetrises=0;made=lost=0;
  }
  Board b={0};b.horizon=1;for(int y=20-height,k=at;y<20;y++,k+=3){int r;assert(sscanf(line+k,"%3x",&r)==1);for(int j=0;j<10;j++)if(r>>(9-j)&1)flip(&b,y,j);}
  double worth=toCome(left,1);if(fabs(worth/set-1)>.002){setPrice(1200*worth);refresh();set=worth;}
  Base base;Cache c;ready(&b,&s.target,&slow,&base,&c);double m[7],l[7],mean=0,loss=0;
  for(int p=0;p<7;p++){Board a;Pair v=pick(&b,p,&s.target,&slow,&base,&a);m[p]=v.points/1.2;l[p]=-price/1200*exp(v.risk);mean+=m[p]/7;loss+=l[p]/7;}
  made+=m[piece]-mean;lost+=l[piece]-loss;points+=got;tetrises+=got==1200;last=left;pieces++;
 }
 fprintf(stderr,"%.1f us a piece, %ld pieces\n",1e6*(clock()-start)/CLOCKS_PER_SEC/pieces,pieces);
}
