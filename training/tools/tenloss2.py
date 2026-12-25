"""A second reading of tools/tenloss.py's positions, thought of after the first was seen: python3 tools/tenloss2.py WORK/p [OUT.csv]
The planned low figure picks by the noisy judge alone, the planned high one takes the errors of poor landings for those of good ones. Here:
  low: picks by the player's own values and the judge together, each weighed by its error; judged on groups of playouts that had no say, by 1 to 5 groups of 8 (the last from the sixth).
  high: errors sized by how far a landing's value is below today's choice, from products of separate groups. Perfect choices with normal errors of that size.
% of all perfect tens, a stretch's loss a move times its moves. Errors: files resampled."""
import csv,sys,itertools
from multiprocessing import Pool
import numpy as np
argv=sys.argv;sys.argv=[argv[0],argv[1]]
src=open(__file__.replace('tenloss2','tenloss')).read().split('for S in P.values():\n    for p in S:\n        if p[\'k\']>1:p[\'z\']')[0];exec(src)
BINS=[(0,.03),(.03,.1),(.1,.25),(.25,9)];N=200
def prep(S,which):
    J=[p for p in S if p['k']>1];c=pooled(J,which,lambda p:p['S'].mean(1))
    for p in J:
        v=which(p);p['m']=1+c*(v-v[p['pick']]);gap=1-p['m'];p['bin']=np.digitize(np.maximum(gap,0),[.03,.1,.25]);p['d']=p['S']-p['S'][p['pick']]-(p['m']-1)[:,None];p['dF']=p['F']-p['F'][p['pick']]-(p['m']-1)[:,None]
def tau(S,q='d',cut=slice(None)): # sd of (rival less today's) about its value, a bin
    n=np.zeros(4);d=np.zeros(4)
    for p in S:
        if p['k']<2:continue
        r=p[q][:,cut];g=r.shape[1];t=r.sum(1);x=(t*t-(r*r).sum(1))/(g*(g-1));w=p['s']/p['take']
        for j in range(p['k']):
            if j!=p['pick']:n[p['bin'][j]]+=w*x[j];d[p['bin'][j]]+=w
    return n/np.maximum(d,1e-9)
def low(S,g,T,full=False):
    C=list(itertools.combinations(range(6),g));T=np.maximum(T,0)
    def f(p):
        t=0;G_=center(p['S'])
        for c in C:
            c=list(c);o=[h for h in range(6) if h not in c];r=p['d'][:,c]
            # noise by the position: variance between groups of the picking groups only, pooled over landings; one group: the stretch's
            s2=((r-r.mean(1,keepdims=True))**2).sum()/((g-1)*(p['k']-1)) if g>1 else p['s2']
            w=T[p['bin']]/(T[p['bin']]+s2/g+1e-12);e=p['m']+w*r.mean(1);e[p['pick']]=1;j=int(np.argmax(e))
            y=p['F'] if full else p['S'][:,o];t+=y[j].mean()-y[p['pick']].mean()
        return t/len(C)
    return share(S,f)
def high(S,T,over=0):
    sd=np.maximum(T,0)**.5
    def f(p):
        t=p['m']+sd[p['bin']]*p['z'][:,:p['k']];t[:,p['pick']]=1;x=t.max(1)-1;return (x*(x>over)).mean()
    return share(S,f)
def again(S,files):
    by={};[by.setdefault(p['file'],[]).append(p) for p in S];return [p for i in files for p in by.get(i,[])]
WAYS=(("today's",value),('three ahead unpruned',lambda p:(lambda a:a/a[p['pick']])(np.where(p['five']>0,p['five'],p['full']*np.median((p['five']/p['full'])[p['five']>0])))))
def job(x):
    global rng
    i,a=x;S=P[a];rng=np.random.default_rng([i,a]);prep(S,WAYS[i][1]);J=[p for p in S if p['k']>1]
    w=sum(((p['d']-p['d'].mean(1,keepdims=True))**2).sum()/5/(p['k']-1) for p in J)/len(J)
    for p in S:p['half']=p['file']%2;p['s2']=w;p['z']=rng.standard_normal((200,10))
    T_=[tau([p for p in S if p['half']!=h]) for h in(0,1)] # the weights' error sizes come from the other files' positions
    def one(S):
        o={};n=sum(p['v']/p['take'] for p in S)
        for g in(1,2,3,4,5,'F'):
            k='low, 5 groups by full' if g=='F' else f'low, {g} groups';t=0
            for h in(0,1):U=[p for p in S if p['half']==h];t+=low(U,5 if g=='F' else g,T_[h],g=='F')*sum(p['v']/p['take'] for p in U)
            o[k]=t/n
        T=tau(S);o['high']=high(S,T);o['high by full']=high(S,tau(S,'dF'));o.update({f'high, moves over {c:g}%':high(S,T,c/100) for c in(1,2,5,10)})
        for b,t in enumerate(T):o[f'error {BINS[b][0]:g} to {BINS[b][1]:g} below']=100*np.sign(t)*abs(t)**.5
        return o
    r=one(S);F=sorted(Files[a]);B=[one(again(S,rng.choice(F,len(F)))) for _ in range(N if len(argv)>2 else 20)]
    return {k:(r[k],np.std([b[k] for b in B])) for k in r}
jobs=[(i,a) for i in(0,1) for a in P];rows=[['values','stretch','figure','value','error']]
with Pool(4) as pool:R=dict(zip(jobs,pool.map(job,jobs,1)))
for i in(0,1):
    for a in P:
        for k,(v,e) in R[i,a].items():m=1 if k.startswith('error') else A[a][1];rows.append([WAYS[i][0],A[a][0],k,'%.2f'%(m*v),'%.2f'%(m*e)])
    for k in R[i,a]:
        if not k.startswith('error'):rows.append([WAYS[i][0],'all',k,'%.2f'%sum(A[a][1]*R[i,a][k][0] for a in P),'%.2f'%sum((A[a][1]*R[i,a][k][1])**2 for a in P)**.5])
for r in rows:print(' | '.join(r))
if len(argv)>2:csv.writer(open(argv[2],'w'),lineterminator='\n').writerows(rows)
