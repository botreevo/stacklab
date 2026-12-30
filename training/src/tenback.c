/* Lessons for a perfect-ten network from networks that know the pieces nearer the end (PLAN.md, "How I'd teach route 2", step 2).
     tenback PICKER,VALUER LOW HIGH LEAF DRAWS SHARE OUT NAME...     boards from NAME.claims and NAME.boards (src/tenreplay.c)
   A board with LOW+1 to HIGH+1 to come is taken with the chance min(1, its chance / SHARE), with DRAWS different random pieces. Its landings, LOW to HIGH to come after them, are worth what a search down to LEAF to come or fewer makes of them,
   four pieces at most (LEAF 11: 12 takes one piece, 13 two, 14 three). The PICKER chooses every landing in the search, and what comes back is what the VALUER says of the board it ends on, so a value isn't high because it was chosen.
   WALK=n: boards with up to n more to come are taken too, and played on by the picker with random pieces, now and then by another good landing, to one with LOW+1 to HIGH+1. DRAWS is then how many such games go on from each.
   SWAP=1: the two change places. TOP=n landings are searched (6), WITHIN (2.5) in the log of the chance, and one at random. Written as src/tencounts.h's lessons, exact being the search's chance and old the picker's own. Built as src/tentime.c with -DONE_OF. */
#define main tentimeMain
#include "tentime.c"
#undef main
#include "tencounts.h"
typedef struct{float a,b;}Pair;
enum{PairBits=20};static struct{uint64_t key;Pair v;}*pairs;static uint64_t age;static int picker,backReplies=4;static float backWithin=1;static Pieces dice;
static float ask(const Board*b,int n,int who){oneOf=who;float v=value(*b,n);return believed[0]&&v>believed[n]?0:v;}
static Pair backed(const Board*b,int n,int more){ // the mean over the next piece of its best landing, chosen by the picker
 float v;if(tenKnown(b,n,&v))return(Pair){TENPAY*v,TENPAY*v};
 uint64_t k=mix64(age<<16|n<<8|more);for(int i=0;i<20;i+=5){uint64_t r=0;for(int j=0;j<5;j++)r=r<<10|b->rows[i+j];k=mix64(k^r);}k|=1;uint64_t at=k>>(64-PairBits);if(pairs[at].key==k)return pairs[at].v;
 Favour f;favours(b,n,&f);Pair sum={0,0};
 for(int q=0;q<7;q++){Board a[MAXC];float w[MAXC];int m=candidates(b,q,&f,a),i=-1;Pair best={0,0};for(int j=0;j<m;j++){w[j]=ask(a+j,n-1,picker);if(w[j]>0&&(i<0||w[j]>w[i]))i=j;}
  if(i<0)continue;
  if(!more){best.a=w[i];best.b=ask(a+i,n-1,!picker);}
  else{float least=w[i]*expf(-backWithin);for(int c=0;c<backReplies;c++){i=-1;for(int j=0;j<m;j++)if(w[j]>=least&&(i<0||w[j]>w[i]))i=j;if(i<0)break;w[i]=-1;Pair u=backed(a+i,n-1,more-1);if(!c||u.a>best.a)best=u;}}
  sum.a+=best.a/7;sum.b+=best.b/7;}
 pairs[at].key=k;return pairs[at].v=sum;}
