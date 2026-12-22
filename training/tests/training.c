#define main trainer
#include "zen.c"
#undef main
int main(){
 init(714);int killed=0,last=0;
#if WEAK
 int cuts=0,changed=0;
#endif
 for(int iter=0;iter<10;iter++){
  int first=cursor;Pieces rng[Streams];memcpy(rng,stream,sizeof rng);
  collect();
  for(int i=0;i<N;i++){
   int j=(first+i)%Streams;Board b=buf[i].b;
   Board a=move(b,nextPiece(&rng[j]),(ROLL?CAP:b.horizon)-1);
#if EXPECT // a race's last decision has nothing to forecast, so its target is the plain mean over the seven pieces
   if(b.horizon==1){
    float sum=0,live=0;
    for(int q=0;q<7;q++){Board c=move(b,q,(ROLL?CAP:b.horizon)-1);sum+=c.score-b.score;live+=!c.finished;}
    assert(fabsf(buf[i].y-.001f*sum/7)<1e-6f && fabsf(buf[i].alive-live/7)<1e-6f);last++;
   }
#else
   if(a.finished || b.horizon==1){
    last+=b.horizon==1;
    assert(buf[i].y==.001f*(a.score-b.score) && buf[i].alive==!a.finished);
   }
#endif
   if(a.finished)killed++;
   else {
    Board nb=i+Streams<N?buf[i+Streams].b:live[j];
#if WEAK // after a spoiled board, the target must not depend on what followed
    if(cut[i]){
     float p,y=expected(b,&p);
     assert(fabsf(buf[i].y-y)<1e-6f && fabsf(buf[i].alive-p)<1e-6f);
     changed+=memcmp(nb.rows,a.rows,sizeof a.rows)!=0;cuts++;continue;
    }
#endif
    assert(!memcmp(nb.rows,a.rows,sizeof a.rows));
   }
  }
  assert(killed==train_deaths);
 }
#if WEAK
 printf("%d of 10000 decisions followed by a spoiled board\n",cuts);
 assert(changed==cuts && cuts>.5*10000/WEAK && cuts<1.3*10000/WEAK);
#endif
 assert(killed>0 && (ROLL || last>0));printf("%d final decisions checked, %d top-outs\n",last,killed);
}
