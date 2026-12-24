"""Reads results/lines-left/games.csv.gz: python3 tools/lines_read.py [FILE]. Paired differences by game; PLAN.md, "What does the app lose by counting pieces"."""
import gzip,sys,numpy as np
W=sys.argv[1] if len(sys.argv)>1 else "results/lines-left/games.csv.gz"
def load(n):
    r=[l.strip().split(',') for l in gzip.open(W,'rt')]
    a=np.array([[float(x) for x in v[1:]] for v in r[1:] if v[0]==n])
    return [int(x) for x in a[:,0]],a[:,1:]
def se(x): return x.std(ddof=1)/len(x)**.5
D={}
N={"five-pair-1":"five-1","five-pair-2":"five-2","nes-score-1":"more-1","nes-score-2":"more-2","lines-left-1":"lines-1","lines-left-2":"lines-2","five-pair-1 two ahead":"five2","lines-left-1 two ahead":"lines2"}
for n in list(N):
    k,a=load(n); D[N[n]]=(k,a); p,pc,l,t,o=a[:,:5].T
    print(f"{n:22} n={len(k)} [{k[0]}-{k[-1]}] points {p.mean():.0f}±{se(p):.0f} pieces {pc.mean():.1f} lines {l.mean():.1f} tetr {t.mean():.3f}±{se(t):.3f} rate {400*t.sum()/l.sum():.2f}% topped {100*o.mean():.2f}±{100*se(o):.2f}% last clear from 1 line left a Tetris {100*(l[o==0]==133).mean():.1f}% of finished")
def cmp(name,A,B):
    ks=D[A[0]][0]; assert all(D[x][0]==ks for x in A+B)
    m=lambda c,X: sum(D[x][1][:,c] for x in X)/len(X)
    out=[]
    for nm,c,s in (("points",0,1),("tetrises",3,1),("topped%",4,100),("lines",2,1)):
        x=s*(m(c,A)-m(c,B)); out.append(f"{nm} {x.mean():+.3f}±{se(x):.3f}")
    # rate by jackknife over 100 blocks
    def r(X,mask): return np.mean([400*D[x][1][mask,3].sum()/D[x][1][mask,2].sum() for x in X])
    n=len(ks); b=np.arange(n)%100; J=np.array([r(A,b!=i)-r(B,b!=i) for i in range(100)]); f=np.ones(n,bool)
    out.append(f"rate {r(A,f)-r(B,f):+.2f}±{(99/100*((J-J.mean())**2).sum())**.5:.2f}")
    print(f"{name:26}"," | ".join(out))
F=["five-1","five-2"];M=["more-1","more-2"];L=["lines-1","lines-2"]
cmp("MAIN lines - five",L,F);cmp("control more - five",M,F);cmp("lines - more",L,M)
for i in "12":
    for a,b in (("lines","five"),("more","five"),("lines","more")): cmp(f"{a}-{i} - {b}-{i}",[f"{a}-{i}"],[f"{b}-{i}"])
cmp("two ahead lines2 - five2",["lines2"],["five2"])
