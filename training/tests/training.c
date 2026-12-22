#define main trainer
#include "zen.c"
#undef main
int main(){
 init(714);int killed=0,last=0;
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
   Board nb=i+Streams<N?buf[i+Streams].b:live[j];
   killed+=a.finished;
   if(RESTART==2)assert((i+Streams<N?nb.horizon:phase[j])==(a.finished||b.horizon==1?CAP:b.horizon-1));
   if((RESTART&&a.finished)||(RESTART==2&&b.horizon==1))assert(!maxHeight(&nb));
   else if(!a.finished)assert(!memcmp(nb.rows,a.rows,sizeof a.rows));
  }
  assert(killed==train_deaths);
 }
 assert(killed>0 && (ROLL || last>0));printf("%d final decisions checked, %d top-outs\n",last,killed);
}
