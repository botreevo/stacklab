/* Ways to deal harder pieces, for the game of fixed difficulty: DESIGN=name in the environment of src/mode.c.
   Each sets the odds of the seven pieces from a strength and, for those with a judge, how bad each piece is, x.
     rank      tilt.h: odds by the piece's place in the judge's order
     size      odds in proportion to x to the power s. Pieces that are equally bad stay equally likely, so a safe
               board is dealt ordinary pieces. With x the chance of death and s = 1, this is ordinary play seen
               only through the games about to end
     bursts    rank for BURST (10) pieces in every 40, ordinary pieces between
     floor     rank, with the I piece's odds never below 1/7
     snakes    no judge: S and Z more likely, up to only them at 1
     drought   no judge: I less likely, down to never at 1
     repeat    no judge: with chance s, the last piece again
   Piece numbers: I O J L S Z T = 0 to 6. */
#pragma once
#include "tilt.h"
enum {Rank,Size,Bursts,Floor,Snakes,Drought,Repeat,Designs};
static const char *DESIGN_NAMES[Designs]={"rank","size","bursts","floor","snakes","drought","repeat"};
static int designOf(const char *name){for(int i=0;i<Designs;i++)if(!strcmp(name,DESIGN_NAMES[i]))return i;fprintf(stderr,"no design %s\n",name);exit(2);}
static int needsJudge(int design){return design<Snakes;}
static void odds(int design,double s,int burst,const double *x,long turn,int last,double *p){
 for(int i=0;i<7;i++)p[i]=1/7.;
 if(design==Rank||design==Floor||(design==Bursts&&turn%40>=40-burst))tilted(x,s,p);
 if(design==Floor&&p[0]<1/7.){double rest=(6/7.)/(1-p[0]);for(int i=1;i<7;i++)p[i]*=rest;p[0]=1/7.;}
 if(design==Size){
  double top=0,sum=0;for(int i=0;i<7;i++)if(x[i]>top)top=x[i];
  if(top>0){for(int i=0;i<7;i++)sum+=p[i]=pow(x[i]/top,s);for(int i=0;i<7;i++)p[i]/=sum;}
 }
 if(design==Snakes)for(int i=0;i<7;i++)p[i]=(i==4||i==5?1+2.5*s:1-s)/7;
 if(design==Drought)for(int i=0;i<7;i++)p[i]=(i?1+s/6:1-s)/7;
 if(design==Repeat&&last>=0)for(int i=0;i<7;i++)p[i]=(1-s)/7+(i==last?s:0);
}
static int dealBy(const double *p,Pieces *rng){double u=uniform(rng);for(int i=0;i<6;i++)if((u-=p[i])<0)return i;return 6;}
