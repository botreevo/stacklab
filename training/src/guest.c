/* One network for ten Tetrises as a library, for GUESTS in eval.c (guests.h). Built as that network's own player, as a library. */
#define ONLYVAL 1
#include "eval.c"
#define SEEN __attribute__((visibility("default")))
SEEN void guestOpen(char*net,int size){assert(size==sizeof(Board));char*a[]={0,0,net};setup(3,a);}
SEEN double guestSays(const Board*x,int n){Board b=*x;b.horizon=n;if(reflect[0])b=flipped(b);b.horizon=n;Cache c;return network(&b,0,&c);}
