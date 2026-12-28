/* Can this board still make a perfect ten? provenLost(rows, n) says 1 if it surely can't, whatever the pieces: rows from the top, n pieces to come, any number of Tetrises to make. 0 says nothing. The rule in plain words:
   A perfect ten clears lines only four at a time, so the rows on the board (and the empty ones over them that the pieces will fill) leave in fours. Look for an order in which they can go:
     1. Each time, four rows go that touch at that moment, with an upright I in a column that's empty in all four. The I comes from above, so that column is also empty in the next three rows up, and an I can get down there from the top.
        The I also has to stand on something, or it falls on. So if there's a row under the four, its cell in that column is a block by then: it is one now, or a piece could reach it (as in 2), and it isn't kept for a later I.
     2. Every other empty cell of those four rows has been filled before. So a piece must have been able to reach it, sliding and turning, past the blocks there are now, with the rows that had gone by then taken out.
     3. In the end every empty cell but the wells' is filled by whole pieces. So each area of them that hangs together, counting rows as neighbours once those between them have gone, is a multiple of four cells.
   If no order does all three, the board is lost. Blocks still to be placed are left out of 1 and 2, which only makes them easier, so a board that can be won is never called lost.
   proofLimit: steps before it gives up (and says 0). proofParts: 1 the I coming from above, 2 rule 2, 4 rule 3, 8 the I standing on something. 15 is all */
static long proofSteps,proofLimit=20000;static int proofParts=15,proofGaveUp;
enum{ProofSeen=1<<16};static uint64_t proofSeen[ProofSeen];static int proofSlot[ProofSeen/2],proofKept;
static uint64_t proofMix(uint64_t z){z=(z^z>>30)*0xbf58476d1ce4e5b9ull;z=(z^z>>27)*0x94d049bb133111ebull;return z^z>>31;}
// every cell of the rows r[0..s) that some piece can cover on its way from the top; tall[y]: columns where an upright I can stand with its lowest cell in row y
static void proofReach(const int*r,int s,int*cov,int*tall){
 uint32_t w[48],fit[4][46],reach[4][46];for(int y=-4;y<s+4;y++)w[y+4]=y<0?0xffff:y<s?r[y]<<3|0xE007:0xE007;for(int y=0;y<s;y++)cov[y]=tall[y]=0;
 for(int q=0;q<7;q++){int T=FIRST[q*4+3]+1;
  for(int t=0;t<T;t++){int g=GRIDS[q*4+t];for(int R=0;R<s+4;R++){uint32_t bad=0;for(int i=0;i<4;i++){int l=g>>(12-4*i)&15;uint32_t line=w[s+7-R-i];for(int c=0;c<4;c++)if(l>>c&1)bad|=line>>c;}fit[t][R]=~bad&0x1fff;}}
  for(int R=0;R<s+4;R++){uint32_t any=0;
   for(int t=0;t<T;t++)any|=reach[t][R]=R?fit[t][R]&reach[t][R-1]:fit[t][0];if(!any)break;
   for(int more=1;more;){more=0;for(int t=0;t<T;t++){uint32_t F=fit[t][R],a=reach[t][R],was=a,b;if(T>1)a|=(reach[(t+1)%T][R]|reach[(t+T-1)%T][R])&F;do{b=a;a|=(a<<1|a>>1)&F;}while(a!=b);if(a!=was)reach[t][R]=a,more=1;}}
   for(int t=0;t<T;t++){uint32_t a=reach[t][R];if(!a)continue;int g=GRIDS[q*4+t],low=-1,wide=0,at=0;
    for(int i=0;i<4;i++){int l=g>>(12-4*i)&15,y=s+3-R-i;if(!l)continue;low=y;wide|=l;if(y<s&&y>=0){uint32_t v=0;for(int c=0;c<4;c++)if(l>>c&1)v|=a<<c;cov[y]|=v>>3&1023;}}
    if(!(wide&(wide-1))&&low>=0&&low<s){while(!(wide>>at&1))at++;tall[low]|=(a<<at)>>3&1023;}}}}}
static int proofAreas(const int*e,const uint64_t*by,int h){int left[40];for(int y=0;y<h;y++)left[y]=e[y];
 for(int y=0;y<h;y++)while(left[y]){int p[40]={0},c=0;uint64_t todo=1ull<<y;p[y]=left[y]&-left[y];
  while(todo){int i=__builtin_ctzll(todo);todo&=todo-1;int t=p[i];for(int b=0;b!=t;){b=t;t|=(t<<1|t>>1)&left[i];}p[i]=t;for(uint64_t u=by[i]&~(1ull<<i);u;u&=u-1){int j=__builtin_ctzll(u),more=t&left[j]&~p[j];if(more)p[j]|=more,todo|=1ull<<j;}}
  for(int i=0;i<h;i++)c+=__builtin_popcount(p[i]),left[i]&=~p[i];if(c&3)return 0;}
 return 1;}
