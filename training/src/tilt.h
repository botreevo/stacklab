// The adversary that blocks nothing: see TILT in live.c. Needs board.h.
#pragma once
static void tilted(const double *x,double s,double *p){
 for(int i=0;i<7;i++){
  int below=0,same=0;for(int j=0;j<7;j++){below+=x[j]<x[i];same+=x[j]==x[i];}
  p[i]=(1+s*(below+(same+1)/2.-4)/3)/7;
 }
}
// The piece it deals, given the seven risks.
static int dealTilted(const double *x,double s,Pieces *rng){
 double p[7],u=uniform(rng);tilted(x,s,p);for(int i=0;i<6;i++)if((u-=p[i])<0)return i;return 6;
}
