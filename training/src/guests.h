/* GUESTS=1: networks of other shapes join the average in value() (eval.c). GUESTS=2: they are the average, and the player's own network is left out. GUESTS=LIBRARY:NETWORK,... in the environment, a network prefixed m: sees the mirror image. LIBRARY is
   src/guest.c built with that network's own shape and -shared -fPIC -fvisibility=hidden -Wl,-Bsymbolic, one copy of the file for each network. */
#include <dlfcn.h>
static int guests=-1;static double (*guest[16])(const void*,int);
static void guestsOpen(void){char*list=getenv("GUESTS"),*s;guests=0;if(!list)return;list=strdup(list);for(s=strtok(list,",");s;s=strtok(0,",")){char*net=strchr(s,':');assert(net&&guests<16);*net++=0;void*lib=dlopen(s,RTLD_NOW|RTLD_LOCAL);if(!lib)fprintf(stderr,"%s\n",dlerror());assert(lib);
 ((void(*)(char*,int))dlsym(lib,"guestOpen"))(net,sizeof(Board));guest[guests]=(double(*)(const void*,int))dlsym(lib,"guestSays");for(int i=0;i<guests;i++)assert(guest[i]!=guest[guests]);guests++;}}
static double guestsSay(const Board*b){double sum=0;for(int i=0;i<guests;i++)sum+=guest[i](b,b->horizon);return sum;}
