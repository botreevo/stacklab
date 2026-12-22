/* As judge.c, with a modifier (modifier.h) as the judge: minus what it says each piece is worth to the player it learned
   against, whose shape this has to be built in, at the price JUDGE_PRICE and the budget BUDGET. Given the player's own
   network instead of a modifier, it judges by the player's own values, for comparison. */
#define TESTING
#include "both.c"
#undef TESTING
#if !BUDGETS
#error "judgebudget.c needs BUDGETS"
#endif
static int own;
__attribute__((visibility("default"))) void judgeOpen(const char *model){
 setPrice(atof(getenv("JUDGE_PRICE")));budgetTo(atof(getenv("BUDGET")));initTables();initBasis();
 FILE *f=fopen(model,"rb");assert(f&&!fseek(f,0,SEEK_END));own=ftell(f)!=sizeof(Modifier);fclose(f);
 if(own){readNet(model,&s.target);build(&s.target,&slow);}else modRead(model);
}
__attribute__((visibility("default"))) void judgeRisks(const uint16_t *rows,double *x){
 Board b={0},to;for(int i=0;i<20;i++){b.rows[i]=rows[i];for(int j=0;j<10;j++)if(rows[i]>>j&1)b.cols[9-j]|=1u<<(19-i);}
 b.horizon=b.budget=1;
 if(!own){double worth[7];ModCache c;modWorth(&mod.target,&b,leaning[1],price,worth,&c);for(int q=0;q<7;q++)x[q]=-worth[q];return;}
 Base base;Cache c;ready(&b,&s.target,&slow,&base,&c);
 for(int q=0;q<7;q++){Pair v=pick(&b,q,&s.target,&slow,&base,&to);x[q]=to.finished?price:price*exp(v.risk)-1000.*v.points;}
}
