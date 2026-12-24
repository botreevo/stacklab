// LINESLEFT: the game ends when the lines are cleared, overshooting counts, and the targets are those of that game.
#include "../src/zen.c"
static float slowForecast(Board b,int n){Cache c;if(b.finished||!n)return 0;b.horizon=spot(&b,n);return 1000*forward(&b,&s.target,&slow,&c);}
int main(void){
 init(7);int near=0,over=0,ends=0;Pieces p={5};
 for(int i=0;i<Streams*0+3000;i++){
  Board b={0};b.horizon=1+(int)(uniform(&p)*(i%3?6:130));int m=(int)(uniform(&p)*40),open=(int)(uniform(&p)*10);
  if(i%2)for(int y=20-4;y<20;y++)for(int x=0;x<10;x++){if(x!=open)flip(&b,y,x);} // four rows ready for an I
  for(int k=0;k<m&&!b.finished;k++){int h=b.horizon;Board a=move(b,nextPiece(&p),0);if(a.finished)break;if(!linesAfter(&b,&a))break;h=linesAfter(&b,&a);a.score=a.linesCleared=a.tetrises=0;a.horizon=h;b=a;}
  float alive,y=expected(b,&alive,0),sum=0;
  for(int q=0;q<7;q++){
   Board a[MAXC];int n=choices(&b,q,a);float top=-INFINITY;
   for(int j=0;j<n;j++){int left=b.horizon-a[j].linesCleared;float v=a[j].score-b.score+(left<=0?0:slowForecast(a[j],left));if(v>top)top=v;over+=left<0;ends+=left<=0;}
   sum+=n?top:0;
  }
  assert(fabsf(y-sum*.001f/7)<1e-3f*(1+fabsf(y)));near+=b.horizon<5;
 }
 // in training every board's clock goes down by the lines it clears and starts again after the last
 int was[Streams];long dropped=0,again=0;
 for(int u=0;u<40;u++){memcpy(was,phase,sizeof was);int from=cursor;collect();
  for(int j=0;j<Streams;j++){assert(phase[j]>=1&&phase[j]<=CAP);}
  for(int i=0;i+Streams<N;i++){int d=buf[i].b.horizon-buf[i+Streams].b.horizon;if(d<0){assert(buf[i+Streams].b.horizon==CAP);again++;}else{assert(d<=4);dropped+=d;}}
  (void)from;}
 assert(near>100&&over>20&&again>0);printf("lines ok: %d near the end, %d landings end the game, %d overshoot; %ld lines cleared in training, %ld games ended\n",near,ends,over,dropped,again);
}
