// LOOK: with no pruning and every landing searched, a target is the plain two-piece backup worked out from move() alone,
// boards move to the landing the search picks, and the traces carry the searched corrections. Run with LOOK=99,
// LOOKGAP=1e9, LOOKMASS=2, so that the pruner decides nothing. LOOKDEEPER=1 values the greedy reply by its own greedy replies.
// It starts from a trained network because hopeless boards can tie exactly with topping out, and either may be picked.
#define main trainer
#include "zen.c"
#undef main
static float reply(Board b,int n,int deeper){ // mean over the next piece of the greedy reply, valued
 if(b.finished||!n)return 0;
 float sum=0;for(int q=0;q<7;q++){Board a=move(b,q,n-1);sum+=a.score-b.score+(a.finished?0:deeper?reply(a,n-1,deeper-1):forecast(a,n-1,NULL));}return sum/7;
}
int main(){
 init(714);assert(prunerLoad("models/pruner/five-642556484-8200-medium.net"));int moved=0,checked=0;
 FILE *f=fopen("models/onephase-2469936583-27800-avg1000.bin","rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1);fclose(f);build(&s.target,&slow);
 for(int r=0;r<150;r++)for(int j=0;j<Streams;j++){ // plain play first, so that boards are of every kind
  Board b=move(live[j],nextPiece(&stream[j]),phase[j]-1);phase[j]=phase[j]==1?CAP:phase[j]-1;
  if(b.finished)b=(Board){0};b.score=b.linesCleared=b.tetrises=0;live[j]=b;
 }
 {
  Pieces rng[Streams];memcpy(rng,stream,sizeof rng);int first=cursor;collect();
  for(int i=0;i<N;i++){
   int j=(first+i)%Streams,piece=nextPiece(&rng[j]);Board b=buf[i].b;
   if(i%4)continue;
   float sum=0;Board chosen={0};
   for(int q=0;q<7;q++){
    Board a[MAXC];int m=choices(&b,q,a);float top=-INFINITY;int at=-1;
    for(int k=0;k<m;k++){float v=a[k].score-b.score+reply(a[k],b.horizon-1,LOOKDEEPER);if(v>top){top=v;at=k;}}
    if(at>=0)sum+=top;
    if(q==piece){if(at>=0)chosen=a[at];else chosen.finished=1;}
   }
   assert(fabsf(lookY[i]-sum*.001f/7)<1e-4f);checked++;
   float y=lookY[i];int k=i+Streams;
   if(k<N&&!chosen.finished&&b.horizon>1){
    Board n=buf[k].b;assert(!memcmp(n.rows,chosen.rows,sizeof n.rows));moved++;
    y+=TRACE*(buf[k].y-forecast(n,n.horizon,NULL)*.001f);
   }
   assert(fabsf(buf[i].y-y)<1e-4f);
  }
 }
 assert(checked==N/4&&moved>N/6);printf("%d searched targets match the plain two-piece backup, %d moves match\n",checked,moved);
}
