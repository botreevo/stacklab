"""python3 tools/tenneargames.py OUT.csv DIR [DIR...]     the games of tools/tenneargames.sh, read once when all 80 parts of the three players are in. % perfect tens, luck of the pieces out, paired by deal"""
import csv,glob,re,sys
import numpy as np
G={}
for d in sys.argv[2:]:
    for f in glob.glob(f'{d}/*-*.csv'):
        m=re.search(r'/(today|playouts|rival)-(\d+)\.csv$',f)
        if not m:continue
        L=open(f).read().split('\n')[1:-1];assert len(L)==500,f
        for l in L:
            x=l.split(',');k=(m[1],int(x[0]));v=(1225*float(x[3]),1225*float(x[5]));assert G.setdefault(k,v)==v,k
N={p:sorted(g for q,g in G if q==p) for p in('today','playouts','rival')};want=list(range(57000000,57040000))
for p in N:
    if N[p]!=want:sys.exit(f'{p}: {len(N[p])} of 40000 games. Nothing is read before all are in')
A={p:np.array([G[p,g] for g in want]) for p in N};w=csv.writer(open(sys.argv[1],'w'),lineterminator='\n');w.writerow('what,percent,se,with_luck,with_luck_se,ten_largest_share_of_variance'.split(','))
def row(what,a):
    x,y=a[:,0]-a[:,1],a[:,0];v=np.sort((x-x.mean())**2);r=[what,*['%.4f'%z for z in(x.mean(),x.std()/len(x)**.5,y.mean(),y.std()/len(y)**.5)],'%.0f'%(100*v[-10:].sum()/v.sum())];w.writerow(r);print(*r,sep=' | ')
for p in A:row(p,A[p])
for p,q in(('playouts','today'),('rival','today'),('playouts','rival')):
    row(f'{p} less {q}',A[p]-A[q])
    for k in range(4):row(f'{p} less {q}, quarter {k+1}',(A[p]-A[q])[10000*k:10000*(k+1)])
