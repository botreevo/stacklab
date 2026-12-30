// attention.h: cached() against forward() where looks are sharp as well as even, what one part can do to another, and with a file of moves its time a board.
// usage: attention            the checks
//        attention time [MODEL]     microseconds a board, on boards from the network's own play and in its order. Any SPATIAL=1 shape, DELTA=2
#undef DELTA
#define DELTA 2
#include "zen.c"
static double spent(void){struct timespec t;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t);return t.tv_sec+1e-9*t.tv_nsec;}
#if ATTENTION
static void same(float sharper,double *worst,long *n,double *sharpest){
 Pieces rng={99};for(int l=0;l<Layers;l++)for(int i=0;i<E;i++)for(int j=0;j<E;j++)s.net.layer[l].ask[i][j]*=sharper;
 for(int l=0;l<Layers;l++)for(int w=0;w<HEADS;w++)for(int p=0;p<Parts;p++)for(int q=0;q<Parts;q++)s.net.layer[l].pairs[w][p][q]=sharper*(uniform(&rng)-.5f);
 for(int j=0;j<=D;j++)s.net.out[j]=s.net.win[j]=uniform(&rng)-.5f;
 s.target=s.net;build(&s.net,&online);build(&s.target,&slow);
 for(int g=0;g<30;g++)for(Board b={0};!b.finished;){
  Board a[MAXC];int m=choices(&b,nextPiece(&rng),a),best=0;if(!m)break;
  for(int i=0;i<m;i++){
   if(maxHeight(a+i)<maxHeight(a+best))best=i;
   if(a[i].finished)continue;
   a[i].horizon=1+(int)(uniform(&rng)*CAP);Cache x,y;double v=forward(a+i,&s.target,&slow,&x),d=fabs(v-cached(a+i,&s.target,&y))+fabs(logit(&s.target,&x)-logit(&s.target,&y));
   assert(isfinite(v));if(d>*worst)*worst=d;++*n;
   for(int l=0;l<Layers;l++)for(int w=0;w<HEADS;w++)for(int p=0;p<Parts;p++){float all=0;for(int q=0;q<Parts;q++){float t=x.layer[l].look[w][p][q];all+=t;if(t>*sharpest)*sharpest=t;}assert(fabsf(all-1)<1e-5);}
  }
  b=a[uniform(&rng)<.7?best:(int)(uniform(&rng)*m)];
 }
}
// A board turned round and a network turned round to match say the same, so no part is read in another's place.
static void turnedRound(void){
 static Net o;static Table t,u;o=s.net;const Net *a=&s.net;int to[Parts];for(int p=0;p<Parts;p++)to[p]=p<Groups?p:Groups+9-(p-Groups);
 for(int k=0;k<12;k++)memcpy(o.kernel[k/3*3+2-k%3],a->kernel[k],sizeof o.kernel[0]);
 for(int x=0;x<10;x++)memcpy(o.rows[(9-x)*H],a->rows[x*H],H*sizeof o.rows[0]);
 for(int p=0;p<Parts;p++){memcpy(o.place[to[p]],a->place[p],sizeof o.place[0]);memcpy(o.dense[to[p]*E],a->dense[p*E],E*sizeof o.dense[0]);}
 for(int l=0;l<Layers;l++)for(int w=0;w<HEADS;w++)for(int p=0;p<Parts;p++)for(int q=0;q<Parts;q++)o.layer[l].pairs[w][to[p]][to[q]]=a->layer[l].pairs[w][p][q];
 build(a,&t);build(&o,&u);Pieces rng={5};double worst=0;Board b={0};
 for(int i=0;i<3000;i++){Board c[MAXC];int m=choices(&b,nextPiece(&rng),c);if(!m){b=(Board){0};continue;}b=c[(int)(m*uniform(&rng))];if(b.finished){b=(Board){0};continue;}
  b.horizon=1+i%CAP;Cache x,y;Board f=flipped(b);f.horizon=b.horizon;double d=fabs(forward(&b,a,&t,&x)-forward(&f,&o,&u,&y));if(d>worst)worst=d;}
 printf("turned round: largest difference %.1e\n",worst);assert(worst<1e-4);
}
#endif
int main(int argc,char **argv){
 init(7);
 if(argc>1){
  if(argc>2){readNet(argv[2],&s.net);s.target=s.net;build(&s.net,&online);build(&s.target,&slow);}
  // Boards as training meets them: every landing of every next piece, move after move, in one game at a time.
  enum {Most=600000};Board *b=malloc(Most*sizeof *b);int n=0;Pieces rng={3};Board z={0};
  FILE *f=fopen("tests/boards.bin","rb");assert(f);static Board start[2000];static int p[2000];for(int i=0;i<2000;i++)assert(fread(start+i,sizeof(Board),1,f)==1&&fread(p+i,sizeof(int),1,f)==1);fclose(f);
  for(int i=0;n<Most-7*MAXC;i++){ // the same boards whatever the network: 100 moves in a row from a file of real play, each the lowest landing
   if(i%100==0)z=start[(i/100*37)%2000];
   Board c[MAXC];int m,best=0;for(int q=0;q<7;q++){m=choices(&z,q,c);for(int k=0;k<m;k++)if(!c[k].finished){b[n]=c[k];b[n++].horizon=CAP-i%100;}}
   m=choices(&z,nextPiece(&rng),c);if(!m){i+=99-i%100;continue;}for(int k=0;k<m;k++)if(maxHeight(c+k)<maxHeight(c+best))best=k;z=c[best];if(z.finished)i+=99-i%100;
  }
  double least=1e9,sum=0;for(int k=0;k<5;k++){double t=spent();for(int i=0;i<n;i++){Cache c;sum+=cached(b+i,&s.target,&c);}t=spent()-t;if(t<least)least=t;}
  double t=spent();static Net g;static Table dt;int some=3000;for(int i=0;i<some;i++){Cache c;Board *a=b+i*150;forward(a,&s.net,&online,&c);back(&c,.01,.5,&g,&dt,a);}t=spent()-t;
  double u=spent();for(int i=0;i<20;i++)build(&s.target,&slow);u=spent()-u;
  printf("%d weights. %.3f microseconds a board on %d boards, %.1f a board learnt from, %.1f ms to take in new weights (%g)\n",(int)(sizeof(Net)/4),least/n*1e6,n,t/some*1e6,u/20*1e3,sum);return 0;
 }
#if ATTENTION
 double worst=0,sharpest=0;long n=0;turnedRound();same(1,&worst,&n,&sharpest);same(6,&worst,&n,&sharpest);
 printf("%ld boards, largest difference %.1e, sharpest look %.4f\n",n,worst,sharpest);assert(n>10000&&worst<2e-4&&sharpest>.99);
#endif
}
