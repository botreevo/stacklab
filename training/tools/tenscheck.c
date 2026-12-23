/* Replays the solutions of tools/tenshare.cpp by the game's own rules (src/board.h): each landing has to be one of placements(), nothing may end
   the game, and it has to come to ten Tetrises, forty lines and an empty board. Reads its lines on stdin; fails on the first that doesn't.
     gcc -O2 -Isrc -o tenscheck tools/tenscheck.c -lm */
#include <assert.h>
#include "board.h"
int main(void){
 static char line[2000];int good=0,seen=0;initTables();
 while(fgets(line,sizeof line,stdin)){
  char *f[9];int n=0;for(char *p=strtok(line,",\n");p&&n<9;p=strtok(0,",\n"))f[n++]=p;assert(n==9);seen++;if(strcmp(f[4],"solved"))continue;
  Board b={0};assert(strlen(f[7])==100&&strlen(f[8])==800);
  for(int i=0;i<100;i++){
   int piece=f[7][i]-'0',g[MAXC],r[MAXC],c[MAXC],h[10],k=placements(&b,piece,g,r,c,h),found=-1;Board want=b;
   for(int j=0;j<4;j++){int x=f[8][8*i+2*j]-'0',y=f[8][8*i+2*j+1];y=y<='9'?y-'0':y-'a'+10;assert(!getCell(&want,19-y,x));flip(&want,19-y,x);}
   for(int j=0;j<k&&found<0;j++){Board a=b;for(int q=0;q<16;q++)if(g[j]&1<<(15-q)&&r[j]+q/4>=0)flip(&a,r[j]+q/4,c[j]+q%4);if(!memcmp(a.rows,want.rows,sizeof a.rows))found=j;}
   if(found<0){printf("deal %s: piece %d can't get there\n",f[1],i+1);return 1;}
   b=after(&b,g[found],r[found],c[found]);if(b.finished){printf("deal %s: topped out at piece %d\n",f[1],i+1);return 1;}
  }
  for(int i=0;i<20;i++)assert(!b.rows[i]);
  if(b.tetrises!=10||b.linesCleared!=40){printf("deal %s: %d Tetrises, %d lines\n",f[1],b.tetrises,b.linesCleared);return 1;}
  good++;
 }
 printf("%d lines, %d solutions, all good\n",seen,good);
}
