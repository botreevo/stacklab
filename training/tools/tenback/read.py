# idea 1's reading. read.py check: our own boards in the place of the made ones, which must come out at 1. read.py: the real thing
import numpy as np,sys,csv,glob
import os;B=os.environ['BK'].rstrip('/')+'/';CHECK=len(sys.argv)>1;rng=np.random.default_rng(3)
F=['holes','overhang','low','depth','wells','high','mean','rough','ready','changes','slab']
def load(f):
    r=list(csv.reader(open(f)));h=r[0];k=[i for i,x in enumerate(h) if x!='rows'];a=np.array([[float(x[i]) for i in k] for x in r[1:]]);return {h[i]:a[:,j] for j,i in enumerate(k)}
c=np.fromfile(B+'own.claims','<f4').reshape(-1,3);m=np.fromfile(B+'own.more','<f4').reshape(-1,2);n=c[:,0].astype(int);game=m[:,1].astype(int);val=c[:,2]-1.25*m[:,0]
tens=c[:,2][n==100].mean();print('own games: %.4f%% raw, %.4f%% luck out'%(1225*tens,1225*val[n==100].mean()))
NB=[0,10,11,12,15,18,21,26,31,41,101];CB=np.r_[-1,10.**np.arange(-8,-1.4,.5),1]
nb=lambda n:np.searchsorted(NB,n,'right')-1
cb=lambda x:np.searchsorted(CB,x,'right')-1
nn,cc=len(NB),len(CB);key=nb(n)*cc+cb(c[:,1]);cnt=np.bincount(key,minlength=nn*cc);sm=np.bincount(key,val,nn*cc);sc=np.bincount(key,c[:,1],nn*cc);mean=sm/np.maximum(cnt,1);cal=sm/np.maximum(sc,1e-30)
def expect(n,x):  # what our boards make at as many to come and that claim: the bin's made over claimed times the claim, the bin's mean where claims are under 1e-8
    k=nb(n)*cc+cb(x);return np.where(cb(x)==0,np.maximum(mean[k],0),cal[k]*x)
print('made over claimed, our own boards (rows: to come from; columns: claims from 1e-8 by half tens)')
for i in range(nn-1):
    if cnt[i*cc:(i+1)*cc].sum():print('%4d'%NB[i],' '.join('%6.2f'%cal[i*cc+j] if cnt[i*cc+j]>200 else '     .' for j in range(1,cc-1)),'  under 1e-8: %.1e'%mean[i*cc])
# --- 1a: with 10 to come
if not CHECK:
    p=load(B+'pool3000.csv');o=load(B+'own10.csv')
    for name,q in(('made',p),('ours',o)):
        ok=q['exact']>=0;print(name,'10 to come:',len(ok),'counted',ok.sum())
        for a,b in((-1,1e-6),(1e-6,1e-5),(1e-5,1e-4),(1e-4,1e-3),(1e-3,1)):
            for kind,s in(('slab',q['slab']>0),('overhang',(q['slab']==0)&(q['overhang']>0)),('rest',(q['slab']==0)&(q['overhang']==0))):
                z=ok&s&(q['claim']>a)&(q['claim']<=b)
                if z.sum():print('   claims %g to %g %-9s %5d  exact %.3g  claimed %.3g  exact over .001 in %.0f%%'%(max(a,0),b,kind,z.sum(),q['exact'][z].mean(),q['claim'][z].mean(),100*(q['exact'][z]>.001).mean()))
# --- 1b
if CHECK:
    q=load(B+'ownmatch.csv');idx=np.load(B+'ownmatch.idx.npy');z=rng.choice(len(idx),6000,replace=False);d={k:v[z] for k,v in q.items()};v=val[idx[z]];d['way']=rng.integers(0,3,6000);d['half']=rng.integers(0,2,6000);big=0
