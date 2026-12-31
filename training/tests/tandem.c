/* Playing in pairs (src/tandem.h): a partner's values from the cache against the slow sums, pairings that agree, and turns that alternate. Built and run by tools/tandem.sh test. */
#define CHECKING
#include "../src/selfprice.c"
int main(void){ // a partner's cached values against the slow sums; pairings; turns
 init(5);setenv("COHORT","5,6,7,8",1);tandemOpen(5);Pieces g={99};for(int i=0;i<(int)(sizeof(Net)/4);i++)((float*)&mate.net)[i]=((float*)&s.target)[i]+.02f*(uniform(&g)-.5f);mate.price=1.2e6;setPrice(3e6);
 build(&s.target,&slow);cacheAt=1;build(&mate.net,&mateTable);tabulate(&mate.net,&mateTable);cacheAt=0;
 double far=0,own=0,turn=0;long n=0,dead=0;Board b={0};for(int t=0;t<20000;t++){Board o;b.horizon=2;int p=nextPiece(&g);Pair k=partnerPicks(&b,p,&o);
  Board c[MAXC];int m=choices(&b,p,c),best=-1;double top=-INFINITY;for(int i=0;i<m;i++)if(!c[i].finished){Cache w;c[i].horizon=2;double q=forward(c+i,&mate.net,&mateTable,&w),l=logit(&mate.net,&w),v=c[i].score-b.score+1000*q-mate.price*exp(fmin(0,l));if(v>top){top=v;best=i;}}
  if(best<0){assert(o.finished&&!k.risk);dead++;b=(Board){0};continue;}
  Cache w;far=fmax(far,fabs(top-({Cache z;Board a=o;a.horizon=2;double q=forward(&a,&mate.net,&mateTable,&z);a.score-b.score+1000*q-mate.price*exp(fmin(0,logit(&mate.net,&z)));})));
  Board a=c[best];a.horizon=1;double v=forward(&a,&s.target,&slow,&w)+(a.score-b.score)*.001;if(!memcmp(a.rows,o.rows,sizeof a.rows))own=fmax(own,fabs(v-k.points));a.horizon=2;turn=fmax(turn,fabs(forward(&a,&s.target,&slow,&w)+(a.score-b.score)*.001-v));
  n++;b=o;b.finished=0;b.score=b.linesCleared=b.tetrises=0;if(uniform(&g)<.2){int m=choices(&b,nextPiece(&g),c);if(m)b=c[(int)(uniform(&g)*m)];if(b.finished)b=(Board){0};}}
 printf("%ld boards, %ld deaths. Partner's best off by %.2g points, learner's word on it by %.2g thousand, turns differ by up to %.3g\n",n,dead,far,own,turn);
 int met[4]={0};for(int e=0;e<30000;e++){int a=partnerIn(e);assert(a!=mateMe);met[a]++;int was=mateMe;mateMe=a;assert(partnerIn(e)==was);mateMe=was;}printf("met %d %d %d %d of 30000\n",met[0],met[1],met[2],met[3]);
 for(long t=0;t<100000;t++)assert(partnersTurn(t)!=partnersTurn(t+Streams));puts("turns alternate");}
