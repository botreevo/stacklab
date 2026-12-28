# time a move over today's best: the pieces before the players can differ (over 12 to come) are the same work, so their time is taken as the mean of the three, and the rest is each one's own
import numpy as np
def L(n):
    o=[]
    for f in range(56003000,56004600,50):
        t=np.fromfile(f'/tmp/claude-0/s/989933478926/scratchpad/edge/clock2/{n}-{f}.trace','<f4').reshape(-1,4);a=0
        for e in np.flatnonzero(t[:,0]==0): m=t[a:e];a=e+1;late=m[:,0]<=12;o.append((m[~late,3].sum(),m[late,3].sum(),len(m)))
    return np.array(o,float)
D={n:L(n) for n in('now','kept','counted')};E=sum(d[:,0] for d in D.values())/3;rng=np.random.default_rng(1);assert all(len(d)==1600 for d in D.values())
def r(n,i): f=lambda d:(E[i].sum()+d[i,1].sum())/d[i,2].sum(); return f(D[n])/f(D['now'])
for n,d in D.items():
    b=[r(n,rng.integers(0,1600,1600)) for _ in range(1000)];w=d[:,:2].sum()/d[:,2].sum()/(D['now'][:,:2].sum()/D['now'][:,2].sum())
    print(n,'before %.1f ms, last 12 pieces %.1f ms a game'%(1e3*d[:,0].mean(),1e3*d[:,1].mean()),'time a move over now %.3f +- %.3f'%(r(n,np.arange(1600)),np.std(b)),'(whole games %.3f)'%w)
