/* The landings of a bank's boards that leave a cell in the right-hand column (tools/tenlost.py leaves them out with RIGHT=file): tenright BANK > right.csv   Built as src/tentime.c. */
#define main tentimeMain
#include "../src/tentime.c"
#undef main
int main(int argc,char**argv){initTables();FILE*f=fopen(argv[1],"rb");Taken t;puts("board,landing");for(int k=0;fread(&t,sizeof t,1,f)==1;k++){Board a[MAXC];int m=choices(&t.b,t.p,a);for(int j=0;j<m;j++)if(!a[j].finished&&a[j].cols[9])printf("%d,%d\n",k,j);}return 0;}
