/* The boards of stored games with what the network said, to set against what the games then made (PLAN.md, "If small mistakes aren't it"). Built as src/tentime.c.
     tenkinds MODEL FILE...     FILE.csv and FILE.trace are src/tentime.c's. The replay is src/tenroofs.c's: of a move's landings the one played is that whose value is the next in the trace.
   A line for each board with EVERY (5) dividing the pieces to come, over 12 and with a chance over a millionth: game,to_come,then its shape:
     roof (a row where the open edge column and the one beside it are both empty and that one is filled higher up), covered (empty cells with something above, outside the well), ready (rows that lack one cell only, in the column with most), at (that column), bump, high, steps (the largest step between neighbours outside the well), beside (height of the column beside the well less the mean), flat (pairs of neighbours level with each other). */
#define main tentimeMain
#include "tentime.c"
#undef main
int main(int argc,char**argv){
 char*f[3]={0,0,argv[1]};setup(3,f);tenSetup();int every=getenv("EVERY")?atoi(getenv("EVERY")):5,all=0,lost=0;puts("game,to_come,roof,covered,ready,at,bump,high,steps,beside,flat");
 for(int i=2;i<argc;i++){char name[600],line[400];sprintf(name,"%s.csv",argv[i]);FILE*c=fopen(name,"r");sprintf(name,"%s.trace",argv[i]);FILE*t=fopen(name,"rb");assert(c&&t&&fgets(line,400,c));
  while(fgets(line,400,c)){int g=atoi(line);float x[101][4];int n=0;while(fread(x[n],16,1,t)==1&&x[n][0]>0)n++;assert(n<101);Pieces r={mix64(g+0x7e4ull)};Board b;memset(&b,0,sizeof b);all++;
   for(int k=0;k+1<n;k++){int h=x[k][0],p=nextPiece(&r);static Board a[MAXC];int m=choices(&b,p,a),at=-1,same=0;float near=9;if(h<13)break;
    for(int j=0;j<m;j++){float v=value(a[j],h-1)/TENPAY,d=fabsf(v-x[k+1][1])/(x[k+1][1]+1e-30f);if(d<near)near=d,at=j,same=1;else if(d==near)same++;}
    if(at<0||near>2e-5f||same>1){lost+=x[k+1][1]>1e-6f;break;}b=a[at];h--;if(h%every||h<13||x[k+1][1]<1e-6f)continue;
    int top[10],high=0,cov=0,ready=0,in=0,bump=0,step=0,flat=0,sum=0,well=-1;for(int q=0;q<10;q++){int y=0;while(y<20&&!getCell(&b,y,q))y++;top[q]=20-y;if(top[q]>high)high=top[q];}
    if(!top[9])well=9;else if(!top[0])well=0;int by=well==9?8:1,roof=0;if(well>=0)for(int y=20-top[by];y<20;y++)roof|=!getCell(&b,y,by);
    for(int q=0,last=-1;q<10;q++){for(int y=20-top[q];y<20;y++)cov+=!getCell(&b,y,q);if(q==well)continue;sum+=top[q];if(last>=0){int e=abs(top[q]-last);bump+=e;flat+=!e;if(e>step)step=e;}last=top[q];}
    for(int q=0;q<10;q++){int s=0;for(int y=0;y<20;y++)s+=b.rows[y]==(0x3ff^(getCell(&b,y,q)?0:1<<(9-q)))&&!getCell(&b,y,q);if(s>ready)ready=s,in=q+1;}
    printf("%d,%d,%d,%d,%d,%d,%d,%d,%d,%.2f,%d\n",g,h,roof,cov,ready,in,bump,high,step,well<0?0:top[by]-sum/9.,flat);}}
  fclose(c);fclose(t);}
 fprintf(stderr,"%d games, %d lost their way on a live board\n",all,lost);}
