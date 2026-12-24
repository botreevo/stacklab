"""Read the second-round test: python3 tools/round2_read.py 10|30
As tools/playfit.py, with all five networks on the same resampled races. Rules in PLAN.md, "Would a second round of playout labels gain again?" """
import sys,csv,gzip,os,numpy as np
here=os.path.dirname(os.path.abspath(__file__)); src=open(here+'/playfit.py').read(); ns={'np':np}
exec(src[src.index('def missed'):src.index('rng =')],ns); missed=ns['missed']
N=['n1','new-1','new-2','old-1','old-2']; D=[{} for _ in N]
for r in csv.DictReader(gzip.open(here+'/../results/second-round/test.csv.gz','rt')):
    if r['pieces played']==sys.argv[1]:
        for d,n in zip(D,N): d.setdefault((int(r['seed']),int(r['race']),int(r['position'])),[]).append([float(r[n]),float(r['playouts half 1']),float(r['playouts half 2'])])
K=sorted(D[0]); assert all(d.keys()==D[0].keys() for d in D)
R={r:i for i,r in enumerate(dict.fromkeys(k[:2] for k in K))}; n=len(R); Z=np.zeros((n,5,9)); C=np.zeros((n,5)); H=np.zeros(5)
for k in K:
    A=[np.array(d[k]) for d in D]; i=R[k[:2]]; y=A[0][:,1:].mean(1); p=A[0][:,0].argmax()
    for j,v in enumerate(A):
        assert (v[:,1:]==A[0][:,1:]).all(); g,a,b=(v[1:]-v[0]).T; z=(a+b)/2
        Z[i,j,:7]+=[len(g),g.sum(),z.sum(),(g*g).sum(),(g*z).sum(),(z*z).sum(),(a*b).sum()]; q=v[:,0].argmax(); C[i,j]+=y[q]-y[p]; H[j]+=q!=p
P=np.zeros(n)
for k in K: P[R[k[:2]]]+=1
w=np.random.default_rng(1).multinomial(n,[1/n]*n,4000); e=missed(Z.sum(0)); B=missed(np.einsum('br,rjk->bjk',w,Z)); f=100*(1-e/e[0]); F=100*(1-B/B[:,:1]); c=C.sum(0)/P.sum(); G=(w@C)/(w@P)[:,None]
print(len(K),'positions',n,'races',int(Z[:,0,0].sum()),'rivals; N1 error variance %.0f (%.1f points)'%(e[0],e[0]**.5))
L=[(N[j],np.eye(5)[j]) for j in range(1,5)]+[('new mean',np.array([0,.5,.5,0,0])),('old mean',np.array([0,0,0,.5,.5])),('new less old',np.array([0,.5,.5,-.5,-.5]))]
for m,v in L: print(f'{m:13} falls {f@v:+.2f}% +- {(F@v).std():.2f}   changed {100*(H@v)/len(K):.1f}%  worth {c@v:+.2f} +- {(G@v).std():.2f}')
