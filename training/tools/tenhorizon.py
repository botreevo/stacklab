"""Reads tools/tenhorizon.c: RIGHT=... python3 tools/tenhorizon.py OUT.csv LANDINGS.. -- HORIZON..   Squared errors are of the gaps between a board's landings, in squared % of the board's chance."""
import sys,numpy as np
import tenlost as t
a=sys.argv[2:];cut=a.index('--');P=t.load(a[:cut]);X={}
for f in a[cut+1:]:
    for l in open(f):
        q=l.split(',');X.setdefault(int(q[2]),{})[int(q[0]),int(q[1])]=(float(q[3]),np.array(q[4:],float))
rng=np.random.default_rng(3);K=[];HS=sorted(X)
c=lambda z:z-z.mean(0)
def cross(A,B): # mean over landings of A's true value x B's, from groups: A and B hold (landings, groups), independent noise
    return (A.mean(1)*B.mean(1)).mean()
def own(A):s=A.sum(1);return ((s*s-(A*A).sum(1))/(A.shape[1]*(A.shape[1]-1))).mean()
for (lo,hi),S in t.prepare(P):
    J=[p for p in S if p['n']>1]
    for p in J:
        T=100*c(p['x']);r=[own(T-100*c(p['look']/p['look'].mean())[:,None])];sec=[]
        for H in HS:
            g=[X[H][p['k'],int(j)] for j in p['at']];L=np.stack([q[1] for q in g]);L=100*c(L/L.mean());sec.append(np.mean([q[0] for q in g]))
            r+=[own(T)+own(L)-2*cross(T,L),L.var(1,ddof=1).mean()*8] # one playout's noise: the groups are of 8
        K.append((lo,p['w']*(hi-lo+1)/sum(q['w'] for q in S),r,sec))
W=np.array([k[1] for k in K]);R=np.array([k[2] for k in K]);C=np.array([k[3] for k in K]);st=np.array([k[0] for k in K])
def sums(i):w=W[i];return (w[:,None]*R[i]).sum(0)/w.sum()
out=['stretch,pieces,squared error,its se,taken off the look\'s,its se,noise of one playout,ms a playout,score']
for name,ix in [('all',np.arange(len(K)))]+[(f'{lo} to {hi}',np.flatnonzero(st==lo)) for lo,hi in t.ST]:
    m=sums(ix);b=np.array([sums(rng.choice(ix,len(ix))) for _ in range(1000)]);out.append(f'{name},look,{m[0]:.1f},{b[:,0].std():.1f},,,,,')
    for i,H in enumerate(HS):
        S=m[0]-m[1+2*i];N=m[2+2*i];ms=1000*np.average(C[ix,i],weights=W[ix]);out.append(f'{name},{H},{m[1+2*i]:.1f},{b[:,1+2*i].std():.1f},{S:.1f},{(b[:,0]-b[:,1+2*i]).std():.1f},{N:.0f},{ms:.2f},{max(S,0)**2/(ms*(max(S,0)+N/8)):.4f}')
open(sys.argv[1],'w').write('\n'.join(out)+'\n');print('\n'.join(out))
