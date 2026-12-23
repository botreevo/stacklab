"""The chance of ten for the player with search, from the network for the one without (PLAN.md, item 35).
kindsearch.py fit DIR      batches 0-5 to fit, 6 to choose: one factor, a line in the log odds, and the network trained on
kindsearch.py test DIR     the test on batches 7-9
DIR has draw.npz (deal, said, taken) and b0..b9 .u8 and .f32, a tenth of the drawn deals each, in order"""
import sys,os,subprocess,json
import numpy as np
from kind import *
START='models/hundred/kind-ten.net'
def load(d,ks):
    w=np.load(d+'/draw.npz');n=len(w['deal'])//10;i=np.concatenate([np.arange(k*n,(k+1)*n) for k in ks])
    return np.concatenate([deals(f'{d}/b{k}') for k in ks]),np.concatenate([np.array(chance(f'{d}/b{k}'),float) for k in ks]),w['said'][i],1/w['taken'][i]
def odds(q):q=np.clip(q,1e-7,1-1e-7);return np.log(q/(1-q))
def line(c,q):return sig(c[0]+c[1]*odds(q))
def fit(d):
    p,y,q,w=load(d,range(6));f=(w*y).sum()/(w*q).sum();plain=y.sum()/q.sum();x=np.stack([np.ones(len(q)),odds(q)],1);c=np.array([.5,1.])
    for _ in range(50):m=sig(x@c);c=c+np.linalg.solve((x*(m*(1-m))[:,None]).T@x,x.T@(y-m)) # each deal once
    print(f'{len(y)} deals, {y.sum():.0f} tens. One factor {f:.3f} weighted as ordinary deals, {plain:.3f} each deal once; line: {c[0]:.3f} + {c[1]:.3f} x log odds')
    p.tofile(d+'/fit.u8');np.concatenate([np.fromfile(f'{d}/b{k}.f32',np.float32) for k in range(6)]).tofile(d+'/fit.f32')
    P,Y,Q,W=load(d,[6]);best=None;l=lambda a:(W*nll(a,Y)).sum()/W.sum();print(f'choosing: factor {l(np.minimum(plain*Q,1)):.6f} line {l(line(c,Q)):.6f}')
    for rate in ('.0001','.0003','.001'):
        for e in ('3','8'):
            n=f'{d}/on-{rate}-{e}.net';subprocess.run([f'{B}/kind','train',d+'/fit.u8',d+'/fit.f32','1',e,rate,'1',n,START],stderr=subprocess.DEVNULL,check=True)
            a=l(ask(n,P));print(' trained on',rate,e,f'{a:.6f}, each deal once {nll(ask(n,P),Y).mean():.6f} (line {nll(line(c,Q),Y).mean():.6f})',flush=True)
            if best is None or a<best[0]:best=(a,n)
    json.dump(dict(factor=plain,line=c.tolist(),net=best[1]),open(d+'/fit.json','w'))
def test(d):
    p,y,q,w=load(d,(7,8,9));s=json.load(open(d+'/fit.json'));M=dict(factor=np.minimum(s['factor']*q,1),line=line(s['line'],q),network=ask(s['net'],p))
    print(f'{len(y)} deals, {y.sum():.0f} tens, {100*(w*y).sum()/w.sum():.3f}% of ordinary deals')
    base=np.full(len(y),(w*y).sum()/w.sum());L={k:nll(a,y) for k,a in dict(M,constant=base).items()};mean=lambda v:(w*v).sum()/w.sum()
    for k in M:print(k,f'log loss {mean(L[k]):.6f}, removes {100*(1-mean(L[k])/mean(L["constant"])):.2f}%; each deal once {L[k].mean():.6f}')
    for a,b in (('factor','line'),('line','network')):
        for n,v in (('as ordinary deals',w),('each deal once',np.ones(len(w)))):x=v*(L[a]-L[b]);print(f'{b} over {a}, {n}: {x.sum()/v.sum():.6f}, {x.sum()/(x.std()*len(x)**.5):.1f} errors')
    print('model,from,to,deals,says,happens,error,tens,errors off')
    f=open('results/kind/search-bands.csv','w');print('correction,from_pct,to_pct,deals,says_pct,happens_pct,error,tens',file=f)
    E=[0,.003,.0075,.015,.025,.04,.06,.09,1] # of what the network without search says, so the bands hold the same deals for all three
    for k,a in M.items():
        for lo,hi in zip(E,E[1:]):
            i=(q>=lo)&(q<hi);v=w[i]/w[i].sum();m,h=(v*a[i]).sum(),(v*y[i]).sum();e=(v**2*(y[i]-a[i]-(h-m))**2).sum()**.5
            r=(k,100*lo,100*hi,i.sum(),f'{100*m:.3f}',f'{100*h:.3f}',f'{100*e:.3f}',f'{y[i].sum():.1f}');print(*r,sep=',',file=f);print(*r,f'{(h-m)/e:.1f}',sep=',')
        print('  honest in twenty equal parts of the deals drawn:',end=' ');z=[(b-c)/e for c,b,e,*_ in groups(a,y,20)];print(sum(abs(v)<=2 for v in z),'of 20, worst',f'{max(z,key=abs):.1f}');o=a>=.12
        print(f'  above 12%: {o.sum()} deals, says {100*a[o].mean():.2f}, is {100*y[o].mean():.2f} ± {100*y[o].std()/o.sum()**.5:.2f}, {y[o].sum():.0f} tens; highest {100*a.max():.1f}')
if __name__=='__main__':
    if len(sys.argv)<3:sys.exit(__doc__)
    globals()[sys.argv[1]](*sys.argv[2:])
