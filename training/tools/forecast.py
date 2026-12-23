"""forecast.py: a player's level from their best, and what a board can still come to at that level (PLAN.md point 11, steps 3 and 4).
usage: python3 tools/forecast.py TABLE.csv BEST TIMES PIECES      the level, its likely range, and the next game's chances
TABLE.csv has a line for each skill and goal: t,goal,c0,...,c10,pieces,until. c0 to c10 are the chances of each final count for a player of skill t who
goes for goal or more in a new game, pieces the mean length of a game, until the mean pieces until the goal is made or lost.

**The level** is the skill at which the player's record is the middle outcome. Records are ordered by the best, then by how often it was reached. At the
level, as many players would have a better record after that many pieces as a worse one, counting half of those with the same record on each side.
The likely range is where the record sits between the lowest 10% and the highest 10%.
**What the player went for** (an assumption, HOW in the environment): match, the best so far, at least 1, and one more once it's made; or beat, one
more than the best so far. **Games** aren't an input, so they are pieces over the mean length of a game at that skill, played out (QUITS=1: a game is given
up as soon as the goal is lost).

**Two ways to use it.** One level: all chances at that skill. Or every skill counted by how likely it makes the record, all skills from 0 to 1 being
equally likely beforehand: weights() gives a few skills and their weights, and a board's chances are the weighted mean of its chances at those.
tools/forecast_test.py compares the two.

As a module: Table(file), level(table,best,times,pieces), weights(...), live(chances,best) and next_game(table,t,best)."""
import csv,os,sys
import numpy as np
from math import lgamma
K=10
class Table:
    def __init__(self,rows):
        """rows: (t, goal, 11 chances, pieces, until)"""
        self.t=np.array(sorted({r[0] for r in rows}));at={t:i for i,t in enumerate(self.t)};n=len(self.t)
        self.c=np.zeros((n,K+1,K+1));self.whole=np.zeros((n,K+1));self.until=np.zeros((n,K+1))
        for t,g,c,p,u in rows:i=at[t];self.c[i,g]=c;self.whole[i,g]=p;self.until[i,g]=u
        self.c[:,0]=self.c[:,1];self.whole[:,0]=self.whole[:,1];self.until[:,0]=self.until[:,1]
    @classmethod
    def read(cls,name):
        return cls([(float(r['t']),int(r['goal']),[float(r[f'c{i}']) for i in range(K+1)],float(r['pieces']),float(r['until'])) for r in csv.DictReader(open(name))])
    def at(self,t):
        """Chances and lengths at skills t, straight between the table's."""
        t=np.clip(np.atleast_1d(t),self.t[0],self.t[-1]);i=np.clip(np.searchsorted(self.t,t,'right')-1,0,len(self.t)-2);w=((t-self.t[i])/(self.t[i+1]-self.t[i]))
        mix=lambda a:a[i]+(a[i+1]-a[i])*w.reshape((-1,)+(1,)*(a.ndim-1))
        return mix(self.c),mix(self.whole),mix(self.until)
def goals(how):return [min(K,max(1,b+(how=='beat'))) for b in range(K+1)]
def ranks(c,games,best,times,how='match'):
    """For each skill: the chance of a worse record, and of this very one, after that many games (a number for each skill, not always whole)."""
    g=goals(how);p=np.stack([c[:,g[b]] for b in range(K+1)],1) # skill, best so far, count
    n=len(c);top=int(np.ceil(games.max()));lo=np.floor(games).astype(int);w=games-lo
    if best==0:same=p[:,0,0]**games;return np.zeros(n),same # the times say nothing more
    stay=np.stack([p[:,b,:b+1].sum(1) for b in range(best)],1)     # nothing better than b
    jump=np.stack([p[:,b,best] for b in range(best)],1)
    here=np.zeros((n,best));here[:,0]=1                          # best so far below `best`, after k games
    enter=np.zeros((n,top+1));low=np.zeros((n,top+1));low[:,0]=1
    for k in range(1,top+1):
        enter[:,k]=(here*jump).sum(1);new=here*stay
        for b in range(1,best):new[:,b]+=(here[:,:b]*p[:,:b,b]).sum(1)
        here=new;low[:,k]=here.sum(1)
    hit=np.clip(p[:,best,best],1e-300,1);miss=np.clip(p[:,best,:best].sum(1),1e-300,1);lh=np.log(hit);lm=np.log(miss)
    def after(G): # G whole games for each skill
        same=np.zeros(n);fewer=np.zeros(n);k=np.arange(1,top+1)
        left=G[:,None]-k[None];ok=left>=0;L=np.where(ok,left,0)
        for m in range(times):
            use=ok&(L>=m);x=np.where(use,L,m)
            logc=LG[x]-LG[m]-LG[x-m]+m*lh[:,None]+(x-m)*lm[:,None];v=np.where(use,enter[:,1:]*np.exp(logc),0).sum(1)
            if m==times-1:same=v
            else:fewer+=v
        return low[np.arange(n),G]+fewer,same
    LG=np.array([lgamma(i+1) for i in range(top+times+2)])
    a=after(lo);b=after(np.minimum(lo+1,top))
    return a[0]+(b[0]-a[0])*w,a[1]+(b[1]-a[1])*w
