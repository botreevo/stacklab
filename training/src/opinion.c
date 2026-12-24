/* Another network's opinion of a landing, as a library that looks.c mixes into the player it weakens (OPINION there).
   Built as that network's own player is: with -DDROP=1 a goals network, whose opinion is its log odds of the goal, else a points network
   (KIND=3 in mode.c), whose opinion is the points of the landing and those it expects after it.
   For models/early/totals-238-*: gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DKIND=3 -DDELTA=0 -DSPATIAL=0
     -DLONG_CYCLE=1 -DCAP=340 -DCOLUMNS=3 -DBUMPS=0 -DWIDTH=14 -shared -fPIC -fvisibility=hidden -Wl,-Bsymbolic src/opinion.c -lm -ldl -o opinion.so */
#include <stdint.h>
#if DROP
#define DROP_PARTS
#include "dropplay.c"
#else
#define PLAYERS_ONLY
#include "mode.c"
#endif
#define SEEN __attribute__((visibility("default")))
SEEN void opinionOpen(char *net){
#if DROP
 units=Features;exactly=0;whole=1;initTables();initBasis();tableSetup();model(net);build(&s.target,&slow);
#else
 openPlayer(net);
#endif
}
SEEN double opinionOf(const uint16_t *rows,int lines,int left,int more){ // after the landing: the board, lines it cleared, pieces left and Tetrises still wanted
 Board b={0};for(int y=0;y<20;y++)for(int x=0;x<10;x++)if(rows[y]>>(9-x)&1)flip(&b,y,x);
#if DROP
 (void)lines;float p[K];says(&b,left,p);return p[more-1];
#else
 (void)more;return LINE_SCORES[lines]+forecast(b,left,NULL);
#endif
}
