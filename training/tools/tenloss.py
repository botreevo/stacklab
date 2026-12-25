"""What each move of today's best perfect-ten player loses: python3 tools/tenloss.py WORK/p [OUT]     PLAN.md, "What a move costs the perfect-ten player". Files by tools/tenloss.sh. OUT: a directory for stretches.csv and looks.csv. Read beside it: tools/tenloss2.py.
Everything is a share of a board's chance, weighted by chance, so a stretch's loss a move is the share of all perfect tens lost there a move. Errors: 400 resamplings of the files, 1,000 games each."""
import csv,glob,re,sys
import numpy as np
A={76:('76 to 100',25),51:('51 to 75',25),31:('31 to 50',20),16:('16 to 30',15),12:('12 to 15',4)};G=6;rng=np.random.default_rng(1)
P={a:[] for a in A};Files={a:set() for a in A}
for f in sorted(glob.glob(sys.argv[1]+'/*-*.csv')):
    a,i=map(int,re.findall(r'(\d+)-(\d+)\.csv',f)[0]);L=open(f).read().split('\n');assert L[-2].startswith('all,'),f;Files[a].add(i)
    for l in L[:-2]:
        x=l.split(',');k=int(x[7]);p=dict(file=i,left=int(x[2]),take=float(x[3]),v=float(x[4]),any=int(x[5]),k=k,secs=float(x[8]))
        if k>1:
            y=np.array(x[9:],float).reshape(k,-1);p.update(pick=int(np.argmax(y[:,0])),rank=y[:,1].astype(int),net=y[:,2],one=y[:,3],full=y[:,4],three=y[:,5],five=y[:,6],g=y[:,7:].reshape(k,-1,3));p['s']=p['one'][p['pick']]*12.25/1e5;p['g']=p['g']/p['s']
        P[a].append(p)
P={a:S for a,S in P.items() if S}
def center(h):h=h-h.mean(0);return h-h.mean(1,keepdims=True)
for a,S in P.items(): # the luck out: a slope for each half of the way, and the network's level put right for the full judge
    J=[p for p in S if p['k']>1]
    for q,(u,w) in enumerate(((0,G),(G,None))):
        D=np.vstack([center(p['g'][:,u:w]).reshape(-1,3) for p in J]);b=np.linalg.lstsq(D[:,1:],D[:,0],rcond=None)[0]
        for p in J:p['SF'[q]]=p['g'][:,u:w,0]-p['g'][:,u:w,1:]@b
        df=sum((p['k']-1)*(p['SF'[q]].shape[1]-1) for p in J);A[a]+=(b,(((D[:,0]-D[:,1:]@b)**2).sum()/df)**.5)
    x=np.array([p['left'] for p in J],float);w=np.array([p['s']/p['take'] for p in J])
    for q in 'SF': # the level as a straight line in the pieces to come
        y=np.array([p[q].mean() for p in J]);X=np.c_[np.ones(len(x)),x-x.mean()];c=np.linalg.solve(X.T@(w[:,None]*X),X.T@(w*y))
        for p,m in zip(J,X@c):p[q]=p[q]/m
        A[a]+=(c[0],)
rel=lambda v,p:v/v[p['pick']]
def value(p):v=p['one'].copy();return v/v[p['pick']] if p['three'][p['pick']]<=0 else np.where(p['three']>0,p['three']/p['three'][p['pick']],v/v[p['pick']])
def share(S,f): # % of all tens a move
    n=sum(f(p)*p['s']/p['take'] for p in S if p['k']>1);return 100*n/sum(p['v']/p['take'] for p in S) if S else 0
def pooled(S,x,y,cross=None): # slope of y on x between a position's landings
    n=d=0
    for p in S:
        if p['k']<2:continue
        u,v=x(p),y(p);u=u-u.mean();v=v-v.mean();w=p['s']/p['take'];n+=w*(u@v);d+=w*(u@u)
    return n/d
def products(S,q,base): # variance of a landing's true value about base, from separate groups, so without their noise
    n=d=0
    for p in S:
        if p['k']<2:continue
        r=p[q]-p[q].mean(0)-(base(p)-base(p).mean())[:,None];g=r.shape[1];t=r.sum(1);w=p['s']/p['take'];n+=w*((t@t)-(r*r).sum())/(g*(g-1));d+=w*(p['k']-1)
    return n/d
