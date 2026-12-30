"""The slot rule as the guide teaches it: without pairs where the slot-free landing builds on column 9 while two or more rows are ready. The same playouts."""
import sys;sys.argv=['x','sb']
from burn import *
P=np.load('sb/roll-pairs.npy')[2];x=P[:,1];i=P[:,0];m=~((f.h[x,8]>b0.h[i,8])&(b0.run[i]>=2))
T=[np.fromfile(f'sb/roll-{k}-0.bin',R).reshape(6,400,2,128)[2] for k in 'AEF']
t=np.mean([z['tetrises'].mean(-1) for z in T],0);d=sum((z['died']>0).sum(-1) for z in T)
for nm,q in(('as taught',m),('the exception',~m)):
    e=lambda a:a.std(ddof=1)/len(a)**.5;g=t[q,0]-t[q,1];u=(d[q,1]-d[q,0])/384;w=v[:,P[q,1]]>v[:,P[q,2]]
    print(nm,q.sum(),f'tricks {t[q,0].mean():.3f} v {t[q,1].mean():.3f}, {g.mean():+.3f} ± {e(g):.3f}; topped out {d[q].sum(0)} of {384*q.sum()}, fewer {u.mean():+.6f} ± {e(u):.6f}')
P,w=out['no deep slot'];q=~((f.h[P[:,1],8]>b0.h[P[:,0],8])&(b0.run[P[:,0]]>=2));print('votes as taught',q.sum(),(100*w[:,q].mean(1)).round(1),'five+',100*(w[:,q].sum(0)>=5).mean(),'six',100*w[:,q].all(0).mean())
