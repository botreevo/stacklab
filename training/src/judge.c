/* The fixed judge of the difficulty setting: the log risk a survival network from live.c gives each of the seven
   pieces, whoever is playing. Built as a library, so that players of any shape can face the same one.
     void judgeOpen(const char *model); void judgeRisks(const uint16_t rows[20], double x[7]);  */
#define TEST
#include "live.c"
#undef TEST
__attribute__((visibility("default"))) void judgeOpen(const char *model){
 initTables();initBasis();FILE *f=fopen(model,"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.target,&slow);
}
__attribute__((visibility("default"))) void judgeRisks(const uint16_t *rows,double *x){
 Board b={0},to;for(int i=0;i<20;i++){b.rows[i]=rows[i];for(int j=0;j<10;j++)if(rows[i]>>j&1)b.cols[9-j]|=1u<<(19-i);}
 b.horizon=1;Base base;Cache c;ready(&b,&s.target,&slow,&base,&c);
 for(int q=0;q<7;q++)x[q]=exp(safest(&b,q,&s.target,&slow,&base,&to));
}
