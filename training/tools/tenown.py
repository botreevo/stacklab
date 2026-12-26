"""What a network claims before each piece of its own games with search, against the exact chance each game ended with (PLAN.md, "honest enough for the app").  python3 own.py OUT.csv LABEL=PREFIX:FIRST:GAMES ..."""
import csv,sys,numpy as np
def load(p,first,games):
    N,C,H,G=[],[],[],[]
    for f in range(first,first+games,250):
        t=np.fromfile(f'{p}-{f}.trace','<f4').reshape(-1,4);e=np.flatnonzero(t[:,0]==0);assert len(e)==250;g=np.searchsorted(e,np.arange(len(t)));k=t[:,0]>0
        R=[float(r['chance']) for r in csv.DictReader(open(f'{p}-{f}.csv'))];assert np.allclose(R,t[e,1],rtol=1e-4,atol=1e-9),f
        N.append(t[k,0]);C.append(12.25*t[k,1]);H.append(12.25*t[e,1][g[k]]);G.append(f+g[k])
    return map(np.concatenate,(N,C,H,G))
o=open(sys.argv[1],'w');o.write('player,pieces_from,pieces_to,claim_from,claim_to,claims,claimed_percent,happened_percent,happened_over_claimed,se\n')
for a in sys.argv[2:]:
    n,s=a.split('=');p,f,g=s.split(':');N,C,H,G=load(p,int(f),int(g));G=(G-int(f)).astype(int);wild=G+int(f)==57034281
    for lo,hi in((86,100),(66,85),(46,65),(31,45),(21,30),(9,20)):
        for x,y in((0,1e9),(0,.0003),(.0003,.001),(.001,.003),(.003,.01),(.01,.03),(.03,.1),(.1,.3),(.3,1e9)):
            k=(N>=lo)&(N<=hi)&(C>=x)&(C<y)&~wild
            if k.sum()<500:continue
            A,B=np.bincount(G[k],C[k],int(g)),np.bincount(G[k],H[k],int(g));r=B.sum()/A.sum();se=np.sqrt(((B-r*A)**2).sum())/A.sum();o.write(f'{n},{lo},{hi},{x},{min(y,1)},{k.sum()},{100*C[k].mean():.4g},{100*H[k].mean():.4g},{r:.3f},{se:.3f}\n')
            if y>1:
                if x==0:print(f'{n:8} {lo}-{hi}: claims {100*C[k].mean():.3f}% happens {100*H[k].mean():.3f}%  ratio {r:.2f} ± {se:.2f}; largest claim {C[k].max():.2f}, over 1: {(C[k]>1).sum()}')