// at[0..k): the rows left, bottom first; those under `high` aren't empty. r: their blocks. e: cells still to fill but for the wells. cov: cells some piece could reach so far. by: which rows have touched. no: cells that can't be a well, as an earlier I stands on what fills them
static int proofParts_(const int*r,int*e,const int*cov,uint64_t*by,int*no,const int*at,int k,int high,int h){
 int s=0,here[40],now[40],tall[44]={0};while(s<k&&at[s]<high)s++;if(!s)return !(proofParts&4)||proofAreas(e,by,h);
 if(proofSteps++>=proofLimit){proofGaveUp=1;return 1;}
 if(proofParts&11){for(int i=0;i<s;i++)here[i]=r[at[i]];proofReach(here,s,now,tall);}
 int c2[40];memcpy(c2,cov,sizeof c2);if(proofParts&10)for(int i=0;i<s;i++)c2[at[i]]|=now[i];
 uint64_t key=0x1234;for(int i=0;i<k;i++)key=proofMix(key+at[i]);if(proofParts&4)for(int y=0;y<h;y++)key=proofMix(key^(uint64_t)e[y]<<40^by[y]);if(proofParts&10)for(int i=0;i<s;i++)key=proofMix(key^c2[at[i]]);if(proofParts&8)for(int i=0;i<k;i++)key=proofMix(key^no[at[i]]);key|=1;
 int z=key>>40&(ProofSeen-1);while(proofSeen[z]){if(proofSeen[z]==key)return 0;z=(z+1)&(ProofSeen-1);}if(proofKept<ProofSeen/2)proofSeen[z]=key,proofSlot[proofKept++]=z;
 for(int q=s-1;q>=0;q--){if(q+3>=k)continue;int a=1023,open=1;for(int i=q;i<q+4;i++){a&=~r[at[i]]&~no[at[i]]&1023;if((proofParts&2)&&at[i]<high&&(~r[at[i]]&1023&~c2[at[i]]))open=0;}if(!open)continue;
  if(proofParts&1){for(int i=q+4;i<q+7&&i<k;i++)a&=~r[at[i]];a&=tall[q];}if((proofParts&8)&&q)a&=r[at[q-1]]|c2[at[q-1]];if(!a)continue;
  int rest[40];for(int i=0,j=0;i<k;i++)if(i<q||i>q+3)rest[j++]=at[i];int x=q?at[q-1]:-1,y=q+4<k?at[q+4]:-1;uint64_t bx=0,b2=0;if(x>=0&&y>=0){bx=by[x];b2=by[y];by[x]|=1ull<<y;by[y]|=1ull<<x;}
  int ok=0;for(;a&&!ok;a&=a-1){int w=a&-a;for(int i=0;i<4;i++)e[at[q+i]]&=~w;int was=q?no[at[q-1]]:0;if((proofParts&8)&&q)no[at[q-1]]|=w;ok=proofParts_(r,e,c2,by,no,rest,k-4,high,h);if(q)no[at[q-1]]=was;for(int i=0;i<4;i++)e[at[q+i]]|=w;}
  if(x>=0&&y>=0)by[x]=bx,by[y]=b2;if(ok)return 1;}
 return 0;}
static int provenLost(const uint16_t*rows,int n){
 int cells=4*n,high=0,r[40]={0},e[40],cov[40]={0},no[40]={0},at[40];uint64_t by[40];for(int y=0;y<20;y++){cells+=__builtin_popcount(rows[y]);r[y]=rows[19-y];if(r[y])high=y+1;}
 int m=cells/40;if(cells%40||high>4*m)return 1;proofGaveUp=0;if(!m)return 0;assert(m<=10);
 for(int y=0;y<40;y++)e[y]=~r[y]&1023;for(int y=0;y<4*m;y++)by[y]=1ull<<y|(y?1ull<<(y-1):0)|(y<4*m-1?1ull<<(y+1):0),at[y]=y;
 for(int i=0;i<proofKept;i++)proofSeen[proofSlot[i]]=0;proofKept=0;proofSteps=0;return !proofParts_(r,e,cov,by,no,at,4*m,high,4*m);}
