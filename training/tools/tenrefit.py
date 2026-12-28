"""The chance the app shows, fitted to a player's own games: the curves `far` and `near` for app-luck, and their test (PLAN.md, "The chance the app shows, fitted again to the best player"). tools/tenrefit.sh does all of it. Run from training/.
  python3 tools/tenrefit.py fit NOW.json OUT.json GAMES... [-- MORE=GAMES...]     smoothing 100, every board alike. MORE: another player's games on the first GAMES' deals, scaled to the first's level on the empty board. OWN=b takes claims from .b files, not .pair. LEVEL=1: a number for each count of pieces to come and nothing by the size of the claim, without MORE
  python3 tools/tenrefit.py halves NOW.json LEVEL=GAMES... -- MORE=GAMES...     does adding another player's games, at a level of their own, do better on halves of the first's? Both on the same deals, and the others' are halved alike
  python3 tools/tenrefit.py test NOW.json NEW.json OUTDIR KIND=GAMES...
     OLD=pair: the claims NOW.json goes by, where they aren't OWN's. Wrecked boards are scored by the kind in KINDS too, a file with a kind for each game in order
  python3 tools/tenrefit.py rest NOW.json NEW.json OUTDIR JUMPS... [-- JUMPS...]     the second lot for NEW, where its networks are others; sudden drops in what's shown, in `tenrival jumps`' hunts, whether more said ever shows less, and the step between the two curves
GAMES: the start of the names of files made by src/tenreplay.c (.claims, .boards, .more) and `tenrival says` (.pair).
What happened is the exact chance in the end less the luck of the pieces since the board, times a slope for each range of pieces to come, found on the fitting games and kept in OUT.json as `slope`. The luck is by the player's own network, and its mean is nothing."""
import sys,os,json,glob,csv;import numpy as np
sys.path[:0]=['tools','app'];os.environ['RENET']='1'
import tensearched as X
bits=np.array([bin(i).count('1') for i in range(1024)]);BANDS=((81,100),(61,80),(41,60),(31,40),(21,30),(16,20),(12,15),(9,11))
band=lambda n:sum(i*((n>=lo)&(n<=hi)) for i,(lo,hi) in enumerate(BANDS))
OWN=os.environ.get('OWN','pair')
OVER=0 # games from tools/tenrefit.sh's spots are numbered in thousands. OVER: whether a D also says which boards have an overhang
def overhang(b): # by the lower outer edge, a row with the outer two columns open and the second of them covered higher up
    out=np.zeros(len(b),bool)
    for a,c in((0,1),(9,8)):
        A=(b>>(9-a)&1)>0;B=(b>>(9-c)&1)>0;E=(b>>a&1)>0;top=lambda M:np.where(M.any(1),20-M.argmax(1),0);mine=top(A)<=top(E);covered=(np.cumsum(B,1)>0)&~B;out|=mine&((covered&(np.cumsum(A,1)==0)).any(1))
    return out
def rising(w): # the nearest curve where more said never shows less, row by row
    L=np.array([-15.5,-13,-11,-9,-7.5,-6.5,-5.5,-4.5,-3.5,-2.5,-1]);w=w.reshape(15,11).copy()
    for q in w:
        B=[[v,1] for v in q+L]
        i=0
        while i<len(B)-1:
            if B[i][0]>B[i+1][0]:B[i]=[(B[i][0]*B[i][1]+B[i+1][0]*B[i+1][1])/(B[i][1]+B[i+1][1]),B[i][1]+B[i+1][1]];del B[i+1];i=max(0,i-1)
            else:i+=1
        q[:]=np.concatenate([[v]*n for v,n in B])-L
    return w.ravel()
class D: # boards: to come, the pair's claim, the mean one piece ahead, what the game made, luck since, game, one Tetris to make with 9 or 10 to come
    def __init__(s,pre,own=OWN):
        P=[];at=0;V=[]
        for f in sorted(glob.glob(pre+'*.'+own)):
            o=f[:-len(own)-1];c=np.fromfile(o+'.claims','f4').reshape(-1,3).astype(float);b=np.fromfile(o+'.boards','u2').reshape(-1,20);m=np.fromfile(o+'.more','f4').reshape(-1,2).astype(float);v=np.fromfile(f,'f4').reshape(-1,5).astype(float);assert len(c)==len(b)==len(m)==len(v)
            one=(bits[b].sum(1)+4*c[:,0]==40)&(c[:,0]<=10);k=c[:,0]>=9;P.append(np.stack([c[:,0],v[:,:2].max(1),v[:,4],12.25*c[:,2],12.25*m[:,0],m[:,1]+at,one],1)[k]);at+=int(m[:,1].max())+1;V+=[overhang(b[k])] if OVER else []
        assert P,pre;x=np.concatenate(P);s.n,s.own,s.av,s.y,s.luck,g,s.one=x.T;s.one=s.one>0;s.raw=g.astype(int);s.g=np.unique(g,return_inverse=True)[1];s.over=np.concatenate(V) if OVER else None
    def less(s,slope):return s.y-np.array(slope)[band(s.n)]*s.luck
