/* One network for every price (DIAL): begun from a finished network, it gives the same values at every setting; the
   cached and full forward passes agree at each; and training games keep their settings, evenly spread. */
#define CHECKING
#include "selfprice.c"
int main(int argc,char **argv){
 assert(argc==2);static Net old;FILE *f=fopen(argv[1],"rb");assert(f&&fread(&old,sizeof old,1,f)==1);fclose(f);
 init(1);setPrice(1200*5e5);char from[200];snprintf(from,sizeof from,"dial:%s",argv[1]);
 Board b[200];Pieces p={7};Board x={0};for(int i=0;i<200;i++){Board c[MAXC];int n=choices(&x,nextPiece(&p),c);x=c[(int)(uniform(&p)*n)];if(x.finished)x=(Board){0};b[i]=x;b[i].finished=0;}
 float was[200][2];s.net=old;s.target=old;build(&s.net,&online);build(&s.target,&slow);
 float turned[16];memcpy(turned,basis[1],sizeof turned);clockInputs(1,basis[1]);
 for(int i=0;i<200;i++){Cache c;b[i].horizon=1;was[i][0]=forward(b+i,&s.target,&slow,&c);was[i][1]=logit(&s.target,&c);}
 memcpy(basis[1],turned,sizeof turned);begin(from);double most=0;
 for(int i=0;i<200;i++)for(int h=1;h<DIAL+2;h+=9){Cache c;b[i].horizon=h;float v=forward(b+i,&s.target,&slow,&c);most=fmax(most,fmax(fabs(v-was[i][0]),fabs(logit(&s.target,&c)-was[i][1])));}
 assert(most<1e-3);printf("begins the same at every setting, within %.1g\n",most);
 for(int j=0;j<16;j++)for(int k=0;k<D;k++){s.target.dense[Spatial+j][k]+=.1*(uniform(&p)-.5);}
 build(&s.target,&slow);most=0;double differ=0;
 for(int i=0;i<200;i++)for(int h=1;h<DIAL+2;h+=9){Cache c;b[i].horizon=h;float v=forward(b+i,&s.target,&slow,&c),l=logit(&s.target,&c),w=cached(b+i,&s.target,&c);most=fmax(most,fmax(fabs(v-w),fabs(l-logit(&s.target,&c))));differ=fmax(differ,fabs(v-was[i][0]));}
 assert(most<1e-3&&differ>1e-2);printf("cached and full agree at every setting, within %.1g\n",most);
 assert(fabs(dialPrice[2]/(DIAL_LOW)-1)<1e-9&&fabs(dialPrice[DIAL+1]/(DIAL_HIGH)-1)<1e-9);
 begin(from);for(int j=0;j<Streams;j++)live[j].horizon=dialDraw();
 double sum=0,square=0;long n=0;for(int r=0;r<300;r++){collectBoth();for(int i=0;i<N;i++){double u=(buf[i].b.horizon-2)/(DIAL-1.);assert(u>=0&&u<=1);sum+=u;square+=u*u;n++;}}
 printf("settings average %.3f, spread %.3f (even: .5, .289)\n",sum/n,sqrt(square/n-sum/n*sum/n));assert(fabs(sum/n-.5)<.06&&fabs(sqrt(square/n-sum/n*sum/n)-.289)<.04);
}
