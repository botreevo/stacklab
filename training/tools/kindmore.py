"""More about kind deals (PLAN.md, item 35), beside kind.py.
kindmore.py shuffles OUT DEALS TIMES FIRST            writes OUT.u8: DEALS deals of the generator from FIRST on, each in TIMES random orders
kindmore.py ceiling OUT TIMES                         how much of the spread between games lies between sets of counts
kindmore.py pick TEST NETWORK EACH OUT                EACH deals from every tenth of the network's chance, at random, for the check with search
kindmore.py search OUT                                those tenths, without and with search (OUT.f32 from kind.py games)
kindmore.py table TEST CSV [MODEL]                    the chance by each count, and what one more of a piece does"""
import sys,os,subprocess
import numpy as np
from kind import *
def shuffles(out,n,times,first):
    p=np.frombuffer(subprocess.run([f'{B}/kind','deal',first,n],stdout=subprocess.PIPE,check=True).stdout,np.uint8).reshape(-1,T);r=np.random.default_rng(35)
    r.permuted(np.repeat(p,int(times),0),axis=1).tofile(out+'.u8')
def ceiling(out,times):
    t=int(times);y=np.array(chance(out),float).reshape(-1,t);n=len(y);r=np.random.default_rng(1)
    def share(y):inside=y.var(1,ddof=1).mean();between=y.mean(1).var(ddof=1)-inside/t;return between/(between+inside),between,y.mean()
    a=share(y);b=np.array([share(y[r.integers(n,size=n)])[0] for _ in range(1000)])
    print(f'{n} deals x {t}: mean {100*a[2]:.3f}%, between counts {100*a[0]:.2f} ± {100*b.std():.2f}% of the variance, a deal\'s own chance spreads by {100*max(a[1],0)**.5:.3f} points')
def explained(q,y):return 1-((q-y)**2).mean()/y.var()
def pick(name,net,each,out):
    p=deals(name);q=ask(net,p);r=np.random.default_rng(7);i=np.concatenate([r.choice(g,int(each),False) for g in np.array_split(np.argsort(q,kind='stable'),10)])
    i=i[r.permutation(len(i))];p[i].tofile(out+'.u8');np.savez(out+'.npz',deal=i,said=q[i],before=np.array(chance(name))[i],tenth=np.searchsorted(np.sort(q),q[i],'right')*10//(len(q)+1))
def search(out):
    w=np.load(out+'.npz');y=np.array(chance(out),float);n=len(y);w={k:w[k][:n] for k in w};print('tenth, deals, says, without search, with search (% ± race luck)')
    for t in range(10):
        i=w['tenth']==t;f=lambda a:f'{100*a[i].mean():.3f} ± {100*a[i].std()/i.sum()**.5:.3f}'
        print(t+1,i.sum(),f'{100*w["said"][i].mean():.3f}',f(w['before']),f(y),sep=', ')
def table(name,out,model=None):
    p,y=deals(name),np.array(chance(name),float);c=np.stack([(p==k).sum(1) for k in range(7)],1);q=ask(model,p) if model else None
    f=open(out,'w');print('piece,count,deals,chance_pct,error,tens,says_pct',file=f)
    for k,l in enumerate('IOJLSZT'):
        for a in range(c[:,k].min(),c[:,k].max()+1):
            i=c[:,k]==a
            if i.sum()>=2:print(l,a,i.sum(),f'{100*y[i].mean():.4f}',f'{100*y[i].std(ddof=1)/i.sum()**.5:.4f}',f'{y[i].sum():.1f}',f'{100*q[i].mean():.4f}' if model else '',sep=',',file=f)
    f.close();print(open(out).read())
    # one more of a piece in place of an average other one, with the number of I the same
    print('at the same number of I: chance with few (lowest third) and many (highest third), as a share of the average for that number of I')
    base=np.zeros(len(y))
    for a in np.unique(c[:,0]):i=c[:,0]==a;base[i]=y[i].mean()
    for k in range(1,7):
        lo,hi=np.quantile(c[:,k],[1/3,2/3]);s=[]
        for i in (c[:,k]<=lo,c[:,k]>=hi):s.append((y[i].sum()/base[i].sum(),y[i].std()*i.sum()**.5/base[i].sum(),i.sum()))
        print('IOJLSZT'[k],*(f'{a:.3f} ± {b:.3f} ({n})' for a,b,n in s))
    for l,i in (('T even',c[:,6]%2==0),('T odd',c[:,6]%2==1)):print(l,f'{y[i].sum()/base[i].sum():.3f} ± {y[i].std()*i.sum()**.5/base[i].sum():.3f}')
if __name__=='__main__':
    if len(sys.argv)<3:sys.exit(__doc__)
    globals()[sys.argv[1]](*sys.argv[2:])