else:
    parts=[]
    for w,A in enumerate(('0','.5','1')):
        q=load(B+'grown'+A+'.csv');N=len(q['claim']);r=[]
        for f in sorted(glob.glob(B+'games'+A+'/*.csv')):
            z=np.loadtxt(f,delimiter=',',skiprows=1,usecols=(0,3,4));t=np.fromfile(f[:-3]+'trace','<f4').reshape(-1,4);ends=np.flatnonzero(t[:,0]==0);assert len(ends)==len(z);at=0
            for i,x in enumerate(ends):
                g=t[at:x];at=x+1;st=np.flatnonzero((g[:,0]>12)&((g[:,1]<1e-5)|(g[:,1]>.02)));z[i,2]=g[:st[0] if len(st) else len(g),2].sum()
            r.append(z)
        r=np.vstack(r);assert len(r)==2*N
        q['way']=np.full(N,w);q['pos']=np.arange(N);y=np.zeros(N);np.add.at(y,(r[:,0]//1000).astype(int),(r[:,1]-1.25*r[:,2])/2);q['v']=y;q['raw']=np.bincount((r[:,0]//1000).astype(int),r[:,1],N)/2;print('way',A,'raw %.3g luck out %.3g claimed %.3g largest luck %.3g'%(q['raw'].mean(),y.mean(),q['claim'].mean(),abs(r[:,2]).max()));parts.append(q)
    d={k:np.concatenate([p[k] for p in parts]) for k in parts[0]};v=d['v'];d['half']=d['pos'].astype(int)%2
e=expect(d['to_come'].astype(int),d['claim'])
def show(s,name):
    if s.sum()<2:print('  %-58s %5d'%(name,s.sum()));return
    a,b=v[s],e[s];R=a.sum()/max(b.sum(),1e-12);err=np.sqrt(len(a))*(a-b).std(ddof=1);z=(a.sum()-1.25*b.sum())/(np.sqrt(len(a))*(a-1.25*b).std(ddof=1));print('  %-58s %5d  made %.3g ours %.3g  %6.2f times  over ours by %5.1f, over 1.25 by %5.1f errors%s'%(name,len(a),a.mean(),b.mean(),R,(a.sum()-b.sum())/err,z,'  UNDERVALUED' if len(a)>=300 and R>1.25 and (a.sum()-b.sum())/err>3 else ''));return R
find,count=d['half']==0,d['half']==1;every=np.ones(len(v),bool)
for w in range(3):show(d['way']==w,'way %s'%('0','.5','1')[w])
for a,b in((12,15),(15,21),(21,31),(31,41)):show((d['to_come']>=a)&(d['to_come']<b),'%d to %d to come'%(a,b-1))
def gain(s):
    a=v[s]-e[s];return a.sum()**2/(len(a)*a.var()+1e-30)
kinds=[]
def grow(s,rule,depth):  # s: a mask over all; found on `find`
    best=None
    if depth:
        base=gain(s&find)
        for f in F:
            for t in np.unique(np.quantile(d[f][s&find],np.arange(.1,1,.1))):
                l=s&(d[f]<=t);r=s&~l
                if min((l&find).sum(),(r&find).sum())<300:continue
                g=gain(l&find)+gain(r&find)-base
                if best is None or g>best[0]:best=(g,f,t,l,r)
    if best is None or best[0]<9:kinds.append((s,rule));return
    g,f,t,l,r=best;grow(l,rule+[(f,'<=',t)],depth-1);grow(r,rule+[(f,'>',t)],depth-1)
grow(every,[],3);print('the tree: found on one half')
for s,r in kinds:
    name=' '.join('%s%s%g'%x for x in r) or 'all';show(s&find,name+' [finding]');show(s&count,name+' [counted]')
own=[(d['slab']>0,'ready Tetris over a hollow'),((d['overhang']>0),'overhang'),((d['overhang']>0)&(d['slab']==0),'overhang, no such Tetris'),((d['slab']==0)&(d['overhang']==0),'neither')]
print('kinds of their own (counting half, then all)')
for s,name in own:show(s&count,name);show(s,name+' [all]')
if CHECK:sys.exit()
# --- 2 and 3 for every kind that passes on the counting half
o=load(B+'ownnext.csv');bd=o['board'].astype(int);live=((n>=11)&(c[:,1]>0)).sum()/40000.;nx=load(B+'ownnext.csv')
def rules(q,r):
    s=np.ones(len(q['board']),bool)
    for f,op,t in r:s&=(q[f]<=t) if op=='<=' else (q[f]>t)
    return s
tests=[(s,' '.join('%s%s%g'%x for x in r) or 'all',rules(o,r)) for s,r in kinds]+[(own[0][0],own[0][1],o['slab']>0),(own[1][0],own[1][1],o['overhang']>0)]
print('2 and 3')
for s,name,there in tests:
    q=s&count;a,b=v[q],e[q]
    if len(a)<300:continue
    fac=a.sum()/max(b.sum(),1e-12);t=there&(o['ratio']<1);has=np.unique(bd[there]);lift=np.maximum(o['ratio']*fac-1,0)*t*o['best']*1.;top=np.zeros(40000);np.maximum.at(top,bd,lift);to=np.zeros(40000);to[bd]=o['to_come'];bc=np.zeros(40000);bc[bd]=o['best'];kk=nb(np.maximum(to,10).astype(int))*cc+cb(bc);k2=np.clip(cal[kk],0,5);worth=(top*k2).mean()*live/(tens)
    med=[];
    for h in np.unique(d['to_come'][q]).astype(int):
        w=q&(d['to_come']==h);x=c[:,1][n==h];med.append((w.sum(),v[w].sum(),expect(np.array([h]),np.array([np.median(x)]))[0]*w.sum(),expect(np.array([h]),np.array([np.median(x[x>1e-6])]))[0]*w.sum(),val[n==h].mean()*w.sum()))
    g=np.array(med).sum(0);print('  %-50s factor %.2f; reachable from %.2f%% of our boards, middle ratio %.3f; putting it right: %.2f%% of the tens; makes %.3g, our middle board %.3g, middle live one %.3g, average one %.3g'%(name,fac,2.5e-3*len(has),np.median(o['ratio'][there]) if there.any() else 0,100*worth,g[1]/g[0],g[2]/g[0],g[3]/g[0],g[4]/g[0]))
