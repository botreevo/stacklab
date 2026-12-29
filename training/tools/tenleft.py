"""How much error a player's values keep after its search, by boards played on to the countable end (PLAN.md, "What lessons would teach what a deep search doesn't already see?", step 1).
   RIGHT=runs-ten/lost/right.csv python3 tools/tenleft.py LANDINGS FOLDER NAME...    LANDINGS: src/tenlost.c's lines; FOLDER/NAME.csv: src/tenleft.c's. The first NAME decides."""
import sys,os,numpy as np
sys.path.insert(0,'tools');import tenlost as T
land,folder,*names=sys.argv[1:];G=8;R=np.random.default_rng(1);ROUND=('glance','first round','second round','search')
P=T.load([land]);P=[p for (lo,hi),S in T.prepare(P) for p in S if p['n']>1 and not p.update(st=(lo,hi))]
V={n:{(int(x[0]),int(x[2])):x[3:] for x in np.loadtxt(f'{folder}/{n}.csv',delimiter=',')} for n in names}
b={}
for lo,hi in T.ST:
    S=[p for p in P if p['st']==(lo,hi)]
    for half in(0,1):
        B=T.slopes([p for p in S if p['k']//5%2!=half])
        for p in S:
            if p['k']//5%2==half:p['y']=p['c']-B[0]*p['e']-B[1]*p['l'] # the luck out
    for n in names:
        for r in range(4):
            v=[np.array([V[n][p['k'],j][r] for j in p['at']]) for p in S];w=[p['w']/max(p['v'],1e-12) for p in S]
            # the level: the same weight for every share of a board's chance
            f=sum(a*p['y'].mean() for a,p in zip(w,S))/sum(a*x.mean() for a,x in zip(w,v));b[lo,n,r]=f
            for p,x in zip(S,v):p[n,r]=x*f
    for p in S:p['size']=max([p['y'].mean()]+[p[n,r].mean() for n in names for r in range(4)])
def error(p,v): # by products of separate groups
    d=(v[:,None]-p['y'])/p['size'];d=d-d.mean(0);return ((d.sum(1)**2-(d*d).sum(1))/(G*(G-1))).mean()
W=np.array([p['w'] for p in P]);E={(n,r):np.array([error(p,p[n,r]) for p in P]) for n in names for r in range(4)}
E['truth']=np.array([error(p,p['y'].mean(1)*0) for p in P]);I=[R.integers(0,len(P),len(P)) for _ in range(4000)]
def m(e,i=slice(None)):return 1e4*(W[i]*e[i]).sum()/W[i].sum()
def rng(f):x=[f(i) for i in I];return np.percentile(x,2.5),np.percentile(x,97.5)
if __name__=='__main__':
    print(f'{len(P)} boards. Squared error of the gaps between landings, in (%% of the board)^2, 95%% by boards. Gaps as such: %.2f (%.2f to %.2f)'%((m(E["truth"]),)+rng(lambda i:m(E["truth"],i))))
    print('levels, search over playouts:',{n:[round(1/b[lo,n,3],2) for lo,_ in T.ST] for n in names[:1]})
    print('network,round,error,low,high,share_of_glance,low,high,less_first_network,low,high')
    for n in names:
        for r in range(4):
            e=E[n,r];g=E[n,0];o=E[names[0],r];q=(m(e),*rng(lambda i:m(e,i)),m(e)/m(g),*rng(lambda i:m(e,i)/m(g,i)),m(e-o),*rng(lambda i:m(e-o,i)));print(f'{n},{ROUND[r]},'+','.join(f'{x:.3f}' for x in q))
    a=W*E[names[0],3];s=np.sort(np.abs(a))[::-1];print('largest 1 and 10 boards carry of the search\'s error: %.0f%%, %.0f%%'%(100*s[0]/a.sum(),100*s[:10].sum()/a.sum()))
    for lo,hi in T.ST:
        k=np.array([p['st']==(lo,hi) for p in P]);print(f'{lo} to {hi}: {k.sum()} boards, glance {m(E[names[0],0],k):.2f}, search {m(E[names[0],3],k):.2f}')
