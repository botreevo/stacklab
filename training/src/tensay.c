/* What a perfect-ten network says of given boards, by itself and by the best player's search, and the same boards for src/tentime.c's FROM.
     tensay MODEL OUT < BOARDS       a line a board: name, then rows from the floor up, ten 0s and 1s each. Prints name, pieces to come, and in % with the game's ending: the network, then the mean over the next piece of its best landing looked
     1, 2 and 3 pieces ahead (as today's search looks, with every landing kept), and for each of the seven next pieces the network's best landing.  Built as src/tentime.c. */
#define main tentimeMain
#include "tentime.c"
#undef main
int main(int argc,char**argv){
 assert(argc==3);char*mine[3]={0,0,argv[1]};setup(3,mine);tenSetup();searchSetup();tenDepth=10;believeSetup(atof(getenv("BELIEVE")));held=calloc(1<<HeldBits,sizeof*held);FILE*o=fopen(argv[2],"wb");assert(o);char line[600];int k=0;
 while(fgets(line,600,stdin)){char*s=strtok(line," \n");if(!s)continue;struct{int32_t pos,landing,n;Board b;}x;memset(&x,0,sizeof x);x.pos=k++;int cells=0,y=19;printf("%s",s);while((s=strtok(0," \n"))){for(int c=0;c<10;c++)if(s[c]=='1')flip(&x.b,y,c),cells++;y--;}
  int made=0;while((cells+40*made)%4||0)assert(0);if(getenv("MADE"))made=atoi(getenv("MADE"));x.b.tetrises=made;x.n=100-(cells+40*made)/4;fwrite(&x,sizeof x,1,o);
  double g=100*12.25/TENPAY;printf(",%d,%.5f",x.n,g*value(x.b,x.n));Shape z={{.999,.999,.999},{9,3,2},{8,8,5},77};pruneReplies=30;for(int d=0;d<3;d++){era++;printf(",%.5f",g*lookOn(&x.b,x.n,d,&z));fflush(stdout);}
  for(int q=0;q<7;q++){Board a[MAXC];int m=choices(&x.b,q,a);float t=0;for(int j=0;j<m;j++)t=fmaxf(t,value(a[j],x.n-1));printf(",%c %.5f","IOJLSZT"[q],g*t);}puts("");}
 fclose(o);}
