/* As judge.c, with a judge that plays for Tetrises too: how bad a piece is is how little its best landing is worth
   to a network from both.c, at the price in JUDGE_PRICE. Only the order means anything, so DESIGN=size can't use it. */
#define TESTING
#include "both.c"
#undef TESTING
__attribute__((visibility("default"))) void judgeOpen(const char *model){
 setPrice(atof(getenv("JUDGE_PRICE")));
 initTables();initBasis();FILE *f=fopen(model,"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.target,&slow);
}
__attribute__((visibility("default"))) void judgeRisks(const uint16_t *rows,double *x){
 Board b={0},to;for(int i=0;i<20;i++){b.rows[i]=rows[i];for(int j=0;j<10;j++)if(rows[i]>>j&1)b.cols[9-j]|=1u<<(19-i);}
 b.horizon=1;Base base;Cache c;ready(&b,&s.target,&slow,&base,&c);
 for(int q=0;q<7;q++){Pair v=pick(&b,q,&s.target,&slow,&base,&to);x[q]=to.finished?price:price*exp(v.risk)-1000.*v.points;}
}
