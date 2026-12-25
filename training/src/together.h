// TOGETHER=1: several self-play programs of one network shape, one a goal (src/pool.c, src/live.c), train one first part together. Included by net.h.
//   JOINT=file GOALS=n GOAL=0..n-1 in the environment; without JOINT nothing changes. The file is made fresh for each start (delete it first).
// They meet at every update() through the file, mapped by all. The shared part (kernel, rows, cols and the rows of dense that read the board) gets the mean of
// the goals' gradients, each divided by its running size, and all use goal 0's learning rate, so it stays the same in all of them to the last bit, given that
// they start alike, optimiser included, and that BATCH, MINI, EPOCHS, FOLLOW and AVERAGE are the same. The rest is each goal's own.
// WEIGHT makes a goal count more. A program that ends leaves the others waiting: the script that starts them has to stop the rest. From src/shared.c, Turbo1's.
#include <fcntl.h>
#include <pthread.h>
#include <sys/mman.h>
#include <unistd.h>
enum {Below=Spatial*D+(int)((sizeof s.net.kernel+sizeof s.net.rows+sizeof s.net.cols)/sizeof(float))};
typedef struct {volatile int ready;pthread_barrier_t bar;float rate;long at[8];float x[8][Below];} Meeting;
static Meeting *meet;static int goals,goal;static double usual;static float jointWeight=1;
static int packed(Net *g,float *x,int out){ // out: from the network to x, else back
 int n=0;
#define PART(q,size) do{if(out)memcpy(x+n,q,size);else memcpy(q,x+n,size);n+=(size)/sizeof(float);}while(0)
 PART(g->kernel,sizeof g->kernel);PART(g->rows,sizeof g->rows);PART(g->cols,sizeof g->cols);PART(g->dense,Spatial*sizeof g->dense[0]);
#undef PART
 return n;
}
static void sameAll(Net *g,const char *what){ // stops unless every goal has the same shared part here
 int n=packed(g,meet->x[goal],1);pthread_barrier_wait(&meet->bar);
 if(memcmp(meet->x[goal],meet->x[0],n*sizeof(float))){fprintf(stderr,"goal %d: another %s than goal 0's\n",goal,what);exit(3);}
 pthread_barrier_wait(&meet->bar);
}
static void joinUp(void){
 goals=atoi(getenv("GOALS"));goal=atoi(getenv("GOAL"));assert(goals>1&&goals<=8&&goal>=0&&goal<goals);if(getenv("WEIGHT"))jointWeight=atof(getenv("WEIGHT"));
 int f=open(getenv("JOINT"),O_RDWR|O_CREAT,0600);assert(f>=0&&!ftruncate(f,sizeof *meet));meet=mmap(0,sizeof *meet,PROT_READ|PROT_WRITE,MAP_SHARED,f,0);assert(meet!=MAP_FAILED);close(f);
 if(!goal){pthread_barrierattr_t a;pthread_barrierattr_init(&a);pthread_barrierattr_setpshared(&a,PTHREAD_PROCESS_SHARED);pthread_barrier_init(&meet->bar,&a,goals);__sync_synchronize();meet->ready=1;}
 while(!meet->ready)usleep(1000);
 sameAll(&s.net,"learner");sameAll(&s.target,"playing network");sameAll(&s.m,"first moment");sameAll(&s.v,"second moment");
}
static void together(Net *g){
 if(!meet){if(!getenv("JOINT"))return;joinUp();}
 static float sum[Below];float *x=meet->x[goal];int n=packed(g,x,1);double q=0;for(int i=0;i<n;i++)q+=x[i]*x[i];
 usual=usual?.99*usual+.01*q:q;float by=jointWeight/(sqrt(usual)+1e-12);for(int i=0;i<n;i++)x[i]*=by;
 if(!goal)meet->rate=learningRate;
 pthread_barrier_wait(&meet->bar);
 memset(sum,0,sizeof sum);for(int k=0;k<goals;k++)for(int i=0;i<n;i++)sum[i]+=meet->x[k][i]/goals;
 learningRate=meet->rate;
 pthread_barrier_wait(&meet->bar);packed(g,sum,0);
}
