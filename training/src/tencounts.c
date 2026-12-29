/* Lessons for the last pieces of a perfect ten, taken from the exact count and from nothing else (PLAN.md, "How I'd teach route 2").
     tencounts MODEL SHARE HOLDS SECONDS OUT NAME...     boards from NAME.claims and NAME.boards (src/tenreplay.c)
   A root is a board with ROOT (12) to come and two or three Tetrises to make, taken with the chance min(1, its chance / SHARE), with a random piece. Its five best landings by MODEL and one other are counted out, in up to MOST (6,000,000) boards.
   Then WALKS (80) games go on from them, a random piece each time and mostly the best landing, sometimes one worth .3 of it or more. All their boards are counted already.
   Every position met, down to 8 to come after the landing, is a lesson: up to six of its landings by the count, the network's favourites that aren't among them, and one at random. Where one Tetris is left to make the table knows, so it's left out.
   HOLDS positions a file with 12 to 25 to come after the landing are written too, exact -1, so that the fit can hold the network there. It stops taking roots after SECONDS. Built as src/tentime.c. */
#define main tentimeMain
#include "tentime.c"
#undef main
#include "tencounts.h"
static Pieces dice;
static int made(const Board*b,int n){int c=4*n;for(int y=0;y<20;y++)c+=__builtin_popcount(b->rows[y]);return c/40;}
static double when(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+1e-9*t.tv_nsec;}
static int lesson(Lesson*l,const Board*a,const double*e,const float*u,const int*ok,int m,int n){ // which landings go in
 int at[10],k=0;for(int turn=0;turn<2;turn++)for(int c=0;c<(turn?3:6);c++){int i=-1;for(int j=0;j<m;j++){int in=!ok[j];for(int t=0;t<k;t++)in|=at[t]==j;if(!in&&(i<0||(turn?u[j]>u[i]:e[j]>e[i])))i=j;}if(i<0||(turn?u[i]:e[i])<=0)break;at[k++]=i;}
 for(int t=0;t<20&&k<10;t++){int j=(int)(uniform(&dice)*m),in=!ok[j];for(int c=0;c<k;c++)in|=at[c]==j;if(!in){at[k++]=j;break;}}
 memset(l,0,sizeof*l);l->many=k;l->left=n;for(int i=0;i<k;i++){memcpy(l->at[i].rows,a[at[i]].rows,40);l->at[i].exact=e[at[i]];l->at[i].old=u[at[i]]/TENPAY;}return k;}
