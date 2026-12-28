/* Every landing of a bank of boards (src/tentime.c's, a board and a piece each), as boards for `tenrival says`, to compare landings by the chance the app shows (tools/tenshowngaps.py).
     tenbank BANK OUT     OUT.boards and OUT.claims as src/tenreplay.c writes them: pieces to come after the landing, 0, and the exact chance where it's known from 8 to come (-1 where it isn't). OUT.csv: board,landing in the same order, numbered as `tenrival landings` does. Built as src/tenrival.c (tools/tenrefit.sh has the line), whose choices() it must share. */
#define INSIDE
#include "tenpick.c"
#undef main
int main(int argc,char**argv){
 assert(argc==3);init(1);tenSetup();tenDepth=8;struct{int h,p;float v,take;Board b;}t;FILE*f=fopen(argv[1],"rb"),*o[3];const char*end[3]={"boards","claims","csv"};char name[600];assert(f);for(int i=0;i<3;i++){snprintf(name,600,"%s.%s",argv[2],end[i]);o[i]=fopen(name,"wb");assert(o[i]);}
 fputs("board,landing\n",o[2]);
 for(int k=0;fread(&t,sizeof t,1,f)==1;k++){Board a[MAXC];int m=choices(&t.b,t.p,a);for(int i=0;i<m;i++){int n=t.h-1;float v,q[3]={n,0,-1};uint16_t w[20];if(dead(a+i,n))q[2]=0;else if(n<=8&&tenKnown(a+i,n,&v))q[2]=v;for(int y=0;y<20;y++)w[y]=a[i].rows[y];fwrite(w,2,20,o[0]);fwrite(q,4,3,o[1]);fprintf(o[2],"%d,%d\n",k,i);}}
 for(int i=0;i<3;i++)assert(!fclose(o[i]));return 0;}
