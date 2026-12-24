# by pieces left: chosen on odd races, judged on even
import sys, numpy as np, itertools
W=sys.argv[1]+'/'; N=[int(x) for x in open(W+'counts').read().split()]
NAMES='.00028,80% .00028,90% .00028,95% .00028,98% .0001,95% .0001,98% .00003,98% .0006,95% .0006,80% .0005,80% .0004,80%'.split(); S=len(NAMES)
R,L,H,G,T=[],[],[],[],[]
for i in range(120):
    v={tuple(x[:2]):np.array(x[4:],float).reshape(int(x[3]),2,1024)[:,1].mean(1) for x in (l.split() for l in open(f'{W}p{i}.v3'))}
    for x in (l.split() for l in open(f'{W}p{i}.look2')):
        if x[0]!='C': continue
        pick=np.array(x[7::2],int); m=v.get((x[1],x[2])); R.append(int(x[1])); L.append(int(x[2])); H.append(int(x[3])); T.append([float(y)/1e3 for y in x[8::2]]); G.append(np.zeros(S) if m is None else m[pick]-m[0])
R,L,H,G,T=map(np.array,(R,L,H,G,T)); K=np.where(H>1,0,np.where(H==0,1,2)); w=np.array([N[k]/2048/(K==k).sum() for k in range(3)])[K] # each position's weight, a race
q=np.minimum((340-L)//85,3); odd=R%2==1
def err(x,r): _,i=np.unique(r,return_inverse=True); return np.sqrt((np.bincount(i,x)**2).sum())
print('gain by quarter of the race, Tetrises a race, and time, ms a race')
for name,on in (('hole',H>0),('none',H==0)):
    for s in (range(1,8) if name=='hole' else (1,2,4,8,9,10)):
        print(f'{name:5}{NAMES[s]:11}',*(f'{(G[m,s]*w[m]).sum()/1200:+.4f}±{err(G[m,s]*w[m]/1200,R[m]):.4f} {((T[m,s]-T[m,0])*w[m]).sum():+5.0f}' for m in (on&(q==i) for i in range(4))))
print('time of the record player by quarter', [round(float((T[(q==i)&o,0]*w[(q==i)&o]).sum())) for o in (H>0,H==0) for i in range(4)])
opt=[(a,b) for a in (0,1,2) for b in (0,10,9,8)]
def total(m,Q,ch): # per-position gain and time under choices ch[quarter]=(hole setting, other)
    s=np.array([[c[0],c[1]] for c in ch])[Q,(H==0).astype(int)]; i=np.arange(len(R)); return G[i,s]*w/1200*2*m, (T[i,s]*w*2*m).sum(), 
base=(T[:,0]*w*2*odd).sum()
best={}
for name,Q,n in (('whole',np.zeros(len(R),int),1),('quarters',q,4)):
    tab=np.zeros((n,len(opt),2))
    for a in range(n):
        for j,c in enumerate(opt):
            s=np.where(H>0,c[0],c[1]); i=np.arange(len(R)); m=odd&(Q==a); tab[a,j]=(G[i,s]*w/1200*2)[m].sum(),(T[i,s]*w*2)[m].sum()
    top=max((sum(tab[a,j,0] for a,j in enumerate(js)),js) for js in itertools.product(range(len(opt)),repeat=n) if sum(tab[a,j,1] for a,j in enumerate(js))<=base)
    ch=[opt[j] for j in top[1]]; g,t=total(~odd,Q,ch); best[name]=g; print(name,[(NAMES[a],NAMES[b]) for a,b in ch],f'odd {top[0]:+.4f}, even {g.sum():+.4f} ± {err(g,R):.4f}, time on even {t/(T[:,0]*w*2*~odd).sum():.3f}')
d=best['quarters']-best['whole']; print(f'quarters less whole, even races: {d.sum():+.4f} ± {err(d,R):.4f}')
