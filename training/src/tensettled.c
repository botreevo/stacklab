/* Checks the perfect tens found by tools/tenshare.cpp built with -DGUIDE, by the game's own rules: each landing is one of choices(), and only
   four lines clear at once. Kind 1 has to end with ten Tetrises and an empty board. Kind 4 has 97 pieces, and has to end on a board that
   can still make ten: the chance with even odds and a known last I is added up over every ending. Prints that chance for each, x 12.25 for
   the kinder ending. Reads its lines on stdin; fails on the first that doesn't hold. Build as src/tenplay.c. */
#define TENPLAY_MAIN 0
#include "tenplay.c"
int main(void){
 static char line[2000];initTables();tenSetup();int n=0;
 while(fgets(line,sizeof line,stdin)){
  char *f[11];int k=0;for(char *p=strtok(line,",\n");p&&k<11;p=strtok(0,",\n"))f[k++]=p;assert(k==11);if(strcmp(f[4],"solved"))continue;
  int kind=atoi(f[0]),pieces=kind==4?97:100;assert((int)strlen(f[7])==pieces&&(int)strlen(f[10])==8*pieces);Board b={0};
  for(int i=0;i<pieces;i++){
   Board a[MAXC],want=b;int m=choices(&b,f[7][i]-'0',a),found=-1;
   for(int c=0;c<4;c++){int x=f[10][8*i+2*c]-'0',v=f[10][8*i+2*c+1],y=v<='9'?v-'0':v-'a'+10;assert(!getCell(&want,19-y,x));flip(&want,19-y,x);}
   int full=0;for(int y=0;y<20;y++)full+=want.rows[y]==0x3ff;assert(!full||full==4);clearLines(&want);
   for(int j=0;j<m;j++)if(!memcmp(a[j].rows,want.rows,sizeof want.rows)&&!a[j].finished)found=j;
   assert(found>=0);b=a[found];
  }
  double c=1;if(kind==4){c=exact(&b,3);assert(c>0);}else{assert(b.tetrises==10&&!maxHeight(&b));}
  printf("%s,%s,%.6g\n",f[0],f[1],kind==4?c*12.25:1);n++;
 }
 fprintf(stderr,"%d perfect tens hold\n",n);
}
