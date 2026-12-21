// Finite-difference check of backward() for one shape: test_distil SHAPE
#define TEST
#include "distil.c"
int main(int argc,char **argv){
  initTables(); parse(argv[1]); Pieces g={5}; static float G[MaxParams]; static Act a; static Table T;
  for(int i=0;i<np;i++) P_[i]=.3*(uniform(&g)-.5);
  Board b={0}; for(int i=0;i<14;i++){ Board c[MAXC]; int n=choices(&b,nextPiece(&g),c); Board x=c[(int)(uniform(&g)*n)]; if(!x.finished) b=x; }
  tabulate(P_,&T); forward(P_,&T,&b,70,&a); flipTo(P_,Q_); static float g0[MaxParams]; backward(&a,1,g0); flipBack(g0,G);
  double err=0,mag=0; int used=0;
  for(int k=0;k<3000;k++){ int i=(int)(uniform(&g)*np); float o=P_[i],h=.05f;
    P_[i]=o+h; tabulate(P_,&T); double u=forward(P_,&T,&b,70,&a); P_[i]=o-h; tabulate(P_,&T); u-=forward(P_,&T,&b,70,&a); P_[i]=o;
    u/=2*h; err+=(u-G[i])*(u-G[i]); mag+=u*u; used+=G[i]!=0; }
  printf("%-34s %7d weights, relative gradient error %.4f, %d of 3000 nonzero\n",argv[1],np,sqrt(err/mag),used); return !(err<.0025*mag);
}
