// The generator network as a library for other harnesses: greedy value (head 0) of a board, in points.
#define TS_LIBRARY
#include "ts.c"
int gen_load(const char *path){initTables();return loadWeights(path,V,12);}
float gen_value(const uint32_t *cols,const uint16_t *rows,int linesLeft){
 Board b;memset(&b,0,sizeof b);memcpy(b.cols,cols,sizeof b.cols);memcpy(b.rows,rows,sizeof b.rows);
 b.linesMax=linesLeft;float v[2];valueNetFast(&b,v);return v[0];
}
// Weight array i of the loaded network, in file order, for harnesses with their own forward pass.
const float *gen_weights(int i){return V[i].data;}
