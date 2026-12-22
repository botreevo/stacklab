// HARD=n: hard games start from ordinary play's own boards with the right pieces left, nothing passes between games,
// ordinary boards never see hard ones, and the weights average 1 with the ratio CORRECT asks for.
#define main trainer
#include "zen.c"
#undef main
int main(){
 init(714);int deaths=0,starts=0,ends=0;double weight=0,want=powf(((float)HARDLEFT/CAP)/((float)HARDLEFT/CAP*Ordinary/Streams+(float)HARD/Streams),CORRECT);
 for(int iter=0;iter<400;iter++){
  Pieces rng[Streams];memcpy(rng,stream,sizeof rng);int before[Streams];memcpy(before,hard.run,sizeof before);
  int first=cursor;long long counted=train_deaths;
  collect();int own=0;double mean=0;
  for(int i=0;i<N;i++){
   int j=(first+i)%Streams;Board b=buf[i].b,a=move(b,nextPiece(&rng[j]),b.horizon-1);
   assert(buf[i].slot==j);mean+=buf[i].weight;
   Board nb=i+Streams<N?buf[i+Streams].b:live[j];int clock=i+Streams<N?nb.horizon:phase[j];
   int over=a.finished||b.horizon==1;
   if(j<Ordinary){
    own+=a.finished;assert(clock==(b.horizon==1?CAP:b.horizon-1));
    if(!a.finished)assert(!memcmp(nb.rows,a.rows,sizeof a.rows));
   }else if(!over){assert(clock==b.horizon-1&&!memcmp(nb.rows,a.rows,sizeof a.rows));}
   else if(hard.count>Kept+100){ // the store was full all update: a new hard game, from a board still in the store
    assert(clock==HARDLEFT);starts++;
    int found=0;for(int k=0;k<Kept;k++)found|=!memcmp(hard.b[k].rows,nb.rows,sizeof nb.rows);
    ends+=!found; // the store may have moved on within the update
   }
   if(over&&j>=Ordinary){ // its target is the plain mean over the seven pieces, whatever follows
    float p,y=expected(b,&p,0);assert(fabsf(buf[i].y-y)<1e-5f);
   }
  }
  assert(train_deaths-counted==own);deaths+=own;
  if(iter>=300){
   weight+=mean/N/100;
   float in=0,out=0;for(int i=0;i<N;i++)*(isHard(buf+i)?&in:&out)=buf[i].weight;
   if(iter==399)printf("hard share %.3f of ordinary play, %.3f of training; weights %.3f and %.3f\n",hard.ordinary,hard.training,in,out),assert(fabs(in-want/(want*hard.training+(1-hard.training)*pow((1-(double)HARDLEFT/CAP)/(1-(double)HARDLEFT/CAP*Ordinary/Streams-(double)HARD/Streams),CORRECT)))<.05);
  }
 }
 assert(deaths&&starts&&ends<starts/20&&fabs(weight-1)<.02);
 printf("%d hard games started, %d top-outs in ordinary play, mean weight %.3f\n",starts,deaths,weight);
}
