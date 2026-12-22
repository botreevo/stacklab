"""A fixed test set of boards for 340-piece networks, judged by playing on (src/playout.c) instead of by another network.

  testset.py contested P.txt CHOICES ... [--known VALUES.gz ...]      > contested.txt
      the distinct landings the players picked on each board, where there are two or more; with --known only those not yet valued
  testset.py values [--at10] PLAYOUTS.txt CONTESTED.txt [ENDS.txt ENDVALUES.txt] > values.txt
      one line a board: race left piece, then for each landing its points, end flag and rows, and the means of its even and its odd playouts.
      By default the values after the full playout; with ENDS and ENDVALUES (playout value) those with another network's value at the end.
      --at10 takes the values after 10 pieces instead
  testset.py compare P.txt VALUES.gz[,VALUES.gz] BASE.txt OTHER.txt ...
      each setting of OTHER against the same setting of BASE, in % of the maximum score. Every board counts, 0 where they choose alike.
      `missing` is the share of boards where a landing in the comparison has no value: those count as 0, so read the gap with care if it is large

CHOICES come from `agree choose` on the same P. Errors are over races and include the playouts' noise, which is also given apart.
Values are noisy, so only gaps between players mean anything: never the gap to the best of several.
"""
import gzip,sys
import numpy as np
S=['no search','best 3 one ahead','.01 two ahead','.002 two ahead','.001 three ahead'];PC=340/408
op=lambda p:gzip.open(p,'rt') if p.endswith('.gz') else open(p)
def landings(w):return [tuple(w[i:i+3]) for i in range(0,len(w),3)]
def values(paths):
    V={}
    for p in paths:
        for l in op(p):
            w=l.split();d=V.setdefault(tuple(w[:3]),{})
            for i in range(3,len(w),5):d[tuple(w[i:i+3])]=(float(w[i+3]),float(w[i+4]))
    return V
def contested(a):
    known={}
    if '--known' in a:i=a.index('--known');known=values(a[i+1:]);a=a[:i]
    for rows in zip(op(a[0]),*map(op,a[1:]),strict=True):
        key=rows[0].split()[:3];s=list(dict.fromkeys(x for r in rows[1:] for x in landings(r.split())));k=known.get(tuple(key),{})
        # a board nobody disagreed on before has no values at all, so all its landings are played
        if len(s)>1:
            s=[x for x in s if x not in k]
            if s:print(*key,*(y for x in s for y in x))
def fold(a):
    ends=None;col=1
    if a[0]=='--at10':col=0;a=a[1:];assert len(a)==2
    if len(a)==4:ends=np.loadtxt(a[3]);at=0
    for p,c in zip(op(a[0]),op(a[1]),strict=True):
        w=p.split();k=int(w[3]);s=landings(c.split()[3:]);assert w[:3]==c.split()[:3] and len(s)==k
        x=np.array(w[4:],float).reshape(k,2,-1)[:,col]
        if ends is not None:x=ends[at:at+x.size].reshape(x.shape);at+=x.size
        print(*w[:3],*(y for i in range(k) for y in (*s[i],f'{x[i,::2].mean():.1f}',f'{x[i,1::2].mean():.1f}')))
    assert ends is None or at==len(ends)
def compare(a):
    P=[l.split()[:3] for l in op(a[0])];V=values(a[1].split(','));g=np.unique([int(p[0]) for p in P],return_inverse=True)[1];N=len(P);G=g.max()+1
    C=[[landings(l.split()) for l in op(f)] for f in a[2:]];assert all(len(c)==N for c in C)
    print('player,setting,differ_pct,gap_pct_of_max,se,playout_noise,missing_pct')
    for f,c in zip(a[3:],C[1:]):
        for s in range(len(c[0])):
            d=np.zeros((N,2));differ=miss=0
            for n in range(N):
                x,y=C[0][n][s],c[n][s]
                if x==y:continue
                differ+=1;v=V.get(tuple(P[n]),{})
                if x in v and y in v:d[n]=np.subtract(v[y],v[x])
                else:miss+=1
            m=d.mean(1);t=np.bincount(g,m-m.mean(),G)
            print(f'{f},{S[s]},{100*differ/N:.1f},{m.mean()*PC:+.3f},{np.sqrt((t**2).sum()*G/(G-1))/N*PC:.3f},{np.sqrt(((d[:,0]-d[:,1])**2/4).sum())/N*PC:.3f},{100*miss/N:.2f}')
if __name__=='__main__':{'contested':contested,'values':fold,'compare':compare}[sys.argv[1]](sys.argv[2:])