def slopes(ds):
    n,y,l=(np.concatenate([getattr(d,a) for d in ds]) for a in('n','y','luck'));b=band(n);return [float(((y-y[b==i].mean())*l)[b==i].sum()/(l[b==i]**2).sum()) for i in range(8)]
def curves(ds,slope,keep=None,wt=None):
    n,own,av,one=(np.concatenate([getattr(d,a) for d in ds]) for a in('n','own','av','one'));y=np.concatenate([d.less(slope) for d in ds]) if wt is None else np.concatenate([d.less(slope)/w for d,w in zip(ds,wt)])
    if keep is not None:n,own,av,one,y=(x[keep] for x in(n,own,av,one,y))
    k=(own>0)&~one;f=X.fit(np.stack([n[k],own[k],y[k]],1),None,100,None);k=(av>0)&(n<=20)&~one;return f,X.fit(np.stack([n[k],av[k],y[k]],1),None,100,None)
def levels(ds,slope): # one number for each number of pieces to come, whatever the claim: the ratio of two landings' chances stays the network's own
    n,own,av,one=(np.concatenate([getattr(d,a) for d in ds]) for a in('n','own','av','one'));y=np.concatenate([d.less(slope) for d in ds]);R=[]
    for x,k in((own,(own>0)&~one),(av,(av>0)&(n<=20)&~one)):
        N=X.T.N;m=n[k];p=x[k];t=y[k];i=np.clip(np.searchsorted(N,m,'right')-1,0,len(N)-2);a=(m-N[i])/(N[i+1]-N[i]);w=np.zeros(len(N))
        for _ in range(30):
            q=p*np.exp((1-a)*w[i]+a*w[i+1]);g=np.bincount(i,(1-a)*(t-q),len(N))+np.bincount(i+1,a*(t-q),len(N))-1e-6*w;C=np.diag(np.bincount(i,(1-a)**2*q,len(N))+np.bincount(i+1,a*a*q,len(N))+1e-6);o=np.bincount(i,a*(1-a)*q,len(N))[:-1];C+=np.diag(o,1)+np.diag(o,-1);w+=np.linalg.solve(C,g)
        R.append(np.repeat(w,len(X.T.L)))
    return tuple(R)
def show(d,c):
    p=X.says(np.stack([d.n,np.maximum(d.own,1e-12)],1),None,c[0])*(d.own>0);a=d.n<=20;p[a]=(X.says(np.stack([d.n,np.maximum(np.minimum(d.av,1),1e-12)],1),None,c[1])*(d.av>0))[a];p[d.one]=d.own[d.one];return np.minimum(p,.999)
def score(p,r,y,g):p,r=np.maximum(p,1e-7),np.maximum(r,1e-7);x=np.bincount(g,y*np.log(p/r)-(p-r));t=y.sum();x=x[np.bincount(g)>0];return 100*x.sum()/t,100*(((x-x.mean())**2).sum())**.5/t
def off(p,y,g): # what happened over what's shown, and its error by game
    r=y.sum()/p.sum();return r,(np.bincount(g,y-r*p)**2).sum()**.5/p.sum()
