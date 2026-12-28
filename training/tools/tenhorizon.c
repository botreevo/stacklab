/* How long should a lesson's playout run? (PLAN.md, "The pilot: how long should a playout run?")
     tenhorizon BANK LANDINGS MODEL H...     built as src/tentime.c. LANDINGS: what src/tenlost.c wrote. PART=i,n takes every n-th board.
   Each landing is played on GROUPS (8) x EACH (8) times for H pieces by shortPlay in src/tenplay.c, the luck out, the same pieces for a board's landings. A line a landing and H: board,landing,H,seconds a playout,then each group's mean chance. */
#define main tentimeMain
#include "../src/tentime.c"
#undef main
int main(int argc,char**argv){
 char*mine[3]={0,0,argv[3]};setup(3,mine);tenSetup();searchSetup();if(getenv("BELIEVE"))believeSetup(atof(getenv("BELIEVE")));int G=getenv("GROUPS")?atoi(getenv("GROUPS")):8,E=getenv("EACH")?atoi(getenv("EACH")):8,part=0,parts=1;if(getenv("PART"))sscanf(getenv("PART"),"%d,%d",&part,&parts);
 FILE*f=fopen(argv[1],"rb"),*g=fopen(argv[2],"r");assert(f&&g);static char line[20000];int row=0;
 while(fgets(line,sizeof line,g)){int k,h,many,used;float v,w;if(!strchr(line,'\n')||sscanf(line,"%d,%d,%f,%f,%d%n",&k,&h,&v,&w,&many,&used)!=5||many<2||row++%parts!=part)continue;
  Taken t;assert(!fseek(f,(long)k*sizeof t,SEEK_SET)&&fread(&t,sizeof t,1,f)==1&&t.h==h);Board a[MAXC];int m=choices(&t.b,t.p,a);char*s=line+used;
  for(int i=0;i<many;i++){int j=-1;sscanf(s,",%d",&j);assert(j>=0&&j<m);for(int c=0;c<4+3*8;c++){s=strchr(s+1,',');if(!s)break;}assert(s||i==many-1);
   for(int q=4;q<argc;q++){int H=atoi(argv[q]);double x[64]={0};struct timespec A,B;clock_gettime(CLOCK_MONOTONIC,&A);for(int u=0;u<G;u++)for(int r=0;r<E;r++){double l,y=shortPlay(a[j],h-1,(Pieces){mix64(mix64(k+0x40717ull)+u*1000+r)},H,&l);x[u]+=(y-l)/E;}clock_gettime(CLOCK_MONOTONIC,&B);
    printf("%d,%d,%d,%.4g",k,j,H,((B.tv_sec-A.tv_sec)+1e-9*(B.tv_nsec-A.tv_nsec))/G/E);for(int u=0;u<G;u++)printf(",%.5g",x[u]/12.25);puts("");}}}
 return 0;}
