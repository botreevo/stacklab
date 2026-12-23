/* A slip: the piece lands one column off, or in another rotation at the same column, dropped straight down. Fills `out` with those
   landings of `piece` on b, given where it was meant to land, and returns how many there are. Include after board.h. */
#pragma once
static int nearLandings(const Board *b,int piece,const Board *meant,Board *out){
 int g[MAXC],r[MAXC],c[MAXC],h[10],n=placements(b,piece,g,r,c,h),at=-1,found=0;
 for(int i=0;i<n&&at<0;i++){Board x=after(b,g[i],r[i],c[i]);if(!memcmp(x.rows,meant->rows,sizeof x.rows))at=i;}
 assert(at>=0);
 for(int i=0;i<n;i++)if(g[i]==g[at]?abs(c[i]-c[at])==1:c[i]==c[at]){
  int top=1;for(int j=0;j<n;j++)if(g[j]==g[i]&&c[j]==c[i]&&r[j]<r[i])top=0; // a straight drop stops at the highest landing
  if(top)out[found++]=after(b,g[i],r[i],c[i]);
 }
 return found;
}
