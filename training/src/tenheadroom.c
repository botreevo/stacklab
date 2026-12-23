/* How far the ten player's chances are from what happens, landing by landing, and what perfect choices would add: PLAN.md, "Perfect tens: is there
   anything left to teach?" Built as src/tenplay.c, with its search settings in the environment.
     tenheadroom boards FIRST GAMES LOOK MODEL > FILE      games as tenplay plays them. Every board with its piece in hand while the chance isn't in the table
     tenheadroom rate FROM COUNT LOOK MODEL BOARDS WORK    for boards FROM.. of BOARDS: the four best landings, each played on by the same player with the same
                                                           pieces, WORK / (the chance the player sees) times, LEAST (64) to MOST, in two halves. A line a landing:
       board,game,left,wants,landing,chosen,seen,claim,tries,a,b,la,lb,xx,xl,ll   left: pieces to come after it. seen: its value by search, claim: by the network alone,
       both as chances. tries: for one half. a, b: the mean chance in each half, by the table once it's reached. la, lb: the mean luck of the
       pieces there, 0 on average. xx, xl, ll: mean squares and product over both halves.
       ROWS=1 in the environment adds the board after the landing, 3 hex digits a row from the top. */
#define TENPLAY_MAIN
#include "tenplay.c"
typedef struct {uint16_t rows[20];uint8_t left,piece,made,pad;uint32_t game;float seen;} Spot; // left: before the piece is played
_Static_assert(sizeof(Spot)==52,"no holes");
static int tops,list=4,most=65536,least=64; // list: the most landings rated, all those the search puts at 0.4 times the best or more
// tenplay.c's reply without its second step, keeping what each next piece is worth. Their differences from the mean are the luck of the pieces.
static float replyEach(const Board *b,int n,float *each){
 float v,sum=0;if(tenKnown(b,n,&v)){for(int q=0;q<7;q++)each[q]=TENPAY*v;return TENPAY*v;}
 Favour f;favours(b,n,&f);
 for(int q=0;q<7;q++){Board a[MAXC];int m=candidates(b,q,&f,a);float top=0;for(int j=0;j<m;j++){float w=value(a[j],n-1);if(w>top)top=w;}sum+=each[q]=top;}
 return sum/7;
}
static float parts[MAXC][7]; // of the landings choose looked at last
// tenplay.c's choice. order: the landings looked at, best by the network first, seen: their values by search. Returns the one played.
static int choose(const Board *b,int p,int h,Board *a,float *u,int *order,float *seen,int *n,int all){
 int m=choices(b,p,a),best=0;*n=0;if(!m)return -1;
 for(int j=0;j<m;j++){u[j]=value(a[j],h-1);if(u[j]>u[best])best=j;}
 float w[MAXC],top=-1,least=all?-1:u[best]*expf(-margin);int pick=best,close=0;memcpy(w,u,m*sizeof *u);for(int j=0;j<m;j++)close+=u[j]>=least;
 if(all||margin==INFINITY||(close>1&&u[best]>0))
 for(int k=0;k<(all?list:tops)&&k<m;k++){
  int i=0;for(int j=1;j<m;j++)if(w[j]>w[i])i=j;if(w[i]==-INFINITY||(k&&margin<INFINITY&&w[i]<least))break;w[i]=-INFINITY;
  float v=replies?reply(a+i,h-1,1):replyEach(a+i,h-1,parts[*n]);order[*n]=i;seen[(*n)++]=v;if(v>top){top=v;pick=i;}
 }
 return pick;
}
static double playOn(Board b,int h,Pieces r,double *luck){ // h pieces to come. luck: what the pieces were worth more than the mean piece, as the network sees it
 Board a[MAXC];float u[MAXC],seen[MAXC],each[7];int order[MAXC],n;float known;*luck=0;double mean=replyEach(&b,h,each);
 for(;;h--){
  if(b.finished)return 0;
  if(tenKnown(&b,h,&known)||h<=3)return exact(&b,h);
  int p=nextPiece(&r);*luck+=(each[p]-mean)/TENPAY;
  int c=choose(&b,p,h,a,u,order,seen,&n,0),k=0;if(c<0)return 0;b=a[c];
  while(k<n&&order[k]!=c)k++;
  if(k<n&&!replies){memcpy(each,parts[k],sizeof each);mean=seen[k];}else mean=replyEach(&b,h-1,each);
 }
}
int main(int argc,char **argv){
 assert(argc>=6);char *own[]={argv[0],argv[0],argv[5]};setup(3,own);tenSetup();searchSetup();tops=atoi(argv[4]);if(getenv("MOST"))most=atoi(getenv("MOST"));if(getenv("LEAST"))least=atoi(getenv("LEAST"));int shown=getenv("ROWS")!=0;assert(least>=2&&least<=most);
 int first=atoi(argv[2]),count=atoi(argv[3]);Board a[MAXC];float u[MAXC],seen[MAXC];int order[MAXC],n;
 if(!strcmp(argv[1],"boards")){
  double sum=0;
  for(int g=first;g<first+count;g++){
   Pieces r={mix64(g+0x7e4ull)};Board b={0};float known;
   for(int h=RACE_H;;h--){
    if(b.finished)break;
    if(tenKnown(&b,h,&known)||h<=3){sum+=exact(&b,h);break;}
    int p=nextPiece(&r),c=choose(&b,p,h,a,u,order,seen,&n,0);if(c<0)break;
    float s=u[c];for(int k=0;k<n;k++)if(order[k]==c)s=seen[k];
    Spot t={.left=h,.piece=p,.made=b.tetrises,.game=g,.seen=s/TENPAY};memcpy(t.rows,b.rows,sizeof t.rows);assert(fwrite(&t,sizeof t,1,stdout)==1);b=a[c];
   }
  }
  fprintf(stderr,"%d games, mean chance %.7f\n",count,sum/count);return fclose(stdout);
 }
 assert(argc==8&&!strcmp(argv[1],"rate"));FILE *f=fopen(argv[6],"rb");assert(f&&!fseek(f,(long)first*sizeof(Spot),SEEK_SET));double work=atof(argv[7]);
 for(int i=first;i<first+count;i++){
  Spot t;if(fread(&t,sizeof t,1,f)!=1)break;
  Board b={0};memcpy(b.rows,t.rows,sizeof b.rows);b.tetrises=t.made;for(int y=19;y>=0;y--)for(int x=0;x<10;x++)if(b.rows[y]>>x&1)b.cols[9-x]|=1<<(19-y);
  struct timespec t0,t1;clock_gettime(CLOCK_MONOTONIC,&t0);
  int c=choose(&b,t.piece,t.left,a,u,order,seen,&n,0);choose(&b,t.piece,t.left,a,u,order,seen,&n,1);double tries=work/t.seen/2;int half=tries<least/2?least/2:tries>most/2?most/2:tries;Board at[MAXC];float claim[MAXC];
  int o[MAXC];float s[MAXC];memcpy(o,order,sizeof o);memcpy(s,seen,sizeof s);float top=0;for(int j=0;j<n;j++)if(s[j]>top)top=s[j];int k=0;for(int j=0;j<n;j++)if(s[j]>=.4f*top||o[j]==c){o[k]=o[j];s[k]=s[j];at[k]=a[o[k]];claim[k]=u[o[k]];k++;}
  if(k<2)continue; // nothing to choose
  for(int j=0;j<k;j++){
   double sum[2]={0},lucks[2]={0},xx=0,xl=0,ll=0;
   for(int d=0;d<2;d++)for(int q=0;q<half;q++){Pieces r={mix64((uint64_t)t.game<<32^(uint64_t)t.left<<24^(uint64_t)(d*most+q)^0x7e11ull)};double l,x=playOn(at[j],t.left-1,r,&l);sum[d]+=x;lucks[d]+=l;xx+=x*x;xl+=x*l;ll+=l*l;}
   printf("%d,%u,%d,%d,%d,%d,%.6g,%.6g,%d,%.7g,%.7g,%.7g,%.7g,%.7g,%.7g,%.7g",i,t.game,t.left-1,10-t.made,j,o[j]==c,s[j]/TENPAY,claim[j]/TENPAY,half,sum[0]/half,sum[1]/half,lucks[0]/half,lucks[1]/half,xx/2/half,xl/2/half,ll/2/half);
   if(shown){putchar(',');for(int y=0;y<20;y++)printf("%03x",at[j].rows[y]);}
   putchar('\n');
  }
  clock_gettime(CLOCK_MONOTONIC,&t1);fprintf(stderr,"%d,%d,%.2f\n",i,t.left,t1.tv_sec-t0.tv_sec+1e-9*(t1.tv_nsec-t0.tv_nsec));fflush(stdout);
 }
 return 0;
}