int main(int argc,char**argv){
 assert(argc>8);char*mine[4]={0,0,strtok(argv[1],","),strtok(0,",")};setup(4,mine);tenSetup();searchSetup();tenDepth=10;if(getenv("BELIEVE"))believeSetup(atof(getenv("BELIEVE")));
 int lowest=atoi(argv[2]),highest=atoi(argv[3]),leaf=atoi(argv[4]),draws=atoi(argv[5]),top=getenv("TOP")?atoi(getenv("TOP")):6;double portion=atof(argv[6]);int walk=getenv("WALK")?atoi(getenv("WALK")):0;float within=getenv("WITHIN")?atof(getenv("WITHIN")):2.5;picker=getenv("SWAP")!=0&&atoi(getenv("SWAP"));pairs=calloc(1<<PairBits,sizeof*pairs);
 struct timespec t0,t1;clock_gettime(CLOCK_MONOTONIC,&t0);FILE*o=fopen(argv[7],"wb");assert(o);long out=0;
 for(int f=8;f<argc;f++){char name[500];snprintf(name,500,"%s.claims",argv[f]);FILE*c=fopen(name,"rb");snprintf(name,500,"%s.boards",argv[f]);FILE*g=fopen(name,"rb");assert(c&&g);uint64_t h=0;for(const char*x=strrchr(argv[f],'/')?strrchr(argv[f],'/'):argv[f];*x;x++)h=mix64(h^(unsigned char)*x);
  float s[3];uint16_t w[20];int id=0;while(fread(s,12,1,c)==1){assert(fread(w,40,1,g)==1);id++;int from=s[0],n=from-1;if(n<lowest||n>highest+walk)continue;dice.state=mix64(h+id*7919ull);double take=fmin(1,s[1]/portion);if(s[1]<=0||uniform(&dice)>=take)continue;
   Board b={0};int cells=4*from;for(int y=0;y<20;y++)for(int x=0;x<10;x++)if(w[y]>>(9-x)&1)flip(&b,y,x),cells++;b.tetrises=10-cells/40;age++;Board root=b;
   int order[7]={0,1,2,3,4,5,6};for(int d=0;d<draws;d++){if(d%7==0&&!walk&&d)break;int r=d%7+(int)(uniform(&dice)*(7-d%7)),p=order[r];order[r]=order[d%7];order[d%7]=p;
    if(walk){int lo=lowest>from-1-walk?lowest:from-1-walk,hi=highest<from-1?highest:from-1;if(lo>hi)break;n=lo+(int)(uniform(&dice)*(hi-lo+1));b=root;int dead=0;
     for(int left=from-1;left>n;left--){static Board z[MAXC];float v[MAXC],t=0;int q=(int)(uniform(&dice)*7),k=choices(&b,q,z),many=0,go=-1;for(int j=0;j<k;j++){v[j]=z[j].finished?0:ask(z+j,left,picker);if(v[j]>t)t=v[j];}if(t<=0){dead=1;break;}
      float least=uniform(&dice)<.8?t:.4f*t;for(int j=0;j<k;j++)if(v[j]>=least&&uniform(&dice)*++many<1)go=j;b=z[go];}
     if(dead||b.finished)continue;}
    int more=n-1-leaf;if(more<0)more=0;if(more>3)more=3;
    static Board a[MAXC];float u[MAXC],e[MAXC];int in[MAXC]={0},m=choices(&b,p,a),k=0,at[10];if(!m)continue;float high=0,best=0;for(int j=0;j<m;j++){u[j]=ask(a+j,n,picker);if(u[j]>high)high=u[j];}if(high<=0)continue;
    for(;k<top;){int i=-1;for(int j=0;j<m;j++)if(!in[j]&&u[j]>=high*expf(-within)&&(i<0||u[j]>u[i]))i=j;if(i<0)break;in[i]=1;at[k++]=i;}
    for(int t=0;t<20&&k<top+1&&k<10;t++){int j=(int)(uniform(&dice)*m);if(!in[j]&&!a[j].finished){in[j]=1;at[k++]=j;break;}}
    for(int i=0;i<k;i++){e[i]=backed(a+at[i],n,more).b/TENPAY;if(e[i]>best)best=e[i];}if(best<=0||k<2)continue;
    Lesson l;memset(&l,0,sizeof l);l.root=id;l.many=k;l.left=n;l.weight=best/take;for(int i=0;i<k;i++){memcpy(l.at[i].rows,a[at[i]].rows,40);l.at[i].exact=e[i];l.at[i].old=u[at[i]]/TENPAY;}fwrite(&l,sizeof l,1,o);out++;}
  }fclose(c);fclose(g);}
 clock_gettime(CLOCK_MONOTONIC,&t1);assert(!fclose(o));fprintf(stderr,"%s: %ld lessons, %ld s\n",argv[7],out,(long)(t1.tv_sec-t0.tv_sec));}
