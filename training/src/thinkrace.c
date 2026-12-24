// thinkrace FIRST LAST MODEL : 340-piece races (blocks as race.c) by the record player with time to think (PLAN.md, "The strongest 340-piece player with time to think")
// The record player (decide, MORE_ON_HOLES) chooses. Its choice and up to five rivals within MARGIN points two pieces ahead are valued three ahead (mass DEEP), then
// played on with the same pieces by the label player (ADAPT2, PRICE2), luck out, up to 20 pieces, noting the value after 3, 5, 10 and 20. The race's own coming pieces are never used.
// What a landing's gap to the choice is likely to be follows from all of these: THINK is tools/think.py's file of how they go together, for boards where holes matter and others.
// Playouts come in rounds of 32, each round for the landings still worth it: those whose expected gain from doubling their playouts is over WORTH points a playout. At most MOST playouts a landing.
// Prints race.c's lines with, at the end, close calls, moves changed, playouts, and seconds. TIMES and RACES as race.c. WORTH=0 is the record player.
#define main race_main
#include "race.c"
#undef main
enum {Most=6,Marks=4,Round=32};static const int marks[Marks]={3,5,10,20};
static float pieceValues(const Board *b,int left,float *f,Board *to){ // as headroom.c; to: the greedy landing of each piece
 float z[Scores],sum=0;if(b->finished||left<=0){memset(f,0,7*sizeof*f);return 0;}
 prunePass(b,left,z);
#if SWIFT
 Skyline sky;skylineOf(b,&sky);
#endif
 for(int q=0;q<7;q++){Board a[MAXC];float u[MAXC];int o[1];
#if SWIFT
  skyline=&sky;
#endif
  int k=ranked(b,q,left-1,a,u,o,1,z,0);
#if SWIFT
  skyline=0;
#endif
  f[q]=k?u[o[0]]:0;if(k)to[q]=a[o[0]];else{to[q]=*b;to[q].finished=1;}sum+=f[q];}
 return sum/7;
}
static int holesIn(const Board *b){int n=0;for(int j=0;j<10;j++)n+=bitLength(b->cols[j])-__builtin_popcount(b->cols[j]);return n;}
static float env(const char *n,float d){return getenv(n)?atof(getenv(n)):d;}
static struct {float B[3][5],S[5][5],V[4][4];} fit_[2];
static void thinkSetup(void){FILE *f=fopen(getenv("THINK"),"r");assert(f);for(int g=0;g<2;g++){float *p=(float*)(fit_+g);for(int i=0;i<15+25+16;i++)assert(fscanf(f,"%f",p+i)==1);}fclose(f);}
static float weights(int g,int n,float *w){ // of the marks' means after n playouts, for the gap to come; returns how much of its variance they explain
 double a[Marks][Marks+1];
 for(int i=0;i<Marks;i++){for(int j=0;j<Marks;j++)a[i][j]=fit_[g].S[i][j]+fit_[g].V[i][j]/n+(i==j);a[i][Marks]=fit_[g].S[i][4];}
 for(int i=0;i<Marks;i++)for(int j=0;j<Marks;j++)if(j!=i){double q=a[j][i]/a[i][i];for(int k=i;k<=Marks;k++)a[j][k]-=q*a[i][k];}
 float v=0;for(int i=0;i<Marks;i++){w[i]=a[i][Marks]/a[i][i];v+=w[i]*fit_[g].S[i][4];}return v;
}
static float hope(float gap,float sd){float t=gap/sd;return sd>0?sd*(expf(-t*t/2)*.39894228f-t*.5f*erfcf(t*.70710678f)):0;} // mean of max(0, x) for x around -gap
int main(int argc,char **argv){
 assert(argc==4);loadNetwork(argv[3]);pruneSetup();adaptiveSetup();thinkSetup();
 __typeof__(fitted) strong=fitted;float strongPrice=price,usual=massReplies,margin=env("MARGIN",60),deep=env("DEEP",.95),worth=env("WORTH",0);int most=env("MOST",4096);
 setenv("ADAPT",getenv("ADAPT2"),1);setenv("PRICE",getenv("PRICE2"),1);adaptiveSetup();__typeof__(fitted) cheap=fitted;float cheapPrice=price;price=strongPrice;
 FILE *times=getenv("TIMES")?fopen(getenv("TIMES"),"w"):0;if(times)fprintf(times,"block,race,left,piece,height,us,points,rows\n");
 int from=0,to=255;if(getenv("RACES"))assert(sscanf(getenv("RACES"),"%d-%d",&from,&to)==2&&from>=0&&to<256);
 printf("block,race,points,topped,tetrises,lines,pieces,nes,close,changed,playouts,seconds\n");
 for(int j=atoi(argv[1]);j<=atoi(argv[2]);j++)for(int i=from;i<=to;i++){
  Pieces r={47319980+j*256+i};Board b={0};int h=RACE_H,nes=0,close=0,changed=0;long played=0;static const int rule[5]={0,40,100,300,1200};clock_t start=clock();
  for(;h>0&&!b.finished;h--){
   int piece=nextPiece(&r);Board before=b;fitted=strong;Board chosen=decide(b,piece,h);
   if(worth>0&&h>1&&!chosen.finished){
    Board a[MAXC],c[Most]={chosen};float v[MAXC],own[Most],far[Most];int n=choices(&b,piece,a),k=1;moreHere=0;massReplies=usual;
    own[0]=(chosen.score-b.score)+ahead(chosen,h-1,1);
    for(int x=0;x<n;x++)v[x]=a[x].finished||!memcmp(a[x].rows,chosen.rows,sizeof chosen.rows)?-INFINITY:(a[x].score-b.score)+ahead(a[x],h-1,1);
    while(k<Most&&n){int m=0;for(int x=0;x<n;x++)if(v[x]>v[m])m=x;if(!(v[m]>own[0]-margin))break;c[k]=a[m];own[k++]=v[m];v[m]=-INFINITY;}
    if(k>1){
     close++;memset(memo,0,sizeof memo);massReplies=deep;for(int x=0;x<k;x++)far[x]=(c[x].score-b.score)+ahead(c[x],h-1,2);memset(memo,0,sizeof memo);massReplies=usual;
     int g=holesIn(&b)>1;for(int x=0;x<k;x++)g|=holesIn(c+x)>holesIn(&b);
     float line[Most][5]={{0}},w[Marks],mean[Most]={0};double sum[Most][Marks]={{0}};int in[Most],got[Most]={0},best=0;
     for(int x=0;x<k;x++){in[x]=1;if(x)for(int m=0;m<5;m++)line[x][m]=(own[x]-own[0])*fit_[g].B[0][m]+(far[x]-far[0])*fit_[g].B[1][m]+fit_[g].B[2][m];mean[x]=line[x][4];}
     fitted=cheap;price=cheapPrice;
     for(int t=0;t<most;t+=Round){
      // The choice is what gaps are measured from, so it's played as long as anything is.
      float now=t?weights(g,t,w):0,then=weights(g,t?2*t:Round,w),sd=sqrtf(fmaxf(then-now,0));int alive=0,cost=t?t:Round;
      for(int x=0;x<k;x++)if(mean[x]>mean[best]&&got[x]==t)best=x;
      for(int x=1;x<k;x++){
       if(!in[x])continue;
       float gap=x==best?INFINITY:mean[best]-mean[x];if(x==best)for(int y=0;y<k;y++)if(y!=best&&(in[y]||!y))gap=fminf(gap,mean[best]-mean[y]); // the leader is worth playing if it may fall behind
       if(hope(gap,sd)/(2*cost)<worth)in[x]=0;else alive++;
      }
      if(!alive)break;
      if(best&&!in[best]&&got[best]==t)in[best]=1; // rivals are compared with the leader on the same pieces
      for(int e=t;e<t+Round;e++)for(int x=0;x<k;x++)if(in[x]||!x){
       Pieces q={(uint32_t)mix64(((uint64_t)(uint32_t)(47319980+j*256+i)<<32)+h*65536ull+e+0x7417bull)};Board s=c[x],go[7];int left=h-1,at=0;float luck=0,f[7];played++;
       for(int u=0;;u++){
        int end=s.finished||left<=0||u==marks[Marks-1];float z=pieceValues(&s,left,f,go);
        while(at<Marks&&(u==marks[at]||end))sum[x][at++]+=(s.score-b.score)-luck+z;
        if(end)break;
        int y=nextPiece(&q);luck+=f[y]-z;showGame(&s,left);s=adaptive(s,y,left);left--;
       }
      }
      weights(g,t+Round,w);
      for(int x=0;x<k;x++)if(in[x]||!x){got[x]=t+Round;mean[x]=0;if(x){mean[x]=line[x][4];for(int m=0;m<Marks;m++)mean[x]+=w[m]*((sum[x][m]-sum[0][m])/got[x]-line[x][m]);}}
     }
     best=0;for(int x=1;x<k;x++)if(mean[x]>mean[best])best=x;
     if(best){changed++;chosen=c[best];}
     price=strongPrice;
    }
   }
   b=chosen;nes+=rule[b.linesCleared-before.linesCleared];
   if(times){
    fprintf(times,"%d,%d,%d,%d,%d,0,%d,",j,i,h,piece,maxHeight(&before),b.score-before.score);
    for(int y=20-maxHeight(&before);y<20;y++)fprintf(times,"%03x",before.rows[y]);
    fputc('\n',times);
   }
  }
  printf("%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%ld,%.1f\n",j,i,b.score,b.finished,b.tetrises,b.linesCleared,RACE_H-h,nes,close,changed,played,(double)(clock()-start)/CLOCKS_PER_SEC);fflush(stdout);
 }
}
