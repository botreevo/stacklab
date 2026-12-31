/* What a perfect-ten network says of the boards on the way to tens found with every piece known (results/tens/settled.csv.gz). Built as src/tentime.c.
     zcat results/tens/settled.csv.gz | tenforesight MODEL     a line a landing: deal,found by,to come after it,the landing's chance,the best landing's chance (both plain, by the network alone),then of the board after it:
     well (the column that is empty from top to bottom, 1 to 10, 0 for none or several),covered (empty cells with something above, outside such a column),full (rows that lack one cell only, the most in one column),in (that column),bump (sum of the steps between neighbouring columns outside the well),high.
   BOARDS=file: every board in the form src/tentime.c's FROM takes, in the same order. */
#define main tentimeMain
#include "tentime.c"
#undef main
int main(int argc,char**argv){
 assert(argc==2);char*f[3]={0,0,argv[1]};setup(3,f);tenSetup();static char line[4000];FILE*o=getenv("BOARDS")?fopen(getenv("BOARDS"),"wb"):0;int lines=0;
 puts("deal,by,to_come,chance,best,well,covered,full,in,bump,high");
 while(fgets(line,sizeof line,stdin)){char*s[7];int k=0;for(char*p=strtok(line,",\n");p&&k<7;p=strtok(0,",\n"))s[k++]=p;if(k<7||strcmp(s[3],"solved"))continue;
  int n=strlen(s[5]);assert(n==97&&(int)strlen(s[6])==8*n);Board b;memset(&b,0,sizeof b);
  for(int i=0;i<n;i++){static Board a[MAXC];Board want=b;int m=choices(&b,s[5][i]-'0',a),at=-1;
   for(int c=0;c<4;c++){int x=s[6][8*i+2*c]-'0',v=s[6][8*i+2*c+1],y=v<='9'?v-'0':v-'a'+10;assert(!getCell(&want,19-y,x));flip(&want,19-y,x);}clearLines(&want);
   float best=0,mine=0;int h=99-i;for(int j=0;j<m;j++){float v=value(a[j],h);if(v>best)best=v;if(!memcmp(a[j].rows,want.rows,sizeof want.rows)&&!a[j].finished)at=j,mine=v;}assert(at>=0);b=a[at];
   int top[10],wells=0,well=0,cov=0,high=0,bump=0,last=-1,full=0,in=0;for(int c=0;c<10;c++){int y=0;while(y<20&&!getCell(&b,y,c))y++;top[c]=20-y;if(top[c]>high)high=top[c];if(!top[c])wells++,well=c+1;}
   if(wells!=1)well=0;for(int c=0;c<10;c++){for(int y=20-top[c];y<20;y++)cov+=!getCell(&b,y,c);if(c+1!=well){if(last>=0)bump+=abs(top[c]-last);last=top[c];}
    int r=0;for(int y=0;y<20;y++){int e=!getCell(&b,y,c);for(int d=0;d<10&&e;d++)if(d!=c&&!getCell(&b,y,d))e=0;r+=e;}if(r>full)full=r,in=c+1;}
   printf("%s,%s,%d,%.4g,%.4g,%d,%d,%d,%d,%d,%d\n",s[0],s[4],h,mine/TENPAY,best/TENPAY,well,cov,full,in,bump,high);
   if(o){struct{int32_t pos,landing,n;Board b;}x;memset(&x,0,sizeof x);x.pos=lines;x.n=h;x.b=b;assert(fwrite(&x,sizeof x,1,o)==1);}lines++;}}
 fprintf(stderr,"%d landings\n",lines);if(o)fclose(o);}