def stats(S):
    o={};Q=lambda p,h:p['S'][:,h].mean(1);H=((0,2,4),(1,3,5))
    o['slope']=pooled(S,lambda p:p['S'].mean(1),lambda p:p['F'].mean(1))
    o['low_full']=share(S,lambda p:(lambda m,j:m[j]-m[p['pick']])(p['F'].mean(1),int(np.argmax(p['S'].mean(1)))))
    def half(p):return np.mean([(lambda m,j:m[j]-m[p['pick']])(Q(p,H[1-h]),int(np.argmax(Q(p,H[h])))) for h in(0,1)])
    o['short_half']=share(S,half);o['low_short']=o['short_half']*o['slope'];o['changed']=100*np.mean([p['k']>1 and np.argmax(p['S'].mean(1))!=p['pick'] for p in S])
    o['value_slope']=pooled(S,value,lambda p:p['F'].mean(1));b=o['value_slope'];o['value_slope_short']=pooled(S,value,lambda p:p['S'].mean(1))
    for q in 'FS':
        c=b if q=='F' else o['value_slope_short'];v=products(S,q,lambda p:c*value(p));o['error_'+q]=100*np.sign(v)*abs(v)**.5
        s=max(v,0)**.5;o['high_'+q]=share(S,lambda p:(lambda t:(t.max(1)-t[:,p['pick']]).mean())((1+c*(value(p)-1))+s*p['z'][:,:p['k']]))
    for n,f in(('network',lambda p:p['net']),('two ahead',lambda p:p['one']),('two ahead, unpruned',lambda p:p['full']),('three ahead, unpruned',lambda p:p['five'])):
        o['gain '+n]=share(S,lambda p:(lambda m,j:m[j]-m[p['pick']])(p['S'].mean(1),int(np.argmax(f(p)))));o['full '+n]=share(S,lambda p:(lambda m,j:m[j]-m[p['pick']])(p['F'].mean(1),int(np.argmax(f(p)))))
    def outside(p):
        t=0
        for h in(0,1):
            j=int(np.argmax(Q(p,H[h])))
            if p['three'][j]<=0:m=Q(p,H[1-h]);t+=(m[j]-m[p['pick']])/2
        return t
    o['outside five']=share(S,outside)
    for c in(0,.01,.02,.05,.1):
        def big(p):
            t=0
            for h in(0,1):
                m=Q(p,H[h]);j=int(np.argmax(m))
                if m[j]-m[p['pick']]>c:n=Q(p,H[1-h]);t+=(n[j]-n[p['pick']])/2
            return t
        o[f'over {100*c:g}%']=share(S,big);o[f'moves over {100*c:g}%']=100*sum(np.mean([(lambda m:m.max()-m[p['pick']]>c)(Q(p,h)) for h in H])*p['s']/p['take'] for p in S if p['k']>1)/sum(p['v']/p['take'] for p in S)
    far=lambda p:p['any'] and p['k']>1
    o['any, all']=share([p for p in S if p['any']],half);near=lambda p:p['full']>=p['full'].max()*np.exp(-.3)
    def kept(p):
        t=0;ok=near(p);ok[p['pick']]=True
        for h in(0,1):m=np.where(ok,Q(p,H[h]),-9);j=int(np.argmax(m));n=Q(p,H[1-h]);t+=(n[j]-n[p['pick']])/2
        return t
    o['any, within 30%']=share([p for p in S if p['any']],kept)
    return o
def looks(S): # what's left of the error after each look, among the landings that all of them valued
    T=[dict(p,**{}) for p in S if p['k']>1 and ((p['three']>0)&(p['five']>0)).sum()>1];U=[]
    for p in T:
        i=np.where((p['three']>0)&(p['five']>0))[0];q={n:p[n][i] for n in('net','one','full','three','five','S','F')};q.update(k=len(i),s=p['s'],take=p['take'],pick=int(np.where(i==p['pick'])[0][0]));U.append(q)
    r={}
    for n in('net','one','full','three','five'):
        f=lambda p:p[n]/p[n].mean();r[n]=[len(U)]
        for q in 'SF':c=pooled(U,f,lambda p:p[q].mean(1));v=products(U,q,lambda p:c*f(p));r[n]+=[c,100*np.sign(v)*abs(v)**.5]
    return r
for S in P.values():
    for p in S:
        if p['k']>1:p['z']=rng.standard_normal((400,10))
R={a:stats(S) for a,S in P.items() if S};B={a:[] for a in R}
def again(S,files):
    by={};[by.setdefault(p['file'],[]).append(p) for p in S];return [p for i in files for p in by.get(i,[])]
N=int(400 if len(sys.argv)>2 else 40)
for t in range(N):
    for a in R:F=sorted(Files[a]);B[a].append(stats(again(P[a],rng.choice(F,len(F)))))
se=lambda a,k:np.std([b[k] for b in B[a]])
total=lambda k:(sum(A[a][1]*R[a][k] for a in R),np.std([sum(A[a][1]*B[a][t][k] for a in R) for t in range(N)]))
for a in R:print(A[a][0],len(P[a]),'positions, luck slopes',*[np.round(x,2) for x in A[a][2:]],'secs %.1f'%np.mean([p['secs'] for p in P[a]]))
keys=list(next(iter(R.values())))
rows=[['figure',*[A[a][0] for a in R],'all moves']]
for k in keys:
    T='%.2f +- %.2f'%total(k) if k not in('slope','value_slope','value_slope_short','changed','error_F','error_S') and not k.startswith('moves') else '';rows.append([k,*['%.3f +- %.3f'%(R[a][k],se(a,k)) for a in R],T])
for r in rows:print(' | '.join(r))
L=[['look','stretch','positions','slope of short','error % by short','slope of full','error % by full']]
for a in [*R,'all']:
    for n,v in looks(P[a] if a!='all' else [p for S in P.values() for p in S]).items():L.append([n,A[a][0] if a!='all' else 'all',v[0],*['%.3f'%x for x in v[1:]]])
for r in L:print(*r,sep=' | ')
if len(sys.argv)>2:
    for n,t in(('stretches',rows),('looks',L)):csv.writer(open(f'{sys.argv[2]}/{n}.csv','w'),lineterminator='\n').writerows(t)
