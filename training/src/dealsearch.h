/* The dealer in src/pushten.c judges each piece by a search in place of what the networks say at once. PLAN.md, "Does the hunt's luck do more when it judges the pieces better?"
   DEALSEARCH=K,LOW,HIGH,HOW: for deals with LOW to HIGH pieces to come after them, a piece is worth the best of its K landings the judge likes best at once, each valued as
     HOW 0: the mean over the next piece of its best landing, by the dealer's own networks, every landing asked about (src/tenearly.c)
     HOW 1, 2: the player's network, two or three pieces ahead, with the player's REPLIES, MARGIN and pruner
   A board whose chance is known exactly isn't searched.
   DEALCURVE=file: brings a searched chance to the scale the luck table was made for: the number of rows, the number of columns, the pieces to come, the middles, then what to add to ln(12.25 x it). A straight line between them
   Boards asked about are counted: all landings of the seven pieces at once, and the search's on top. SEARCHED=file: for each searched deal game, pieces to come before it, the piece dealt, then seven chances at once and seven searched (before the curve), 32 bits each */
static int seeK,seeLow,seeHigh,seeHow,curveH,curveZ;static double curveHs[16],curveZs[64],curveAdd[16][64];static long seen0,seen1,seenDeals,seenMost;static FILE*seenFile;
static void seeSetup(void){char*e=getenv("DEALSEARCH");if(!e)return;assert(sscanf(e,"%d,%d,%d,%d",&seeK,&seeLow,&seeHigh,&seeHow)==4&&seeLow>=4&&seeK>0);if(getenv("SEARCHED"))assert(seenFile=fopen(getenv("SEARCHED"),"wb"));
 if((e=getenv("DEALCURVE"))){FILE*f=fopen(e,"r");assert(f&&fscanf(f,"%d%d",&curveH,&curveZ)==2&&curveH<=16&&curveZ<=64);for(int i=0;i<curveH;i++)assert(fscanf(f,"%lf",curveHs+i)==1);for(int i=0;i<curveZ;i++)assert(fscanf(f,"%lf",curveZs+i)==1);for(int i=0;i<curveH;i++)for(int j=0;j<curveZ;j++)assert(fscanf(f,"%lf",curveAdd[i]+j)==1);fclose(f);}}
static double between(const double*x,int n,double a,int*i){a=fmax(x[0],fmin(x[n-1],a));*i=0;while(*i<n-2&&a>x[*i+1])++*i;return(a-x[*i])/(x[*i+1]-x[*i]);}
static double seeCurve(double u,int n){if(!curveH||u<=0)return u;int i,j;double z=log(12.25*u),s=between(curveHs,curveH,n,&i),t=between(curveZs,curveZ,z,&j);
 return u*exp((1-s)*((1-t)*curveAdd[i][j]+t*curveAdd[i][j+1])+s*((1-t)*curveAdd[i+1][j]+t*curveAdd[i+1][j+1]));}
static double seeOne(const Board*x,int n){double s=0;for(int p=0;p<7;p++){static Board a[MAXC];int m=choices(x,p,a);float t=0;for(int i=0;i<m;i++)if(!a[i].finished){seen1++;t=fmaxf(t,value(a[i],n-1));}s+=t;}return s/7;}
static void seePieces(Board a[7][MAXC],const int*m,int n,double*best,int g,int k){ // best: the chances at once, and then the searched ones
 float raw[14];int one=oneOf,more=oneMore,depth=tenDepth;long was=seen1;for(int q=0;q<7;q++)raw[q]=best[q],raw[q+7]=0,seen0+=m[q];if(seeHow)oneOf=oneMore=0,tenDepth=8;
 double to[7],top=0;for(int q=0;q<7;q++){to[q]=0;if(!(best[q]>0))continue;float u[MAXC];for(int j=0;j<m[q];j++)u[j]=value(a[q][j],n);
  for(int i=0;i<seeK;i++){int l=-1;for(int j=0;j<m[q];j++)if(u[j]>0&&(l<0||u[j]>u[l]))l=j;if(l<0)break;u[l]=0;float v;double w;
   if(tenKnown(a[q]+l,n,&v))w=v,raw[q+7]=fmaxf(raw[q+7],v);else{w=(seeHow?ahead(a[q]+l,n,seeHow):seeOne(a[q]+l,n))/TENPAY;raw[q+7]=fmaxf(raw[q+7],w);w=seeCurve(w,n);}
   to[q]=fmax(to[q],w);}
  top=fmax(top,to[q]);}
 if(top>0)memcpy(best,to,sizeof to);oneOf=one;oneMore=more;tenDepth=depth;seenDeals++;if(seen1-was>seenMost)seenMost=seen1-was;
 if(seenFile){int head[3]={g,n+1,k};fwrite(head,4,3,seenFile);fwrite(raw,4,14,seenFile);}}
