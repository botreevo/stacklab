/* The landings a search looks at, for tools/tenoff.py:   tenoff MODEL < LINES     A line: pieces to come, then twenty rows from the top as numbers. SEED=n and PIECES=k: k different pieces for each board, drawn evenly.
   A line out for each landing the pruner keeps (MASS of its odds, .90): board, piece, landing, and the twenty rows after it. Built as src/tentime.c. */
#define TENPLAY_MAIN
#include "tenplay.c"
int main(int argc,char**argv){
 assert(argc==2);char*mine[3]={argv[0],argv[0],argv[1]};setup(3,mine);searchSetup();massReplies=getenv("MASS")?atof(getenv("MASS")):.90f;uint64_t seed=atoll(getenv("SEED"));int n,k=0,pieces=atoi(getenv("PIECES"));
 for(;scanf("%d",&n)==1;k++){Board b={0};int cells=4*n;for(int y=0;y<20;y++){int r;assert(scanf("%d",&r)==1);b.rows[y]=r;for(int x=0;x<10;x++)if(r>>(9-x)&1)b.cols[x]|=1u<<(19-y),cells++;}
  assert(cells%40==0&&cells<=400);b.tetrises=10-cells/40;int bag[7];for(int i=0;i<7;i++)bag[i]=i;for(int i=0;i<pieces;i++){int j=i+mix64(seed+k*16ull+i)%(7-i),q=bag[j];bag[j]=bag[i];bag[i]=q;
   Favour f;favours(&b,n,&f);Board a[MAXC];int m=candidates(&b,q,&f,a);for(int c=0;c<m;c++){if(a[c].finished)continue;printf("%d,%d,%d",k,q,c);for(int y=0;y<20;y++)printf(",%d",a[c].rows[y]);puts("");}}}
}
