# Fit the adaptive search (src/adaptive.h) on positions from src/searchrecord.c, and replay stopping rules on them.
# usage: adaptive.py records.csv [...]; writes adaptive.txt. Games are split into fitting and testing halves.
import numpy as np,sys,csv,os
PASS,EVAL=map(float,os.environ.get('COST','8.53,1.58').split(',')) # us for a pruner pass, with the first look at its board, and for a value
def load(fs):
    P=[]
    for k,f in enumerate(fs):
        a=np.genfromtxt(f,delimiter=',',invalid_raise=False);a=a[~np.isnan(a[:,8])];s=np.r_[np.flatnonzero(a[:,5]==0),len(a)]
        for i,j in zip(s[:-2],s[1:-1]):P.append((k*100000+a[i,0],a[i:j]))
    return P
P=load(sys.argv[1:]);N=len(P);C=max(len(p[1]) for p in P)
game=np.array([p[0] for p in P]).astype(int);left=np.array([p[1][0,1] for p in P]);height=np.array([p[1][0,2] for p in P]);n=np.array([len(p[1]) for p in P])
def col(c,fill):
    x=np.full((N,C),fill,float)
    for i,p in enumerate(P):x[i,:n[i]]=p[1][:,c]
    return x
v=np.stack([col(7,np.nan),col(8,np.nan),col(11,np.nan)]);ref=col(14,np.nan)
cost=np.stack([PASS*col(10,0)+EVAL*col(9,0),PASS*col(13,0)+EVAL*col(12,0)]);ROOT=59.7
have=~np.isnan(v[0]);full=~np.isnan(v[2]);best=np.nanmax(ref,1)
fit=game%2==0;test=~fit
if __name__=='__main__':print(N,'positions',len(set(game)),'games; mean cost per candidate one ahead %.0f us, two ahead %.0f us'%(cost[0][have].mean(),cost[1][full].mean()))
# --- the model: how far a deeper look moves a candidate, relative to the position's other candidates
hb=np.digitize(height,[4,8,11]);lb=np.digitize(left,[12,60]);G=hb*3+lb
def residual(d):
    x=v[d+1]-v[d];x[~full]=np.nan
    top=np.argsort(-np.where(full,v[d],-1e9),1)[:,:6] # what matters is candidates near the top
    m=np.zeros_like(full);np.put_along_axis(m,top,True,1);m&=full;x=np.where(m,x,np.nan)
    return x
shift=np.zeros((2,12));sig=np.zeros((2,12));Z=[]
for d in range(2):
    x=residual(d);z=[]
    for g in range(12):
        s=fit&(G==g);y=x[s];
        if s.sum()<30:s=fit&(lb==g%3);y=x[s]
        shift[d,g]=np.nanmean(y);c=y-np.nanmean(y,1,keepdims=True);sig[d,g]=np.sqrt(np.nanmean(c**2)*6/5);z.append((c/sig[d,g])[~np.isnan(c)])
    Z.append(np.sort(np.concatenate(z)))
PRIOR=[]
for d in range(2):
    x=residual(d)[fit];x=x-shift[d][G[fit]][:,None];k=(~np.isnan(x)).sum(1);ok=k>1;m=np.nanmean(x[ok],1);w=np.nanmean((x[ok]-m[:,None])**2)*6/5
    PRIOR.append(w/max(np.mean(m**2)-w/6,1e-9))
grid=np.linspace(0,12,1201);gain=[np.array([np.maximum(z-t,0).mean() for t in grid]) for z in Z]
meanCost=[np.array([cost[d][full&(G==g)[:,None]].mean() if (G==g).any() else cost[d][full].mean() for g in range(12)]) for d in range(2)]
def finish(pick,spent):
    r=best-ref[np.arange(N),pick];r=np.where(np.isnan(r),best-np.nanmin(ref,1),r);return r,spent
