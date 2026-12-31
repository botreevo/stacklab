"""How far off is a network by the shape of the board, by what the best player's own games then made? (PLAN.md, "If small mistakes aren't it")
     python3 tools/tenkinds.py kinds|alike|explained FILES KINDS...     FILES: the stored games as DIR/NAME-FIRST, the first of 40,000 in files of 250 (src/tentime.c). KINDS: what src/tenkinds.c wrote for them.
kinds: made over said for each kind of board. alike: the same between boards with like claims. explained: the variance that shape explains on the half of the games it wasn't fitted on. The luck of the pieces after the board is out."""
import numpy as np,csv,sys
WHAT=sys.argv[1];DIR,FIRST=sys.argv[2].rsplit('-',1);FIRST=int(FIRST)
K=np.concatenate([np.genfromtxt(f,delimiter=',',skip_header=1) for f in sys.argv[3:]])
V=np.zeros((40000,101));L=np.zeros((40000,101));C=np.zeros(40000)
for i in range(160):
    f=f'{DIR}-{FIRST+250*i}';t=np.fromfile(f+'.trace','<f4').reshape(-1,4);a=0;R=list(csv.DictReader(open(f+'.csv')))
    for j,(r,e) in enumerate(zip(R,np.flatnonzero(t[:,0]==0))):
        m=t[a:e];a=e+1;h=m[:,0].astype(int);g=250*i+j;V[g,h]=m[:,1]*1225;L[g,h]=m[:,2]*1225;C[g]=float(r['chance'])*1225
        q=np.flatnonzero((h>12)&((m[:,1]<1e-5)|(m[:,1]>.02)))
        if len(q):L[g,h[q[0]:]]=0
after=np.cumsum(L,1) # luck of the pieces from h to come down to the end
g=K[:,0].astype(int)-FIRST;h=K[:,1].astype(int);v=V[g,h];y=C[g];l=after[g,h]
names='roof covered ready at bump high steps beside flat'.split();X={n:K[:,2+i] for i,n in enumerate(names)}
bands=((80,95),(60,75),(40,55),(25,35),(15,20));lab=np.zeros(len(g));half=g%2
for lo,hi in bands:
    for s in(0,1):
        q=(h>=lo)&(h<=hi)&(half!=s);A=np.c_[v[q],l[q]];b=np.linalg.lstsq(A,y[q],rcond=None)[0];p=(h>=lo)&(h<=hi)&(half==s);lab[p]=y[p]-b[1]*l[p]
def ratio(q):
    a=np.bincount(g[q],lab[q],40000);b=np.bincount(g[q],v[q],40000);r=a.sum()/b.sum();return r,((a-r*b)**2).sum()**.5/b.sum(),b.sum()
if WHAT=='kinds':
    print(len(g),'boards');kinds={'all':lambda q:[('',q)],}
    for lo,hi in bands:
        B=(h>=lo)&(h<=hi);r0,e0,w0=ratio(B);print(f'== {lo}-{hi} to come: made over said {r0:.3f} ± {e0:.3f}')
        out=[]
        cut={'roof':[(0,0),(1,9)],'covered':[(0,0),(1,2),(3,99)],'steps':[(0,1),(2,2),(3,3),(4,20)],'flat':[(0,2),(3,4),(5,9)]}
        for n in('bump','high','beside','ready'):
            a=np.quantile(X[n][B],(0,.33,.67,1));cut[n]=[(a[0],a[1]),(a[1]+1e-6,a[2]),(a[2]+1e-6,a[3])]
        cut['at']=[(1,1),(2,9),(10,10)]
        X['said']=v;a=np.quantile(v[B],(0,.33,.67,.9,1));cut['said']=[(a[i]+(i>0)*1e-9,a[i+1]) for i in range(4)]
        for n,c in cut.items():
            s=[]
            for x0,x1 in c:
                q=B&(X[n]>=x0)&(X[n]<=x1)
                if q.sum()<300:continue
                r,e,w=ratio(q);s.append(f'{x0:.3g}..{x1:.3g}: {r/r0:.3f}±{e/r0:.3f} ({100*w/w0:.0f}%)')
            print('  ',n.ljust(8),' | '.join(s))
