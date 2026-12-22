// The teacher for distil_zen.c's AVERAGE build: the mean of the generator and Zen networks, as race plays it.
// Compiled apart from the student, whose shape may differ. Needs DELTA=2, and WITHGEN=1 and GENERATOR_NET for the generator.
// The models are one argument, separated by spaces. With m: before a name, SYM, CALIBRATED or MOST they are combined as eval.c says.
#define main race_main
#include "../src/race.c"
#undef main
void average_load(char *models){ static char *argv[66]; int n=2; for(char *p=strtok(models," ");p;p=strtok(0," ")){ assert(n<66); argv[n++]=p; } setup(n,argv); }
float average_value(const void *b,int n){ return .001f*value(*(const Board *)b,n); }
