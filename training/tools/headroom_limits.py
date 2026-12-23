"""A hard upper limit and a free-form estimate of what perfect choices would add, in % of the maximum, for the stored study of
src/headroom.c (results/headroom-*.csv). As the limit and the perfect column of tools/endings.py. Run in training/."""
import csv,numpy as np
def run(f,moves,name):
    R=list(csv.DictReader(open(f)));P={};
    for r in R:P.setdefault((r['file'],r['race'],r['left']),[]).append(r)
    K=list(P);ids={k:i for i,k in enumerate(dict.fromkeys(k[:2] for k in K))};race=np.array([ids[k[:2]] for k in K]);PC=moves*100/40800
    left=np.array([int(k[2]) for k in K]);rng=np.random.default_rng(1);N=len(K)
    g=np.digitize(left,[60,200]) if moves==340 else np.digitize(left,[10,20,40])
    grid=np.concatenate([-np.geomspace(1500,.3,70),[0],np.geomspace(.3,400,50)])
    for t in(3,10,30,100):
        pos=[];M=[];S=[]
        for n,k in enumerate(K):
            for r in P[k]:
                if r['search_gap']!='':pos.append(n);M.append((float(r[f'even_playouts_{t}'])+float(r[f'odd_playouts_{t}']))/2);S.append(float(r[f'se_{t}']))
        pos,M,S=map(np.array,(pos,M,S));S=np.maximum(S,.05)
        def top(e):
            m=np.zeros((N,e.shape[1]));np.maximum.at(m,pos,e);return m.mean(1)
        def eb(w,draws):
            d=np.zeros((len(M),draws))
            for h in set(g):
                u=np.where(g[pos]==h)[0];L=np.exp(-.5*((M[u][:,None]-grid)/S[u][:,None])**2)+1e-300;p=np.ones(len(grid))/len(grid);v=w[pos][u]+1e-9
                for _ in range(1500):r=L*p;r/=r.sum(1,keepdims=True);p=(v[:,None]*r).sum(0)/v.sum()
                r=L*p;c=(r/r.sum(1,keepdims=True)).cumsum(1);d[u]=grid[(rng.random((len(u),draws))[:,:,None]>c[:,None,:]).sum(2).clip(0,len(grid)-1)]
            return top(d)
        b=[]
        for _ in range(40):
            w=np.bincount(rng.integers(0,len(ids),len(ids)),minlength=len(ids))[race].astype(float);b.append(np.average(eb(w,8),weights=w)*PC)
        print(name,t,'pieces: hard upper limit %.2f%%, free-form %.2f%% (%.2f to %.2f)'%(top(M[:,None]).mean()*PC,eb(np.ones(N),200).mean()*PC,*np.percentile(b,[5,95])),flush=True)
run('results/headroom-last60.csv',60,'last 60');run('results/headroom-whole.csv',340,'whole')
