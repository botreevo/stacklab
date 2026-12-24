// revalue MODEL < LANDINGS : what the search makes of landings chosen before, two pieces ahead, as in headroom.c.
// LANDINGS are the lines playfit.c reads. Prints each with its search value replaced by this network's. Build as headroom.c.
#ifndef DEEPER // 1: two pieces ahead; 0: one, as a fast player mostly looks
#define DEEPER 1
#endif
#define main race_main
#include "race.c"
#undef main
int main(int argc,char **argv){
 assert(argc==2);loadNetwork(argv[1]);pruneSetup();adaptiveSetup();static char line[600];
 while(fgets(line,sizeof line,stdin)){
  int seed,race,at,left,c,points,end;float own;char r[2][64];
  assert(sscanf(line,"%d,%d,%d,%d,%d,%d,%f,%60[0-9a-f],%60[0-9a-f]%n",&seed,&race,&at,&left,&c,&points,&own,r[0],r[1],&end)==9);
  Board b[2]={0};for(int k=0;k<2;k++)for(int y=0;y<20;y++){char h[4]={r[k][3*y],r[k][3*y+1],r[k][3*y+2]};int w=strtoul(h,0,16);for(int x=0;x<10;x++)if(w>>(9-x)&1)flip(b+k,y,x);}
  showGame(b,left);printf("%d,%d,%d,%d,%d,%d,%.1f,%s,%s%s",seed,race,at,left,c,points,points+ahead(b[1],left-1,DEEPER),r[0],r[1],line+end);
 }
}
