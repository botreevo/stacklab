"""tencountread.py DIR OLD NEW...: gate 1 of PLAN.md, "How I'd teach route 2". DIR has NAME-Nv.csv and NAME-Nc.csv from `tentime edges` (with VALUES=1 and without). Error after the search among good landings, and tens lost by the choices. A chance of -1 marks a landing that wasn't counted (four Tetrises to make); it counts as 0"""
import sys,numpy as np
d,old,*new=sys.argv[1:];per=8000*.01374/12.25;r=np.random.default_rng(1);N=(9,10,11,12)
def values(name,n,col):
    a=np.loadtxt(f'{d}/{name}-{n}v.csv',delimiter=',');out={}
    for k in np.unique(a[:,0]):
        x=a[a[:,0]==k]
        if len(x)<2:continue
        e=x[:,3]/x[:,3].mean();v=x[:,col]/max(x[:,col].mean(),1e-12);out[k]=x[:,3].max()/x[0,2]*((v-e)**2).sum()
    return out
for col,what in((5,'after the search'),(4,"the network's own")):
    O={n:values(old,n,col) for n in N};R=[]
    for w in new:
        W={n:values(w,n,col) for n in N};R.append(W);print(f'{what}, {w}: '+' '.join(f'{n}: {sum(W[n].values())/sum(O[n].values()):.3f}' for n in N)+f'  all {sum(sum(W[n].values()) for n in N)/sum(sum(O[n].values()) for n in N):.3f}')
    o=[np.array([O[n][k] for k in O[n]]) for n in N];m=[np.mean([[W[n][k] for k in O[n]] for W in R],0) for n in N]
    b=[]
    for _ in range(20000):
        i=[r.integers(0,len(x),len(x)) for x in o];b.append(sum(x[j].sum() for x,j in zip(m,i))/sum(x[j].sum() for x,j in zip(o,i)))
    print(f'  mean of the seeds: {sum(x.sum() for x in m)/sum(x.sum() for x in o):.3f} (95% {np.percentile(b,2.5):.3f}-{np.percentile(b,97.5):.3f}), {sum(map(len,o))} positions')
tot=np.zeros(2)
for n in N:
    c={w:np.maximum(np.loadtxt(f'{d}/{w}-{n}c.csv',delimiter=','),0) for w in [old]+new};a=c[old];w=1/a[:,2]*(100/56 if n==12 else 1)
    lost={k:100*((x[:,3]-x[:,5])*w).sum()/per for k,x in c.items()};g=(np.mean([c[k][:,5] for k in new],0)-a[:,5])*w
    print(f'{n} to come: tens lost, %: '+' '.join(f'{k} {v:.3f}' for k,v in lost.items())+f'; gain {100*g.sum()/per:+.3f} +- {100*(g*g).sum()**.5/per:.3f}');tot+=[g.sum(),(g*g).sum()]
print(f'all: gain {100*tot[0]/per:+.3f} +- {100*tot[1]**.5/per:.3f}% of the tens (one standard error)')
