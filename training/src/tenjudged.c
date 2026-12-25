/* A cheap score for a perfect-ten network that means to predict its games with search (PLAN.md, "What predicts a network's perfect tens with search?"): which landings it chooses on kept boards, and what other networks make of them.
     tenjudged picks BANK MODEL > PICKS     a line a board of src/tentime.c's BANK: number, pieces to come with the move, how much the board counts for, the landings (their places in the list of choices, the same for every network) chosen by the network alone, looking one piece on, and by today's search
     tenjudged worth BANK MODEL LIST > WORTH     LIST: a line a board, its number and then the landings to value. A line for each: number, landing, ln of the chance by the network, two pieces ahead and three as today's search looks
   PART=i,n takes every n-th board. Built and set as src/tentime.c with today's settings in ONE, TWO and SHAPE1 and 2. A network that isn't of the usual shape needs its own build. Put together by tools/tenjudged.py */
#define main tentimeMain
#include "tentime.c"
#undef main
int main(int argc,char**argv){
 int worth=argc==5&&!strcmp(argv[1],"worth");assert(worth||(argc==4&&!strcmp(argv[1],"picks")));char*mine[]={0,0,argv[3]};setup(3,mine);tenSetup();searchSetup();tenDepth=8;held=calloc(1<<HeldBits,sizeof*held);
 int most,part=0,parts=1;float within,near[2]={-1,-1};assert(sscanf(getenv("ONE"),"%d %f",&most,&within)==2);near[0]=atof(getenv("TWO"));for(int i=0;i<2;i++){char name[8];sprintf(name,"SHAPE%d",i+1);shapeOf(shape+i,getenv(name),i+1);shape[i].id=i+1;}
 if(getenv("PART"))sscanf(getenv("PART"),"%d,%d",&part,&parts);FILE*f=fopen(argv[2],"rb"),*l=worth?fopen(argv[4],"r"):0;assert(f&&(!worth||l));Taken t;char line[4000];
 for(int k=0;fread(&t,sizeof t,1,f)==1;k++){
  if(worth)assert(fgets(line,sizeof line,l));if(k%parts!=part)continue;Board a[MAXC];int m=choices(&t.b,t.p,a);
  if(worth){int used,at,n;char*c=line;assert(sscanf(c,"%d%n",&n,&used)==1&&n==k);for(c+=used;sscanf(c,"%d%n",&at,&used)==1;c+=used){assert(at>=0&&at<m);float v=value(a[at],t.h-1),one=lookOn(a+at,t.h-1,1,shape),two=lookOn(a+at,t.h-1,2,shape+1);printf("%d,%d,%.5f,%.5f,%.5f\n",k,at,logf(fmaxf(v/TENPAY,1e-30)),logf(fmaxf(one/TENPAY,1e-30)),logf(fmaxf(two/TENPAY,1e-30)));}continue;}
  float u[MAXC],w[MAXC],high=-1;int best=0,one=0;for(int j=0;j<m;j++){u[j]=value(a[j],t.h-1);if(u[j]>u[best])best=j;}
  if(!m||u[best]<=0){printf("%d,%d,%.6g,-1,-1,-1\n",k,t.h,t.v/t.take);continue;}
  memcpy(w,u,m*sizeof*u);for(int c=0;c<most&&c<m;c++){int i=0;for(int j=1;j<m;j++)if(w[j]>w[i])i=j;if(c&&w[i]<u[best]*expf(-within))break;w[i]=-1;float v=lookOn(a+i,t.h-1,1,shape);if(v>high)high=v,one=i;}
  printf("%d,%d,%.6g,%d,%d,%d\n",k,t.h,t.v/t.take,best,one,searched(a,u,m,t.h-1,most,within,near));}
}