int main(int argc,char**argv){
 assert(argc>6);char*mine[3]={0,0,argv[1]};setup(3,mine);tenSetup();searchSetup();tenDepth=10;double portion=atof(argv[2]),stop=when()+atof(argv[4]);int holds=atoi(argv[3]),root=getenv("ROOT")?atoi(getenv("ROOT")):12,walks=getenv("WALKS")?atoi(getenv("WALKS")):80;
 countUpTo(23,getenv("MOST")?atol(getenv("MOST")):6000000);FILE*o=fopen(argv[5],"wb");assert(o);long roots=0,hard=0,out=0,held_=0;double t0=when();
 for(int f=6;f<argc;f++){char name[500];snprintf(name,500,"%s.claims",argv[f]);FILE*c=fopen(name,"rb");snprintf(name,500,"%s.boards",argv[f]);FILE*g=fopen(name,"rb");assert(c&&g);uint64_t h=0;for(const char*x=strrchr(argv[f],'/')?strrchr(argv[f],'/'):argv[f];*x;x++)h=mix64(h^(unsigned char)*x);
  float s[3];uint16_t w[20];int id=0,mineHolds=0;while(fread(s,12,1,c)==1){assert(fread(w,40,1,g)==1);id++;int n=s[0];if(n!=root&&(n<13||n>26))continue;dice.state=mix64(h+id*7919ull);Board b={0};for(int y=0;y<20;y++)for(int x=0;x<10;x++)if(w[y]>>(9-x)&1)flip(&b,y,x);b.tetrises=10-made(&b,n);
   static Board a[MAXC];static float u[MAXC];static double e[MAXC];static int ok[MAXC];Lesson l;
   if(n>12){if(s[1]<1e-5||mineHolds>=holds)continue;int m=choices(&b,(int)(uniform(&dice)*7),a);for(int j=0;j<m;j++){float v;u[j]=value(a[j],n-1);ok[j]=!tenKnown(a+j,n-1,&v);e[j]=u[j];}if(!m||!lesson(&l,a,e,u,ok,m,n-1))continue;for(int i=0;i<l.many;i++)l.at[i].exact=-1;l.root=-1;l.weight=1;fwrite(&l,sizeof l,1,o);mineHolds++;held_++;continue;}
   if(when()>stop)continue;int k=made(&b,n);double take=fmin(1,s[1]/portion);if(k<2||k>3||uniform(&dice)>=take)continue;
   int m=choices(&b,(int)(uniform(&dice)*7),a),at[6],q=0;for(int j=0;j<m;j++)u[j]=value(a[j],root-1);
   for(;q<5&&q<m;q++){int i=-1;for(int j=0;j<m;j++){int in=0;for(int t=0;t<q;t++)in|=at[t]==j;if(!in&&(i<0||u[j]>u[i]))i=j;}if(i<0||u[i]<=0)break;at[q]=i;}if(!q)continue;
   {int j=(int)(uniform(&dice)*m),in=a[j].finished;for(int t=0;t<q;t++)in|=at[t]==j;if(!in)at[q++]=j;}
   countAfresh();for(int j=0;j<m;j++)ok[j]=0,e[j]=0;double top=0;int best=0;for(int t=0;t<q&&!over;t++){int j=at[t];float v;ok[j]=!tenKnown(a+j,root-1,&v);e[j]=tally(a+j,root-1);if(e[j]>top)top=e[j],best=j;}
   if(over){hard++;continue;}roots++;if(top<=0)continue;if(lesson(&l,a,e,u,ok,m,root-1)>1){l.root=roots;l.weight=top/take;fwrite(&l,sizeof l,1,o);out++;}
   Board first[6];double worth_[6];int starts=0;for(int t=0;t<q;t++)if(e[at[t]]>=.3*top)first[starts]=a[at[t]],worth_[starts++]=e[at[t]];Board star=a[best];
   static uint64_t met[4096];memset(met,0,sizeof met);
   for(int r=0;r<walks;r++){Board x=uniform(&dice)<.6?star:first[(int)(uniform(&dice)*starts)];(void)worth_;
    for(int left=root-2;left>=8;left--){int p=(int)(uniform(&dice)*7);uint64_t key=mix64(p+77);for(int y=0;y<20;y++)key=mix64(key^x.rows[y]);key|=1;int cell=key>>52,seenIt=0;while(met[cell]){if(met[cell]==key){seenIt=1;break;}cell=(cell+1)&4095;}
     int z=choices(&x,p,a);double high=0;for(int j=0;j<z;j++){float v;ok[j]=!tenKnown(a+j,left,&v);e[j]=a[j].finished?0:tally(a+j,left);if(e[j]>high)high=e[j];}if(over||high<=0)break;
     if(!seenIt){met[cell]=key;for(int j=0;j<z;j++)u[j]=value(a[j],left);if(lesson(&l,a,e,u,ok,z,left)>1){l.root=roots;l.weight=high/take;fwrite(&l,sizeof l,1,o);out++;}}
     int go=-1;double lean=uniform(&dice)<.75?high*.999999:.3*high;int many=0;for(int j=0;j<z;j++)if(e[j]>=lean&&uniform(&dice)*++many<1)go=j;x=a[go];if(made(&x,left)<2)break;}
    if(over)break;}
   if(over)hard++;
  }fclose(c);fclose(g);}
 assert(!fclose(o));fprintf(stderr,"%s: %ld roots, %ld too hard, %ld lessons, %ld held, %.0f s\n",argv[5],roots,hard,out,held_,when()-t0);
}
