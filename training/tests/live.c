// The survival trainer's targets against a direct calculation that values every landing from scratch.
#define TEST
#include "../src/live.c"
int main(void){
 init(31);chance.state=5;int dead=0,tall=0;double worst=0;
 for(int r=0;r<18;r++){
  tilting=r>=16;strength=r<12?0:r<14?.5:r<16?.25:.75; // the last rounds face the adversary
  gather();
  for(int i=0;i<N;i+=7){
   double risk=0,x[7];
   for(int q=0;q<7;q++){
    Board c[MAXC];int n=choices(&buf[i].b,q,c);double low=1;
    for(int k=0;k<n;k++)if(!c[k].finished){Cache z;c[k].horizon=1;low=fmin(low,exp(forward(c+k,&s.target,&slow,&z)+START));}
    risk+=x[q]=low;dead+=low==1;
   }
   if(tilting){ // sorted, best for the player first; ties cannot matter to the average
    risk=0;for(int a=0;a<7;a++)for(int c=a+1;c<7;c++)if(x[c]<x[a]){double t=x[a];x[a]=x[c];x[c]=t;}
    for(int q=0;q<7;q++)risk+=(1+strength*(q-3)/3)*x[q];
   }else if(strength>0){ // every set of pieces the adversary could leave, by brute force
    risk=0;int k=(int)(7*strength);double odd=7*strength-k;
    for(int extra=0;extra<2;extra++){
     double y[7],sum=0;memcpy(y,x,sizeof y);
     for(int gone=0;gone<k+extra;gone++){int best=-1;for(int q=0;q<7;q++)if(y[q]>=0&&(best<0||y[q]<y[best]))best=q;y[best]=-1;}
     for(int q=0;q<7;q++)if(y[q]>=0)sum+=y[q];
     risk+=7*(extra?odd:1-odd)*sum/(7-k-extra);
    }
   }
   worst=fmax(worst,fabs(buf[i].y-log(DISCOUNT*risk/7)));tall+=maxHeight(&buf[i].b)>12;
  }
  learn();
 }
 // Dealing follows the rule: at 1/2, three or four of the best go, so the worst three share 1/2 x 1/4 + 1/2 x 1/3 each.
 strength=.5;int order[7]={0,1,2,3,4,5,6},count[7]={0};for(int i=0;i<700000;i++)count[deal(order)]++;
 for(int i=0;i<7;i++)assert(fabs(count[i]/700000.-(i<3?7/24.:i==3?1/8.:0))<.004);
 // Tilted dealing: rising chances with rank, and equal ones for equal risks.
 double risks[7]={.5,.1,.2,.2,.9,1,1},chance7[7]={4,1,2.5,2.5,5,6.5,6.5};int seen[7]={0};Pieces rng={9};
 for(int i=0;i<700000;i++)seen[dealTilted(risks,.9,&rng)]++;
 for(int i=0;i<7;i++)assert(fabs(seen[i]/700000.-(1+.9*(chance7[i]-4)/3)/7)<.004);
 assert(worst<1e-4&&tall);printf("survival targets match direct ones, largest difference %.1e, %d tall boards\n",worst,tall);
}
