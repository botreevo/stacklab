/* As judge.c, with a race network (zen.c, CAP pieces on its clock) as the judge: how bad a piece is is minus the points it
   expects from here to the end of the race if that's the piece, played as well as it can. Whoever deals calls judgeLeft
   first, with the pieces to come after this one. */
#define main unused_main
#include "zen.c"
#undef main
static int left=CAP-1;
__attribute__((visibility("default"))) void judgeLeft(int n){left=n;}
__attribute__((visibility("default"))) void judgeOpen(const char *model){initTables();initBasis();readNet(model,&s.target);build(&s.target,&slow);}
__attribute__((visibility("default"))) void judgeRisks(const uint16_t *rows,double *x){
 Board b={0};for(int i=0;i<20;i++){b.rows[i]=rows[i];for(int j=0;j<10;j++)if(rows[i]>>j&1)b.cols[9-j]|=1u<<(19-i);}
 for(int q=0;q<7;q++){Board a=move(b,q,left);x[q]=a.finished?0:-(a.score+forecast(a,left,NULL));}
}
