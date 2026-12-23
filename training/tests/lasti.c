// LASTI=1: the last piece is always an I and the player knows it. Build with -DLASTI=1 -DRESTART=2 -DEXPECT=1.
#include "../src/zen.c"
static float bestI(const Board *b){Board a[MAXC];int n=choices(b,0,a);float t=0;for(int j=0;j<n;j++)if(a[j].score-b->score>t)t=a[j].score-b->score;return t;}
int main(int argc,char **argv){
 init(7);if(argc>1){FILE *f=fopen(argv[1],"rb");assert(f&&fread(&s.net,sizeof(Net),1,f)==1);fclose(f);s.target=s.net;}
 build(&s.net,&online);build(&s.target,&slow);
#if DELTA==2
 tabulate(&s.target,&slow);
#endif
 for(int i=0;i<Streams;i++)phase[i]=CAP-i*CAP/Streams;
 int two=0,last=0,scored=0,empty=0;
 for(int round=0;round<12;round++){
  Board before[Streams];int p[Streams],at=cursor;memcpy(before,live,sizeof before);memcpy(p,phase,sizeof p);
  collect();
  for(int i=0;i<Streams&&i<N;i++){int j=(at+i)%Streams;assert(buf[i].b.horizon==p[j]&&!memcmp(buf[i].b.rows,before[j].rows,sizeof before[j].rows));}
  for(int i=0;i<N;i++){
   Board b=buf[i].b;float alive;
   if(b.horizon==CAP){empty++;assert(!maxHeight(&b));}
   if(b.horizon==1){last++;float w=bestI(&b);scored+=w>0;assert(fabsf(buf[i].y*1000-w)<.01f&&fabsf(expected(b,&alive,0)*1000-w)<.01f);}
   if(b.horizon==2){ // both pieces, every landing
    float sum=0;for(int q=0;q<7;q++){Board a[MAXC];int n=choices(&b,q,a);float t=0;for(int j=0;j<n;j++){float v=a[j].score-b.score+(a[j].finished?0:bestI(a+j));if(v>t)t=v;}sum+=t;}
    two++;assert(fabsf(expected(b,&alive,0)*7000-sum)<.05f);assert(alive>=0&&alive<=1);
   }
  }
 }
 assert(two>20&&last>20&&empty>20);printf("a known last I: %d last pieces (%d scored), %d boards with two left and %d new games are right\n",last,scored,two,empty);
}
