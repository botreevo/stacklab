"""level.py: a player's level, the share of step 1's features dropped at which they would have their record (PLAN.md point 11, step 3).
usage: python3 tools/level.py TABLE.csv BEST TIMES PIECES        the level, its range, and the next game's chances
       python3 tools/level.py fit GAMES.csv... > TABLE.csv       the table, from games of src/dropplay.c with MIX=1 and goal 0
A game's line: game,share,goal,made,won,final,topped,pieces,pieces left when the goal was made or lost (0 never).
TABLE.csv has a line for each share and goal: t,goal,c0,...,c10,pieces. c0 to c10: the chance of each final count for a player at share t who goes for
goal, then one more, or for the most still possible once it's lost. pieces: the mean length of a game.

The record is the best, how many times it was reached, and all pieces played. The player goes for the best so far, at least 1, and one more once that's made.
The level is the share at which a better record is as likely as a worse one after that many pieces, equal ones counting half each way. Records are ordered
by the best, then the times. With a best of 0 it's the share at which still having none has a chance of one half. The range is the shares at which the
record is in neither the best nor the worst 10%; with a best of 0 it has no weak end. The chances are tools/forecast.py's, with pieces over the mean length as games."""
import csv,os,sys
import numpy as np
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)));import forecast as F
K=10;MOST=.6;SHARES=np.round(np.arange(0,.6001,.01),3)
def basis(t,knots=6):
    """Natural cubic spline of the share."""
    k=np.linspace(0,MOST,knots);t=np.asarray(t,float);d=lambda j:(np.clip(t-k[j],0,None)**3-np.clip(t-k[-1],0,None)**3)/(k[-1]-k[j])
    return np.stack([np.ones_like(t),t]+[(d(j)-d(knots-2))*10 for j in range(knots-2)],1)
def fit(files,at):
    G=np.concatenate([np.loadtxt(f,delimiter=',') for f in files]);R=[];A=basis(at)
    for g in range(1,K+1):
        x=G[G[:,2]==g];X=basis(x[:,1]);up=np.ones((len(at),K+2));up[:,K+1]=0
        for n in range(1,K+1):
            y=(x[:,5]>=n)*1.;w=np.zeros(X.shape[1]);w[0]=-3
            P=np.diag([1e-3]+[1e-2]*(X.shape[1]-1)) # holds a count that's hardly ever reached
            for _ in range(60):
                p=1/(1+np.exp(-np.clip(X@w,-30,30)));s=np.linalg.solve((X*(p*(1-p))[:,None]).T@X+P,X.T@(y-p)-P@w);s*=min(1,5/abs(s).max());w+=s
                if abs(s).max()<1e-6:break
            up[:,n]=np.minimum(up[:,n-1],1/(1+np.exp(-A@w)))
        pieces=A@np.linalg.lstsq(X,x[:,7],rcond=None)[0]
        for i,t in enumerate(at):R.append((t,g,-np.diff(up[i]),pieces[i]))
    return sorted(R,key=lambda r:r[:2])
class Table:
    def __init__(self,rows,to=SHARES):
        """rows: (share, goal, 11 chances, pieces)"""
        t=sorted({r[0] for r in rows});c=np.zeros((len(t),K+1,K+1));p=np.zeros((len(t),K+1))
        for s,g,x,n in rows:c[t.index(s),g]=x;p[t.index(s),g]=n
        c[:,0]=c[:,1];p[:,0]=p[:,1];self.t=to;line=lambda a:np.stack([np.interp(to,t,a[:,i]) for i in range(a.shape[1])],1);self.p=line(p);self.c=np.stack([line(c[:,g]) for g in range(K+1)],1);self.c/=self.c.sum(2,keepdims=True)
    @classmethod
    def read(cls,name):return cls([(float(r['t']),int(r['goal']),np.array([float(r[f'c{i}']) for i in range(K+1)]),float(r['pieces'])) for r in csv.DictReader(open(name))])
    def chances(self,t,best):
        """The next game's chance of each final count at share t, for a player with this best."""
        g=max(best,1);return np.array([np.interp(t,self.t,self.c[:,g,i]) for i in range(K+1)])
def place(T,best,times,pieces):
    """At each share: where the record sits among all records, 0 the worst, 1 the best. And the chance of this very record."""
    games=np.maximum(pieces/T.p[:,max(best,1)],times if best else 0)
    if best==0:same=T.c[:,1,0]**games;return same,same
    below,same=F.ranks(T.c,np.maximum(games,1),best,times);return below+same/2,same
def cross(T,y,at): # y rises with the share
    y=np.maximum.accumulate(y);i=int((y<at).sum())
    return float(T.t[0]) if i==0 else float(T.t[-1]) if i==len(y) else float(T.t[i-1]+(T.t[i]-T.t[i-1])*(at-y[i-1])/(y[i]-y[i-1]))
def level(T,best,times,pieces):
    """The level, the strong and the weak end of its range, and how likely each share of T.t makes the record, adding to 1. None before any piece."""
    if pieces<=0:return None
    y,same=place(T,best,times,pieces);return cross(T,y,.5),cross(T,y,.1),float(T.t[-1]) if best==0 else cross(T,y,.9),same/same.sum()
def matches(c,best):return c[max(best,1):].sum(),c[best+1:].sum()
if __name__=='__main__':
    if sys.argv[1]=='fit':
        print('t,goal,'+','.join(f'c{i}' for i in range(K+1))+',pieces')
        for t,g,c,p in fit(sys.argv[2:],np.round(np.arange(0,.6001,.025),3)):print(f'{t:g},{g},'+','.join(f'{x:.7g}' for x in c)+f',{p:.2f}')
        sys.exit()
    T=Table.read(sys.argv[1]);b,m,n=map(int,sys.argv[2:5]);l=level(T,b,m,n)
    if l is None:sys.exit('no pieces yet, so no level')
    c=T.chances(l[0],b);w=l[3]@T.c[:,max(b,1)];print(f'{100*l[0]:.1f}% dropped, range {100*l[1]:.1f}% to {100*l[2]:.1f}%');print('next game:',' '.join(f'{i}: {100*x:.1f}%' for i,x in enumerate(c)))
    for name,x in(('at the level',c),('every share by its likelihood',w)):a,z=matches(x,b);print(f'{name}: at least {max(b,1)}: {100*a:.1f}%, more than {b}: {100*z:.2f}%')
