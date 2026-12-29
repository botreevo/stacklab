/* Landings played on as src/tenlost.c plays them, for picks it hadn't played: the same pieces and the same count, so they can stand beside its lines.
     tenlostone BANK LIST MODEL     built and set as tenlost. LIST: board,landing a line, in the bank's order. PART=i,n takes every n-th line.
   A line each: board,to_come,landing, then for each group the mean chance and the two means of luck. */
#define JUDGE_ONLY
#include "tenlost.c"
int main(int argc,char**argv){
 assert(argc==4);if(getenv("DROP"))drop=atof(getenv("DROP"));char*mine[3]={0,0,argv[3]};setup(3,mine);tenSetup();searchSetup();tenDepth=10;countUpTo(17,getenv("LIMIT")?atol(getenv("LIMIT")):20000);if(getenv("BELIEVE"))believeSetup(atof(getenv("BELIEVE")));held=calloc(1<<HeldBits,sizeof*held);
 int part=0,parts=1,G=getenv("GROUPS")?atoi(getenv("GROUPS")):8,E=getenv("EACH")?atoi(getenv("EACH")):40;if(getenv("PART"))sscanf(getenv("PART"),"%d,%d",&part,&parts);
 FILE*f=fopen(argv[1],"rb"),*g=fopen(argv[2],"r");assert(f&&g);Taken t;int at=-1,k,j,line=0;
 while(fscanf(g,"%d,%d",&k,&j)==2){while(at<k){assert(fread(&t,sizeof t,1,f)==1);at++;}assert(at==k);if(line++%parts!=part)continue;Board a[MAXC];int m=choices(&t.b,t.p,a);assert(j<m);printf("%d,%d,%d",k,t.h,j);
  for(int h=0;h<G;h++){double S[3]={0};for(int r=0;r<E;r++){double l[2],x=playOn(a[j],t.h-1,(Pieces){mix64(mix64(k+0x105711ull)+h*1000+r)},l);S[0]+=x/E;S[1]+=l[0]/E;S[2]+=l[1]/E;}printf(",%.5g,%.5g,%.5g",S[0],S[1],S[2]);}puts("");fflush(stdout);}
 return 0;}
