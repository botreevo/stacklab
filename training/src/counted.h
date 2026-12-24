// Counts out the end of a ten with two or three Tetrises to make, up to a limit of boards. For tenplay.c (COUNT), tenexact.c and tencount.c. The rule in fours() is explained in tenexact.c
typedef struct{uint64_t a,b;float v;}Seen;static Seen*seen;static uint64_t seenMask,used;
static int fours(const uint16_t*r){ // four rows, r[0] the lowest
 int all=~(r[0]|r[1]|r[2]|r[3])&1023;
 for(;all;all&=all-1){int w=all&-all,e[4],good=1;for(int i=0;i<4;i++)e[i]=~r[i]&1023&~w;
  while(good&&(e[0]|e[1]|e[2]|e[3])){int s[4]={0},i=0;while(!e[i])i++;s[i]=e[i]&-e[i];for(;;){int same=1;for(i=0;i<4;i++){int t=(s[i]|s[i]<<1|s[i]>>1|(i?s[i-1]:0)|(i<3?s[i+1]:0))&e[i];same&=t==s[i];s[i]=t;}if(same)break;}int c=0;for(i=0;i<4;i++)c+=__builtin_popcount(s[i]),e[i]&=~s[i];if(c&3)good=0;}
  if(good)return 1;}
 return 0;}
static uint64_t most;static int over;
static double tally(const Board*b,int n){ // the exact chance with n to come, the last piece an I and the others even. Once more than `most` boards are tried, over is set and it means nothing
 float v;if(over)return 0;if(tenKnown(b,n,&v))return v;
 int cells=4*n;for(int i=0;i<20;i++)cells+=__builtin_popcount(b->rows[i]);
 if(cells==80){int x=b->rows[19];if(__builtin_popcount(x)==9&&b->rows[18]==x&&b->rows[17]==x&&b->rows[16]==x){uint16_t r[4]={b->rows[15],b->rows[14],b->rows[13],b->rows[12]};if(!fours(r))return 0;}}
 uint64_t a=(uint64_t)n<<60,c=0;for(int i=0;i<6;i++)a|=(uint64_t)b->rows[19-i]<<10*i;for(int i=6;i<12;i++)c|=(uint64_t)b->rows[19-i]<<10*(i-6);
 uint64_t at=tenHash(a^tenHash(c+1))&seenMask;while(seen[at].a){if(seen[at].a==a&&seen[at].b==c)return seen[at].v;at=(at+1)&seenMask;}
 if(used>=most){over=1;return 0;}
 double s=0;for(int q=0;q<7;q++){Board l[MAXC];int m=choices(b,q,l);double top=0;for(int j=0;j<m&&!over;j++)if(!l[j].finished){double u=tally(l+j,n-1);if(u>top)top=u;}s+=top;}
 if(over)return 0;at=tenHash(a^tenHash(c+1))&seenMask;while(seen[at].a)at=(at+1)&seenMask;seen[at]=(Seen){a,c,s/7};used++;return s/7;
}
static void countUpTo(int bits,uint64_t limit){seenMask=(1ull<<bits)-1;most=limit;assert(most<seenMask*3/4);free(seen);seen=calloc(seenMask+1,sizeof*seen);assert(seen);}
static void countAfresh(void){memset(seen,0,(seenMask+1)*sizeof*seen);used=0;over=0;}
// every landing's chance with n to come, to u if it's given. The best one's, or -1 if they can't all be counted
static double counted(const Board*a,int m,int n,float*u){
 if(n>8||m<1)return -1;
 countAfresh();double top=0,v[MAXC];for(int j=0;j<m&&!over;j++){v[j]=a[j].finished?0:tally(a+j,n);if(v[j]>top)top=v[j];}
 if(over)return -1;if(u)for(int j=0;j<m;j++)u[j]=v[j];return top;}
