// The teacher for distil_zen.c's AVERAGE build: the mean of the generator and Zen networks, as race plays it.
// Compiled apart from the student, whose shape may differ. Needs WITHGEN=1, DELTA=2 and GENERATOR_NET.
#define main race_main
#include "../src/race.c"
#undef main
void average_load(char *models){ char *argv[]={0,0,models}; setup(3,argv); }
float average_value(const void *b,int n){ return .001f*value(*(const Board *)b,n); }
