"""Shared luck: pairs of players on the same race numbers. For each way of dealing, how alike the pieces and the luck are and how noisy the result is.
usage: python3 tools/sharedluck.py DIR > shared.csv, DIR being tools/sharedluck.sh's F. Dealing: same pieces; own, shared luck by each player's own order;
weak, by the 1,003-weight network's; apart, other pieces for each. The piece columns say how often both got the same."""
import sys,gzip,numpy as np
P=sys.argv[1]+'/share/'
def load(n):
    f=[P+f'{n}-{i}.csv' for i in (1,1025,2049,3073)]
    try: return np.array([list(map(float,l.split(','))) for x in f for l in open(x)])
    except FileNotFoundError: return None
def pieces(n,L):
    a=np.full((4097,L),-1,np.int8)
    for i in (1,1025,2049,3073):
        for l in gzip.open(P+f'{n}-{i}.gz','rt'): r,k,q=map(int,l.split(','));a[r,k]=q
    return a[1:]
def out(d,l):  # d less its luck, slope from the other half
    r=d.copy()
    for h in (0,1): x,y=l[1-h::2],d[1-h::2]; r[h::2]-=np.cov(x,y)[0,1]/x.var(ddof=1)*(l[h::2])
    return r
pairs=[('taught','taught2'),('s5a','s5b'),('s10a','s10b'),('taught','13342'),('taught','1003'),('taught','s5a'),('s5a','s10a')]
print('pieces,first,second,dealing,races,tetrises 1,tetrises 2,difference,sd,sd luck out,wins 1 %,draws %,wins 2 %,win share sd,win share sd luck out,luck corr,same piece 1-20 %,same piece 21-50 %,same piece last 20 %,same 1-all %')
cache={}
for L in (100,340):
    for a,b in pairs:
        for d in ('same','own','weak','apart'):
            n='same' if d=='apart' else d; A,B=load(f'{L}-{n}-{a}'),load(f'{L}-{n}-{b}')
            if A is None or B is None: continue
            pa=[cache.setdefault((L,n,x),None) for x in (a,b)]
            for i,x in enumerate((a,b)):
                if cache[L,n,x] is None: cache[L,n,x]=pieces(f'{L}-{n}-{x}',L)
            pa=cache[L,n,a];pb=cache[L,n,b]
            if d=='apart': B=np.roll(B,1,0);pb=np.roll(pb,1,0)
            t=A[:,1]-B[:,1];k=A[:,9]-B[:,9];w=(np.sign(t)+1)/2
            def same(i,j):
                m=(pa[:,i:j]>=0)&(pb[:,i:j]>=0);return 100*((pa[:,i:j]==pb[:,i:j])&m).sum()/max(1,m.sum())
            print(f"{L},{a},{b},{d},{len(A)},{A[:,1].mean():.2f},{B[:,1].mean():.2f},{t.mean():.3f},{t.std():.3f},{out(t,k).std():.3f},{100*(t>0).mean():.1f},{100*(t==0).mean():.1f},{100*(t<0).mean():.1f},{w.std():.3f},{out(w,k).std():.3f},{np.corrcoef(A[:,9],B[:,9])[0,1]:.2f},{same(0,20):.0f},{same(20,50):.0f},{same(L-20,L):.0f},{same(0,L):.0f}")
