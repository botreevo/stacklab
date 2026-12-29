/* Close landings of a bank's boards, for trying playouts out: tenclose BANK FIRST BOARDS EVERY MODEL, built as src/tentime.c. Up to three landings within .12 of the network's best, board,landing a line. */
#define main tentimeMain
#include "tentime.c"
#undef main
int main(int argc,char**argv){
 assert(argc==6);char*mine[3]={0,0,argv[5]};setup(3,mine);tenSetup();searchSetup();if(getenv("BELIEVE"))believeSetup(atof(getenv("BELIEVE")));FILE*f=fopen(argv[1],"rb");assert(f);Taken t;
 for(int i=0;i<atoi(argv[3]);i++){long k=atol(argv[2])+i*atol(argv[4]);assert(!fseek(f,k*sizeof t,SEEK_SET)&&fread(&t,sizeof t,1,f)==1);if(t.h<13)continue;Board a[MAXC];float u[MAXC];int at[3],n=0,m=choices(&t.b,t.p,a);if(!m)continue;for(int j=0;j<m;j++)u[j]=value(a[j],t.h-1);float top=0;
  for(;n<3&&n<m;n++){int b=0;for(int j=1;j<m;j++)if(u[j]>u[b])b=j;if(!n)top=u[b];if(u[b]<=0||u[b]<top*expf(-.12))break;at[n]=b;u[b]=-1;}if(n>1)for(int c=0;c<n;c++)printf("%ld,%d\n",k,at[c]);}
 return 0;}
