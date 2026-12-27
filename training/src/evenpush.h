/* The level's push for every hunt, not only on average (PLAN.md, "The level's push for every hunt"). x = s x (ln chance less the seven's average) as in the approved design, but s is this deal's own and never below 0; the level's sign says help or hurt.
   A level gives a = (0.0425 L)^2 a deal. A deal spends s^2 v, v the mean square of the worths less their average.
   EVEN=STRENGTH:K:C
     STRENGTH, if not 0: s is this before the limits, the level's own in the approved design.
     STRENGTH 0: a purse of 98 deals' worth, s^2 = left / (v + V + 3 deals more), V what v adds up to on average over the hunt's later deals, by pieces to come and the best piece's chance (LATER, made by tools/latersum.py). 3 deals more are 3 x (v + V) / the deals left with this one.
     STRENGTH -1: the same push on each move, left / the deals left with this one: 1/98 of the purse, then 1/97 of what's left and so on. What a deal can't take is shared by the later ones.
     K, if not 0: what the hunt has spent stays within K deals' worth of what its level gives by then.
     C, if not 0: and within that share of what its level gives by then. So a hunt that ends anywhere has its level's push, to within about C / 2.
   A deal where all seven are worth the same can't spend anything. Its share waits for the next that can. */
typedef struct{double given;int deals;}Even;
#define EvenH 10
#define EvenZ 8
static const double evenH[EvenH]={3,4,6,8,11,15,20,35,60,100},evenZ[EvenZ]={-16,-11,-8,-6,-5,-4,-2.5,-1}; // pieces to come before the deal, ln of the best piece's chance
static double evenLater[EvenH][EvenZ],evenFair,evenS,evenK,evenC;static int evenSign,evenEach;
static void evenSetup(double level){assert(sscanf(getenv("EVEN"),"%lf:%lf:%lf",&evenS,&evenK,&evenC)==3);evenFair=.0425*level*.0425*level;evenSign=level<0?-1:1;evenEach=evenS==-1;evenS=fabs(evenS);
 if(!evenS){FILE*f=fopen(getenv("LATER"),"r");assert(f);for(int i=0;i<EvenH;i++)for(int j=0;j<EvenZ;j++)assert(fscanf(f,"%lf%*[, ]",evenLater[i]+j)>=1);fclose(f);}}
static double evenUsual(double h,double z){int i=0,j=0;while(i<EvenH-2&&h>evenH[i+1])i++;while(j<EvenZ-2&&z>evenZ[j+1])j++;double a=fmax(0,fmin(1,(h-evenH[i])/(evenH[i+1]-evenH[i]))),b=fmax(0,fmin(1,(z-evenZ[j])/(evenZ[j+1]-evenZ[j])));
 return (1-a)*((1-b)*evenLater[i][j]+b*evenLater[i][j+1])+a*((1-b)*evenLater[i+1][j]+b*evenLater[i+1][j+1]);}
static double evenSpend(Even*e,double v,double V){ // the square of s; it's then paid for
 double left=98-e->deals++,purse=98*evenFair-e->given,due=e->deals*evenFair,want=evenEach?fmax(0,purse)/left:evenS?evenS*evenS*v:fmax(0,purse)*v/((v+V)*(1+3/left)),room=1e30;if(!(v>1e-9))return 0;
 if(evenK)room=evenK*evenFair;if(evenC)room=fmin(room,evenC*due);want=fmax(due-room-e->given,fmin(due+room-e->given,want));want=fmax(0,want);if(!evenS)want=fmin(want,fmax(0,purse));e->given+=want;return want/v;}
static double evenStrength(Even*e,const double*w,int h,double z){double mean=0,v=0;for(int i=0;i<7;i++)mean+=w[i]/7;for(int i=0;i<7;i++)v+=(w[i]-mean)*(w[i]-mean)/7;return evenSign*sqrt(evenSpend(e,v,evenS?0:evenUsual(h,z)));}
static double evenGap(Even*e,int works,double floor){return evenSign*floor*sqrt(evenSpend(e,floor*floor*works*(4-works)/16,0));} // third from last: how far apart the types that work and the others are
