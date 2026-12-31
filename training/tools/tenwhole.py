"""Lessons from whole games (PLAN.md, "Learn from what the best player made of its boards").
     python3 tools/tenwhole.py label OUT IN...       IN: what src/tenwhole.c wrote. OUT.learn, OUT.tune and OUT.last: games by their number's last digit, 0 to 7, 8 and 9. A board's label is how much more its game made, the luck after it out, than
                                                     boards with as many to come and that claim make, as a share; its weight is one over that share's noise, squared. The usual made over said is fitted on OUT.learn only.
     python3 tools/tenwhole.py read OUT.tune MOVED   MOVED: a float a board, how far a fit moved the log of its chance (fitted/tenwholefit.c). The variance it truly explains, in %^2 of a board's chance, as tools/tenkinds.py explained does for shape, beside shape's own
     python3 tools/tenwhole.py shape OUT.learn OUT.tune MOVED     the rival: the same labels learned from the shape of the board alone, as tools/tenkinds.py explained has it, and written as a fit's MOVED
     python3 tools/tenwhole.py against OUT.last MOVED RIVAL       how much more error the first takes away than the second, game by game"""
import numpy as np,sys
T=np.dtype([('game','<i4'),('left','<i4'),('said','<f4'),('end','<f4'),('luck','<f4'),('rows','<u2',20),('spare','<f4')]);BANDS=((78,99),(58,77),(36,57),(25,35),(13,24))
def basis(v,h,lo,hi):
    l=np.log(v*1225);x=(h-lo)/max(hi-lo,1);return np.stack([np.ones(len(v)),l,l**2,l**3,x,x*l,x*x],1)
if sys.argv[1]=='label':
    d=np.concatenate([np.fromfile(f,T) for f in sys.argv[3:]]);last=d['game']%10;v=d['said'].astype(float);h=d['left'];y=d['end'].astype(float);l=d['luck'].astype(float);d=d.copy()
    for lo,hi in BANDS:
        B=np.flatnonzero((h>=lo)&(h<=hi));q=B[last[B]<8];A=basis(v[q],h[q],lo,hi)*v[q,None];c=np.linalg.lstsq(np.c_[A,l[q]],y[q],rcond=None)[0]
        base=np.maximum(basis(v[B],h[B],lo,hi)@c[:-1],.2);r=(y[B]-c[-1]*l[B])/(v[B]*base)-1
        for k in range(lo,hi+1):
            m=h[B]==k;u=B[m];s=(r[m]*v[u])[last[u]<8].var();d['luck'][u]=v[u]**2/s
        d['end'][B]=r;print(f'{lo}-{hi}: {len(B)} boards, luck counts {c[-1]:.2f}, made over said {np.average(base,weights=v[B]):.2f}, noise of a label {np.average(r[last[B]<8]**2,weights=v[q])**.5:.2f}')
    d['luck']/=d['luck'][last<8].mean()
    for n,q in(('learn',last<8),('tune',last==8),('last',last==9)):d[q].tofile(f'{sys.argv[2]}.{n}');print(n,q.sum(),'boards',len(np.unique(d['game'][q])),'games')
elif sys.argv[1]=='shape':
    def shapes(d):
        X=[]
        for a in range(0,len(d),200000):
            r=d['rows'][a:a+200000];c=(r[:,:,None]>>(9-np.arange(10))&1).astype(np.int8);n=len(r);top=np.where(c.any(1),20-c.argmax(1),0);well=np.where(top[:,9]==0,9,np.where(top[:,0]==0,0,-1));k=np.arange(n);by=np.where(well==0,1,8)
            under=np.maximum.accumulate(c,1)&(1-c);cov=under.sum((1,2));roof=(well>=0)&(under[k,:,by].any(1));full=c.sum(2)==9;ready=(full[:,:,None]&(c==0)).sum(1);at=ready.argmax(1);t=top.astype(float);t[k[well>=0],well[well>=0]]=np.nan
            # neighbours outside the well: an open well is always at an edge
            e=np.abs(np.diff(t,axis=1));X.append(np.stack([roof,cov,ready.max(1),np.nansum(e,1),np.nanmax(t,1),np.nanmax(e,1),np.where(well<0,0,top[k,by]-np.nansum(t,1)/9),(e==0).sum(1),(at==9)&(ready.max(1)>0)],1).astype(np.float32))
        return np.concatenate(X)
    a,b=(np.fromfile(f,T) for f in sys.argv[2:4]);A,C=shapes(a),shapes(b);out=np.zeros(len(b),'<f4')
    for lo,hi in BANDS:
        p=(a['left']>=lo)&(a['left']<=hi);q=(b['left']>=lo)&(b['left']<=hi);m,sd=A[p].mean(0),A[p].std(0)+1e-9;mv=np.log(a['said'][p]).mean()
        def terms(x,d):
            z=np.clip((x-m)/sd,-3,3).T;l=np.log(d['said'])-mv;return np.stack([*z,*(z[i]*z[j] for i in range(9) for j in range(i,9)),*(c*l for c in z)],1).astype(float)
        P=terms(A[p],a[p]);w=np.minimum(a['luck'][p],20).astype(float);B=basis(a['said'][p].astype(float),a['left'][p],lo,hi);R=a['end'][p].astype(float);G=(B*w[:,None]).T;fix=np.linalg.solve(G@B,G@P);P-=B@fix
        M=(P*w[:,None]).T@P;c=np.linalg.solve(M+np.eye(len(M))*3e-3*np.trace(M)/len(M),(P*w[:,None]).T@R);out[q]=(terms(C[q],b[q])-basis(b['said'][q].astype(float),b['left'][q],lo,hi)@fix)@c
    out.tofile(sys.argv[4])
elif sys.argv[1]=='against':
    d=np.fromfile(sys.argv[2],T);F=[np.fromfile(f,'<f4').astype(float) for f in sys.argv[3:5]];u,g=np.unique(d['game'],return_inverse=True);h=d['left'];w=d['said'].astype(float);r=d['end'].astype(float)
    for lo,hi in BANDS+((13,25),(13,99)):
        q=(h>=lo)&(h<=hi);W=w[q].sum();y=r[q]-np.average(r[q],weights=w[q]);x,z=(f[q]-np.average(f[q],weights=w[q]) for f in F);n=1e4/W*np.bincount(g[q],w[q]*((y-z)**2-(y-x)**2),len(u));print(f'{lo}-{hi}: takes away {n.sum():.2f} ± {((n-n.mean())**2).sum()**.5:.2f} %^2 more')
else:
    d=np.fromfile(sys.argv[2],T);f=np.fromfile(sys.argv[3],'<f4').astype(float);assert len(f)==len(d);u,g=np.unique(d['game'],return_inverse=True);h=d['left'];w=d['said'].astype(float);r=d['end'].astype(float);tot=0;err=0
    for lo,hi in BANDS+((13,99),):
        q=(h>=lo)&(h<=hi);W=w[q].sum();x=f[q]-np.average(f[q],weights=w[q]);n=np.bincount(g[q],w[q]*x*(r[q]-np.average(r[q],weights=w[q])),len(u));e=((n-n.mean())**2).sum()**.5/W;s=np.average(x*x,weights=w[q])
        print(f'{lo}-{hi}: agrees {1e4*n.sum()/W:.2f} ± {1e4*e:.2f}, fitted size squared {1e4*s:.2f}, error it takes away {1e4*(2*n.sum()/W-s):.2f} ± {2e4*e:.2f} %^2')