def voi(price,own=True):
    dep=np.where(have&full,0,3);spent=np.full(N,ROOT);live=n>1;idx=np.arange(N)
    s=sig[:,G];mc=np.stack([m[G] for m in meanCost]);tot=np.zeros((2,N));num=np.zeros((2,N))
    def estimate():
        # each depth's shift: the fitted mean, moved towards what this position's own candidates have shown
        S=np.stack([(PRIOR[d]*shift[d][G]+tot[d])/(PRIOR[d]+num[d]) for d in range(2)]) if own else shift[:,G]
        x=np.where(dep==2,v[2],np.where(dep==1,v[1]+S[1][:,None],v[0]+(S[0]+S[1])[:,None]));return np.where(have,x,-1e9)
    for _ in range(2*C):
        if not live.any():break
        est=estimate();o=np.argsort(-est,1);L=o[:,0];second=est[idx,o[:,1]];top=est[idx,L]
        gap=top[:,None]-est;gap[idx,L]=top-second
        rate=np.zeros((N,C))
        for d in range(2):
            u=gap/s[d][:,None];rate=np.where(dep==d,s[d][:,None]*np.interp(u,grid,gain[d],right=0)/mc[d][:,None],rate)
        c=rate.argmax(1);go=live&(rate[idx,c]>price);live=go
        i=idx[go];k=c[go];d=dep[i,k];spent[i]+=cost[d,i,k];tot[d,i]+=v[d+1,i,k]-v[d,i,k];num[d,i]+=1;dep[i,k]+=1
    return finish(estimate().argmax(1),spent)
def margin(m,a):
    x=np.where(have,v[0],-1e9);A=(x>=x.max(1)[:,None]-m)&have;A&=full;alone=A.sum(1)<2
    spent=ROOT+(cost[0]*A).sum(1)*~alone;y=np.where(A,v[1],-1e9);B=A&(y>=y.max(1)[:,None]-a*m);one=(B.sum(1)<2)|alone
    spent=spent+(cost[1]*B).sum(1)*~one;z=np.where(B,v[2],-1e9)
    return finish(np.where(alone,x.argmax(1),np.where(one,y.argmax(1),z.argmax(1))),spent)
def fixed(k,deep):
    x=np.where(have,v[0],-1e9);o=np.argsort(-x,1)[:,:k];A=np.zeros_like(have);np.put_along_axis(A,o,True,1);A&=full;d=2 if deep else 1
    return finish(np.where(A,v[d],-1e9).argmax(1),ROOT+(cost[d-1]*A).sum(1))
def write(path):
    with open(path,'w') as f:
        print(2,file=f)
        for d in range(2):
            for x in (sig[d],shift[d],meanCost[d],[PRIOR[d]],np.interp(np.arange(121)/10,grid,gain[d])):print(*(f'{y:.6g}' for y in x),file=f)
if __name__=='__main__':
    write('adaptive.txt')
    if os.environ.get('REPLAY')=='0':sys.exit()
    for d in range(2):print('spread moving to depth',d+1,'by height band (rows) and pieces left <12,<60,more:',sig[d].reshape(4,3).round(0).tolist())
    print('prior weight of the fitted shift, in candidates',np.round(PRIOR,2))
    def show(name,r):
        a,s=r[0][test],r[1][test];g=game[test];k=np.unique(g,return_inverse=True)[1];t=np.bincount(k,a-a.mean());print(f'{name:22} time {s.mean():6.0f}  median {np.median(s):5.0f} p90 {np.percentile(s,90):5.0f} p99 {np.percentile(s,99):5.0f}  regret {a.mean():6.2f} +- {np.sqrt((t**2).sum())/len(a):.2f}')
        return s.mean(),a.mean()
    show('greedy',finish(np.where(have,v[0],-1e9).argmax(1),np.full(N,ROOT)))
    for k in (2,3,5,8):show(f'fixed {k} one ahead',fixed(k,0))
    for k in (2,3,5,8,12):show(f'fixed {k} two ahead',fixed(k,1))
    for a in (.25,.5):
        for m in (10,30,60,100,200,400,800):show(f'margin {m} x{a}',margin(m,a))
    for o in (True,False):
        for p in (1,.3,.1,.05,.03,.02,.01,.005,.002,.001,.0003,.0001,.00001):show(f'price {p} '+('own' if o else 'global'),voi(p,o))