GRID=np.linspace(0,1,201)
def place(table,best,times,pieces,how='match',quits=False):
    """Where the record sits among all records at each skill of GRID, from 0 to 1. And the chance of the record."""
    c,whole,until=table.at(GRID);length=(until if quits else whole)[:,goals(how)[best]]
    games=np.maximum(pieces/length,times if best else 1);below,same=ranks(c,games,best,times,how);return below+same/2,same
def cross(y,at):
    """The skill where y, which falls as skill rises, passes `at`. The end of the scale if it never does."""
    y=np.minimum.accumulate(y);i=int((y>at).sum())
    if i==0:return 0.
    if i==len(y):return 1.
    return float(GRID[i-1]+(GRID[i]-GRID[i-1])*(y[i-1]-at)/(y[i-1]-y[i]))
def level(table,best,times,pieces,how='match',quits=False):
    """The level, and the skills at which this record would be in the highest and in the lowest 10%. None before the first game."""
    if pieces<=0:return None
    y,_=place(table,best,times,pieces,how,quits);return cross(y,.5),cross(y,.9),cross(y,.1)
def weights(table,best,times,pieces,how='match',quits=False,parts=9):
    """Skills and weights: each skill as likely as it makes the record, in `parts` groups of equal weight, each at its mean skill."""
    if pieces<=0:return None
    w=place(table,best,times,pieces,how,quits)[1];w=w/w.sum();c=np.cumsum(w);edge=np.arange(parts+1)/parts;t=[]
    F=np.concatenate([[0],c]);M=np.concatenate([[0],np.cumsum(w*GRID)]);m=np.interp(edge,F,M);return np.diff(m)*parts,np.full(parts,1/parts)
def live(chances,best):
    """From the chance of each final count, 0 to 10: the chance of at least the best, and of more."""
    c=np.asarray(chances,float);return c[max(best,1):].sum(),c[best+1:].sum()
def next_game(table,t,best,how='match'):return table.at(t)[0][0,goals(how)[best]]
def start_again(first,now,left,m=.6):
    """Whether a new game is the better choice: the chance of the goal has fallen under m times what it was at the start, times the share of the pieces
    still to come. The simple rule of tools/newgame.py; the best rule needs saved games of step 2's player."""
    return now<m*first*left/100
if __name__=='__main__':
    T=Table.read(sys.argv[1]);b,m,n=map(int,sys.argv[2:5]);how=os.environ.get('HOW','match');q=os.environ.get('QUITS')=='1';l=level(T,b,m,n,how,q)
    if l is None:sys.exit('no games yet, so no level')
    c=next_game(T,l[0],b,how);print(f'level t = {l[0]:.3f}, likely {l[1]:.3f} to {l[2]:.3f}');print('next game:',' '.join(f'{i}: {100*x:.1f}%' for i,x in enumerate(c)));a,z=live(c,b);print(f'at least {max(b,1)}: {100*a:.1f}%, more than {b}: {100*z:.1f}%')
    t,w=weights(T,b,m,n,how,q);a,z=live(w@T.at(t)[0][:,goals(how)[b]],b);print(f'over every likely skill: at least {max(b,1)}: {100*a:.1f}%, more than {b}: {100*z:.1f}%')
