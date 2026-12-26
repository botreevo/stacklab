import csv,sys,numpy as np
K=sys.argv[1];A={};J={}
for i in range(4):
    r=list(csv.reader(open(f'{K}/all{i}.csv')));H=r[0]
    for x in r[1:]:A[int(x[0])]=x
    r=list(csv.reader(open(f'{K}/judged{i}.csv')))
    for x in r[1:]:J[int(x[0])]=[float(v) for v in x[1:]]
n=H[4::2];N=len(n);b=sorted(A);w=np.array([float(A[k][2])/max(float(A[k][3]),1e-9) for k in b]);left=np.array([int(A[k][1]) for k in b])
base=n.index('today025');v=np.array([J.get(k,[1]*N) for k in b]);ms=np.array([[float(q) for q in A[k][5::2]] for k in b])
top=v.max(1,keepdims=True);ok=top[:,0]>0
# count = chance at stake summed over boards; the gain of a game is the sum over its moves of the relative gain weighted by stake: % of chance a game = moves(89) x mean
stake=np.array([float(A[k][2]) for k in b])*ok;rel=np.where(ok[:,None],(v-v[:,[base]])/np.where(ok,top[:,0],1)[:,None],0)
per=89*100*(stake[:,None]*rel).sum(0)/stake.sum();se=89*100*np.sqrt(((stake[:,None]*(rel-(per/8900)))**2).sum(0))/stake.sum()
inv=w; m=(inv[:,None]*ms).sum(0)/inv.sum()
for i in np.argsort(m):print(f'{n[i]:12s} ms {m[i]:6.2f}  gain over today025, % of the chance a game {per[i]:6.2f} +- {se[i]:.2f}')