def read(f):J=json.load(open(f));return [np.array(J[k]).ravel() for k in('far','near')]
if __name__=='__main__':
    what=sys.argv[1]
    top=lambda d,s:d.less(s)[d.n==100].mean()
    if what=='fit':
        a=sys.argv[4:];i=a.index('--') if '--' in a else len(a);now=read(sys.argv[2]);ds=[D(x) for x in a[:i]];s=slopes(ds);more=[D(x.split('=')[-1]) for x in a[i+1:]];w=[top(d,slopes([d]))/top(ds[0],s) for d in more];print('slopes',np.round(s,2),'levels of the others',np.round(w,4));c=levels(ds,s) if os.environ.get('LEVEL') else curves(ds+more,s,None,[1]*len(ds)+w);z=[rising(x) for x in c];print('moved so that more said never shows less, at most',[round(float(abs(a-b).reshape(15,11)[6:].max()),3) for a,b in zip(c,z)]);c=z;c=[np.r_[o.reshape(15,11)[:6].ravel(),w.reshape(15,11)[6:].ravel()] for o,w in zip(now,c)]
        json.dump(dict(far=c[0].reshape(15,11).round(3).tolist(),near=c[1].reshape(15,11).round(3).tolist()),open(sys.argv[3],'w'));json.dump(s,open(sys.argv[3]+'.slope','w'))
        for x,d in zip(a[:i],ds):
            y=d.less(s);print(x,len(np.unique(d.g)),'games',len(d.n),'boards');[print('  %d to %d: happened %.3f, shows %.3f, now %.3f, over what is shown %.3f +- %.3f'%(*BANDS[i],100*y[k].mean(),100*show(d,c)[k].mean(),100*show(d,now)[k].mean(),*off(show(d,c)[k],y[k],d.g[k]))) for i in range(8) for k in [band(d.n)==i] if k.sum()]
    elif what=='starts': # FOLDER: the boards to go on from, as lines for src/tenspots.c, and the wrecked ones already in results/
        import gzip;U=sys.argv[2]+'/'
        def first(names,out,mix):
            L=[]
            for n in names:
                d=np.fromfile(U+n+'.claims','f4').reshape(-1,3);b=np.fromfile(U+n+'.boards','u2').reshape(-1,20);L+=[' '.join(map(str,[int(d[i,0]),*b[i]])) for i in np.flatnonzero(np.r_[True,np.diff(d[:,0])>=0]&(d[:,0]>=12))]
            if mix:np.random.default_rng(1).shuffle(L)
            open(U+out,'w').write('\n'.join(L)+'\n');print(out,len(L))
        first(['test','test2'],'test.txt',0);first(['fit'],'fit.txt',0);first(['ltest','ltest2'],'ltest.txt',1);first(['lfit','lfit2'],'lfit.txt',1)
        L=[l.strip().split(',') for f in('results/tens/app-new/wrecks.csv.gz','results/tens/careless-pair/wrecks.csv.gz') for l in gzip.open(f,'rt') if l[0]!='k'];open(U+'wrecks.txt','w').write('\n'.join(' '.join(map(str,[int(r[1])]+[int(r[12][3*i:3*i+3],16) for i in range(20)])) for r in L)+'\n')
    elif what=='rest':
        now,new=read(sys.argv[2]),read(sys.argv[3]);a=sys.argv[5:];i=a.index('--') if '--' in a else len(a);load=lambda A:np.array([[float(v) for v in l.split(',')] for f in sorted(A) for l in open(f)]);Q=[load(a[:i]),load(a[i+1:] or a)];rows=[]
        look=lambda c,n,x:np.minimum(.999,X.says(np.stack([n,np.maximum(x,1e-12)],1),None,c)*(x>0))
        for k,kind in enumerate(('plain','changes sides','careless')):
            F=[]
            for c,J in zip((now,new),Q):
                same=J[1:,0]==J[:-1,0];p=look(c[0],J[:,3],J[:,7]);z=same&(J[1:,2]==k)&(p[:-1]>1e-3);f=(p[1:]<.2*p[:-1])[z].astype(float);G=np.unique(J[:-1,0],return_inverse=True)[1][z];F.append((f.mean(),(np.bincount(G,f-f.mean())**2).sum()**.5/len(f),z.sum()))
            rows.append([kind,F[0][2],*('%.4f'%(100*v) for v in(F[0][0],F[0][1])),F[1][2],*('%.4f'%(100*v) for v in(F[1][0],F[1][1]))]);print(*rows[-1])
        csv.writer(open(sys.argv[4]+'/drops.csv','w'),lineterminator='\n').writerows([['play','steps_before','drops_before_percent','se','steps','drops_percent','se']]+rows)
        x=np.exp(np.linspace(-15.5,-.05,3000))
        for c,name in((now,'before'),(new,'new')):
            for i,(t,ns) in enumerate((('far',range(21,101)),('near',range(9,21)))):print(name,t,'more said showing less:',sum((np.diff(X.says(np.stack([np.full(3000,float(n)),x],1),None,c[i]))<-1e-12).sum() for n in ns),'steps, of',2999*len(ns))
    elif what=='halves':
        i=sys.argv.index('--');now=read(sys.argv[2]);A=[D(x) for x in sys.argv[3:i]];B=[D(x) for x in sys.argv[i+1:]];s=slopes(A);t=slopes(B)
        ratio=sum(d.less(t)[d.n==100].sum() for d in B)/sum((d.n==100).sum() for d in B)/(sum(d.less(s)[d.n==100].sum() for d in A)/sum((d.n==100).sum() for d in A));print('level of the others',ratio)
        for h in(0,1):
            half=[d.g%2==h for d in A];one=curves(A,s,np.concatenate(half));both=curves(A+B,s,np.concatenate(half+[d.g%2==h for d in B]),[1]*len(A)+[ratio]*len(B))
            for d,k in zip(A,half):print('half',h,'with the others over without: %+.3f +- %.3f'%score(show(d,both)[~k],show(d,one)[~k],d.less(s)[~k],d.g[~k]),'  without over now: %+.3f +- %.3f'%score(show(d,one)[~k],show(d,now)[~k],d.less(s)[~k],d.g[~k]))
    else:
        now,new=read(sys.argv[2]),read(sys.argv[3]);s=json.load(open(sys.argv[3]+'.slope'));O=sys.argv[4];old=os.environ.get('OLD',OWN);globals()['OVER']=1;os.makedirs(O,exist_ok=True);R=[];F=[];C=[];K=np.array(open(os.environ['KINDS']).read().split()) if 'KINDS' in os.environ else np.array([])
        for a in sys.argv[5:]:
            kind,pre=a.split('=');d=D(pre);y=d.less(s);e,o=show(d,new),show(D(pre,old) if old!=OWN else d,now);b=band(d.n);print(f'\n== {kind}: {len(np.unique(d.g))} games, {len(y)} boards')
            for i,(lo,hi) in enumerate(BANDS):
                k=b==i
                if not k.sum():continue
                r,z=off(e[k],y[k],d.g[k]);r0,z0=off(e[k],d.y[k],d.g[k]);R.append([kind,lo,hi,int(k.sum())]+['%.4g'%v for v in(100*y[k].mean(),100*z*e[k].mean(),100*e[k].mean(),100*o[k].mean(),100*d.y[k].mean(),r,z)]);print('%d to %d: happened %.3f +- %.3f, shows %.3f, now %.3f; happened over shown %.3f +- %.3f (luck left in %.3f +- %.3f)'%(lo,hi,100*y[k].mean(),100*z*e[k].mean(),100*e[k].mean(),100*o[k].mean(),r,z,r0,z0))
                for l,h in((0,.0001),(.0001,.001),(.001,.003),(.003,.01),(.01,.02),(.02,.04),(.04,.08),(.08,.16),(.16,.4),(.4,1)):
                    q=k&(e>=l)&(e<h)
                    if len(np.unique(d.g[q]))<300:continue
                    r,z=off(e[q],y[q],d.g[q]);F.append([kind,lo,hi,100*l,100*h,int(q.sum())]+['%.4g'%v for v in(100*y[q].mean(),100*e[q].mean(),100*o[q].mean(),r,z,(r-1)/z)])
            for part,k in(('all',d.n>0),('over 20',d.n>20),('9 to 20',d.n<=20),('overhang',d.over),('overhang over 20',d.over&(d.n>20)),('no overhang',~d.over),*((('kind '+q,K[d.raw//1000]==q) for q in sorted(set(K))) if kind=='wrecked' and len(K) else ())):
                if y[k].sum()<=0:continue
                g,z=score(e[k],o[k],y[k],d.g[k]);C.append([kind,part,'%.3f'%g,'%.3f'%z]);r,z1=off(e[k],y[k],d.g[k]);C[-1]+=[int(k.sum())]+['%.4g'%v for v in(100*y[k].mean(),100*e[k].mean(),100*o[k].mean(),r,z1)];print(f'truer than now, {part}: %+.3f +- %.3f'%(g,z),'  happened %.3f, shows %.3f, now %.3f, over shown %.3f +- %.3f'%(100*y[k].mean(),100*e[k].mean(),100*o[k].mean(),r,z1))
            bad=[f for f in F if f[0]==kind and abs(float(f[-1]))>3];print(len(bad),'of',sum(f[0]==kind for f in F),'finer cells off by over three errors');[print('  ',f) for f in bad]
        for name,h,rows in(('shown','games,pieces_from,pieces_to,boards,happened_percent,se,shown_percent,shown_before_percent,happened_with_luck_percent,happened_over_shown,ratio_se',R),('cells','games,pieces_from,pieces_to,shown_from_percent,shown_to_percent,boards,happened_percent,shown_percent,shown_before_percent,happened_over_shown,se,errors',F),('truer','games,part,hundredths_of_a_point_per_ten,se,boards,happened_percent,shown_percent,shown_before_percent,happened_over_shown,ratio_se',C)):w=csv.writer(open(f'{O}/{name}.csv','w'),lineterminator='\n');w.writerow(h.split(','));w.writerows(rows)
