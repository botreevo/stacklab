"""Candidates for the guide's head-to-heads: python3 examples.py TAG. No trick on offer, all six pick the landing on the left over every other, and by a clear margin over the one on the right"""
from rules import *;from draw import board,spots,CSS
trick=np.bincount(idx,ln==4,n)>0;rng=np.random.default_rng(5)
def sheet(name,P,least=.12,m=None,k=24,gaps=0):
    i,x,y=P.T;d=v[:,x]-v[:,y];g=b0.gaps[i]<=2 if gaps else b0.gaps[i]==0
    r0=np.abs(np.diff(b0.h[:,:9],axis=1)).sum(1)
    ok=(d.min(0)>least)&~trick[i]&(best[:,i]==x).all(0)&g&(b0.top[i]<=12)&(b0.top[i]>=4)&(r0[i]<=15)
    if m is not None:ok&=m
    ok=np.where(ok)[0];print(name,len(ok));pick=ok[rng.permutation(len(ok))[:k]]
    h=['<style>:root{--c1:#257de0;--c2:#f47230;--c3:#00b894;--axis:#a8a8a8}body{font:13px sans-serif;display:grid;grid-template-columns:repeat(6,1fr);gap:14px}',CSS,'</style>']
    for j in pick:
        s=max(8,min(20,b0.top[i[j]]+4));h.append(f'<div>{i[j]} {x[j]-off[i[j]]} {y[j]-off[i[j]]} {N[a["piece"][i[j]]]} {np.median(d[:,j]):.2f} [{d[:,j].min():.2f}]<div class="pair">'+''.join(board(a['rows'][i[j]],spots(land[q[j]]),show=s) for q in (x,y))+'</div></div>')
    open(f'ex-{name}.html','w').write(''.join(h))
o={k:p for k,(p,w) in out.items()}
P=o['low beside'];sheet('low',P,m=np.abs(rough[P[:,1]]-rough[P[:,2]])<=2)
sheet('wait',o['tidy: wait']);sheet('gap',o['gap: clear above it'],.1,gaps=1);sheet('slot',o['no deep slot'])
P=o['no deep slot'][:,[0,2,1]];sheet('slotexc',P,.05,m=f.h[P[:,2],8]>b0.h[P[:,0],8],k=12)
P=o['gap: clear above it'][:,[0,2,1]];sheet('gapexc',P,.05,gaps=1,k=12)
P=o['tidy: wait'][:,[0,2,1]];sheet('waitexc',P,.05,k=12)
