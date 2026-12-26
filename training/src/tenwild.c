/* How often networks make wild claims: over every landing of every piece on the boards of PREFIX.claims/.boards (one in EVERY of them), both ways round, the larger taken.
     EVERY=10 tenwild NET.bin,NET.bin,... PREFIX...     a line for each landing where one network says at least LEAST (.01) and TIMES (10) times what every other does:
   prefix, board's number, pieces to come after the landing, piece, which network, then each network's claim x 12.25 one way and mirrored, then the rows as hex. Last: landings looked at. CAPPED=1: the cap goes on the second network only (0: the first), and SIDE=1 asks that one as tenboth's SIDE does. Build as src/tenboth.c */
#define main other
#include "tenboth.c"
#undef main
int main(int argc,char**argv){
 int nets=0;static Net net[8];static Table t[8];init(1);for(char*s=strtok(argv[1],",");s;s=strtok(0,",")){FILE*f=fopen(s,"rb");assert(f&&fread(net+nets,sizeof*net,1,f)==1);fclose(f);build(net+nets,t+nets);nets++;}
 int every=getenv("EVERY")?atoi(getenv("EVERY")):10;double least=getenv("LEAST")?atof(getenv("LEAST")):.01,times=getenv("TIMES")?atof(getenv("TIMES")):10;long looked=0;int which=getenv("CAPPED")?atoi(getenv("CAPPED")):-1;
 for(int p=2;p<argc;p++){char name[500];snprintf(name,500,"%s.claims",argv[p]);FILE*c=fopen(name,"rb");snprintf(name,500,"%s.boards",argv[p]);FILE*b=fopen(name,"rb");assert(c&&b);float q[3];uint16_t r[20];
  for(long at=0;fread(q,4,3,c)==3&&fread(r,2,20,b)==20;at++){int n=q[0];if(at%every||n<12||n!=q[0])continue;Board x={0},m;for(int y=0;y<20;y++)x.rows[y]=r[y];columns(&x);if(dead(&x,n))continue;
   for(int k=0;k<7;k++){Board a[MAXC];int z=choices(&x,k,a);for(int i=0;i<z;i++)if(!dead(a+i,n-1)){looked++;mirror(a+i,&m);float s[8][2],top[8];int hi=0;for(int j=0;j<nets;j++){capped=j==which;s[j][0]=says(a+i,n-1,net+j,t+j);s[j][1]=says(&m,n-1,net+j,t+j);if(capped&&getenv("SIDE"))s[j][0]=s[j][1]=sided(a+i,&m,n-1,net+j,t+j);top[j]=fmaxf(s[j][0],s[j][1]);if(top[j]>top[hi])hi=j;}
     float next=0;for(int j=0;j<nets;j++)if(j!=hi)next=fmaxf(next,top[j]);if(top[hi]>=least&&top[hi]>=times*next){printf("%s,%ld,%d,%d,%d",argv[p],at,n-1,k,hi);for(int j=0;j<nets;j++)printf(",%.3g,%.3g",s[j][0],s[j][1]);printf(",");for(int y=0;y<20;y++)printf("%03x",a[i].rows[y]);puts("");}}}}
  fclose(c);fclose(b);}
 printf("looked,%ld\n",looked);
}
