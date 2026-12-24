"""Can the recipe's pruner step be cut, or dropped? python3 tools/pruner_step.py, from training/. Paired by race against base, error from race luck.
Rules fixed in PLAN.md, "Can the recipe's pruner step be cut, or dropped?"."""
import csv,gzip,sys
sys.path.insert(0,'tools');from luck import less,stat
def load(f):
    G={}
    for r in csv.DictReader(gzip.open(f'results/tetris-full/pruner-step-{f}.csv.gz','rt')):G.setdefault(r['side'],{})[int(r['block']),int(r['race'])]=r
    K=sorted(next(iter(G.values())));assert all(sorted(g)==K for g in G.values())
    c=lambda g,n:[float(G[g][k][n]) for k in K]
    P={g:c(g,'tetrises') for g in G};U={g:less(P[g],c(g,'luck'))[0] for g in G};return G,K,c,P,U
def diff(X,a,b):return tuple(stat([x-y for x,y in zip(X[a],X[b])]))
G,K,c,P,U=load('races');n=len(K);assert n==8192
print('player,tetrises,% of 34,less base,error,low,high,plain,error,rate,topped,nes % of max,luck')
for g in G:
    m,e=diff(U,g,'base');p,q=diff(P,g,'base')
    print(g,'%.2f'%stat(U[g])[0],'%.1f'%(stat(U[g])[0]/.34),*('%+.3f,%.3f,%+.3f,%+.3f,%+.2f,%.2f'%(m,e,m-1.96*e,m+1.96*e,p,q)).split(','),'%.1f%%'%(400*sum(P[g])/sum(c(g,'lines'))),'%.1f%%'%(100*sum(c(g,'topped'))/n),'%.1f'%(stat(c(g,'nes'))[0]/408),'%+.0f'%stat(c(g,'luck'))[0],sep=',')
rules={'fit-25':lambda m,e:m>-2*e and m-1.96*e>-.04,'fit-10':lambda m,e:m>-2*e and m-1.96*e>-.04,'labels-900':lambda m,e:m>2*e,'borrowed-table':lambda m,e:m>2*e}
for g in G:
    if g!='base':
        m,e=diff(U,g,'base');print(g,'passes' if rules.get(g,lambda m,e:m>-.05 and m-1.96*e>-.075)(m,e) else 'fails')
G,K,c,P,U=load('choosing');print('choosing: 1 reply less 2, %+.3f ± %.3f'%diff(U,*G))