if WHAT=='alike':
    # within boards of like pieces to come and like claim (10 claim groups each), rough against smooth; each half of the games apart
    def rel(lo,hi,n,part=None):
        num=np.zeros(40000);den=0;W=0;tot=0
        G=np.zeros(40000)
        for H in range(lo,hi+1,5):
            B=(h==H)
            if part is not None:B&=(g//20000==part)
            e=np.quantile(v[B],np.linspace(0,1,11));
            for i in range(10):
                q=np.flatnonzero(B&(v>=e[i])&(v<e[i+1]+(i==9)));x=X[n][q];md=np.median(x);a=q[x>md];b=q[x<=md]
                if len(a)<50 or len(b)<50:continue
                c=v[q].sum();ra=lab[a].sum()/v[a].sum();rb=lab[b].sum()/v[b].sum();r=lab[q].sum()/v[q].sum();tot+=c*(ra-rb)/r;W+=c
                np.add.at(G,g[a],c*(lab[a]-ra*v[a])/v[a].sum()/r);np.add.at(G,g[b],-c*(lab[b]-rb*v[b])/v[b].sum()/r)
        return 100*tot/W,100*(G@G)**.5/W
    print('made over said, upper half less lower half at the same claim and pieces to come, % ± one SE (halves of games)')
    for lo,hi in bands:
        print(f'{lo}-{hi}',' | '.join(f'{n} %.1f±%.1f (%.1f, %.1f)'%(*rel(lo,hi,n),rel(lo,hi,n,0)[0],rel(lo,hi,n,1)[0]) for n in('bump','high','steps')))
    q=(h>=25)&(h<=75);print('all 25-75:',{n:'%.1f±%.1f'%rel(25,75,n) for n in('bump','high','steps','flat')})
if WHAT=='explained':
    # how large are the errors that shape predicts? delta = made/said by pieces to come and claim, then by shape. Fit on half the games, read on the other: cov(fit, residual) is the variance truly explained
    Q=[]
    cols=[X[n] for n in names if n!='at']+[(X['at']==10)*1.]
    for lo,hi in bands:
        B=(h>=lo)&(h<=hi);w=v[B];lv=np.log(v[B]);z=[(c[B]-c[B].mean())/(c[B].std()+1e-9) for c in cols];z=[np.clip(c,-3,3) for c in z];hh=(h[B]-lo)/10
        base=np.stack([np.ones(B.sum()),lv,lv**2,lv**3,hh,hh*lv],1);sh=np.stack(z+[z[i]*z[j] for i in range(len(z)) for j in range(i,len(z))]+[c*(lv-lv.mean()) for c in z],1);y0=lab[B]/v[B];gg=g[B]
        res=[]
        for s in(0,1):
            a=(gg//2)%2==s;b=~a;W=(w*w)[:,None]**.5 # noise of y0 goes as 1/v
            c0=np.linalg.lstsq(base[a]*W[a],y0[a]*W[a,0],rcond=None)[0];Rn=y0-base@c0;P=sh-base@np.linalg.lstsq(base[a]*W[a],sh[a]*W[a],rcond=None)[0]
            A=(P[a]*W[a]).T@(P[a]*W[a]);c1=np.linalg.solve(A+np.eye(len(A))*3e-3*np.trace(A)/len(A),(P[a]*W[a]).T@(Rn[a]*W[a,0]));f=(P@c1);c=np.average(f[b],weights=w[b]);f=f-c
            # best scale and its error on the other half, games as clusters
            n=np.bincount(gg[b],w[b]*f[b]*(Rn[b]-np.average(Rn[b],weights=w[b])),40000);t=w[b].sum();res.append((n.sum()/t,((n-n.mean())**2).sum()**.5/t,np.average(f[b]**2,weights=w[b])))
        m=np.mean([r[0] for r in res]);e=(sum(r[1]**2 for r in res))**.5/2;r0=1.44;print(f'{lo}-{hi}: variance shape explains, in %^2 of the chance: {1e4*m/r0**2:.2f} ± {1e4*e/r0**2:.2f}  -> errors of about {100*max(m,0)**.5/r0:.1f}%; fitted size {100*np.mean([r[2] for r in res])**.5/r0:.1f}%')
