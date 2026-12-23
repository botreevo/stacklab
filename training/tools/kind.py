"""How kind is a deal? The simple steps of the ladder, and the tests of all of them (PLAN.md, item 35).
kind.py games PLAYER FIRST COUNT OUT [CORES [LOOK [PIECES]]]   plays them with tenplay, TEN_TABLE set, and writes OUT.u8 (pieces) and OUT.f32 (chances)
kind.py fit counts|waits LEARN CHOOSE OUT.npz  a small network on the seven counts, or on counts, quarters, waits and repeats
kind.py test LEARN TEST NAME=FILE...           .npz of fit, or .net of src/kind.c. The table of the ladder, tenths and honesty"""
import sys,os,subprocess,concurrent.futures as cf
import numpy as np
T,EASE=97,12.25;B=os.environ.get('BUILD','build')
def deals(n):return np.fromfile(n+'.u8',np.uint8).reshape(-1,T)
def chance(n,g=0,goals=1):return np.memmap(n+'.f32',np.float32,'r').reshape(-1,goals,10)[:,g,9]
def games(player,first,count,out,cores=4,look=0,given=''):
    first,count,cores=int(first),int(count),int(cores);step=min(20000 if not int(look) else 1000,-(-count//cores))
    def one(a):
        n=f'{out}.{a}.part';subprocess.run([f'{B}/tenplay',str(a),str(min(step,first+count-a)),str(look),player],env=dict(os.environ,TRACK=n,**({'DEALS':given} if given else {})),stdout=subprocess.DEVNULL,check=True)
        x=np.fromfile(n,np.float32);os.remove(n);return np.minimum(x*EASE,1).astype(np.float32)
    with cf.ThreadPoolExecutor(cores) as e:y=np.concatenate(list(e.map(one,range(first,first+count,step))))
    y.tofile(out+'.f32')
    if not given:subprocess.run([f'{B}/kind','deal',str(first),str(count)],stdout=open(out+'.u8','wb'),check=True)
    y=y.reshape(-1,10)[:,9];print(f'{len(y)} games, chance of ten {100*y.mean():.4f} ± {100*y.std()/len(y)**.5:.4f}%, {(y>0).sum()} still alive after 97')
def waits(p): # pieces before the first I, between two, and after the last: longest, mean of squares over T, first, last
    n=len(p);run=np.zeros(n);big=np.zeros(n);sq=np.zeros(n);first=np.full(n,T,float)
    for t in range(T):
        i=p[:,t]==0;first=np.where(i&(first==T),t,first);big=np.maximum(big,run);sq+=np.where(i,run*run,0);run=np.where(i,0,run+1)
    return np.stack([np.maximum(big,run),(sq+run*run)/T,first,run],1)
def features(kind,p):
    c=np.stack([(p==k).sum(1) for k in range(7)],1);out=[c,c%2]
    if kind=='waits':
        q=[0,24,48,72,T];out+=[np.stack([(p[:,q[j]:q[j+1]]==k).sum(1) for j in range(4) for k in range(7)],1),waits(p)]
        same=p[:,1:]==p[:,:-1];out.append(np.stack([(same&(p[:,1:]==k)).sum(1) for k in range(7)],1))
    return np.concatenate(out,1).astype(np.float32)
def sig(z):return 1/(1+np.exp(-np.clip(z,-60,60)))
def nll(p,y):p=np.clip(p,1e-9,1-1e-9);return -(y*np.log(p)+(1-y)*np.log1p(-p))
def apply(w,x):return sig(np.tanh(((x-w['mu'])/w['sd'])@w['A']+w['a'])@w['B']+w['b'])
def ask(name,p):
    if name.endswith('.npz'):
        w=dict(np.load(name));k=str(w['kind']);return np.concatenate([apply(w,features(k,p[i:i+100000])) for i in range(0,len(p),100000)])
    goals,g=int(os.environ.get('GOALS',1)),int(os.environ.get('GOAL',0))
    r=subprocess.run([f'{B}/kind','ask',name,str(goals)],input=p.tobytes(),stdout=subprocess.PIPE,check=True);return np.frombuffer(r.stdout,np.float32).reshape(-1,goals)[:,g].astype(float)
def fit(kind,learn,choose,out,hidden=32,epochs=8,batch=4096):
    p,y=deals(learn),np.array(chance(learn));x=np.concatenate([features(kind,p[i:i+200000]) for i in range(0,len(p),200000)]);px,py=features(kind,deals(choose)),np.array(chance(choose));best=None
    for rate in (.003,.01):
        r=np.random.default_rng(1);w=dict(mu=x.mean(0),sd=x.std(0)+1e-6);n=x.shape[1];m=y.mean()
        w.update(A=(r.normal(size=(n,hidden))/n**.5).astype('f'),a=np.zeros(hidden,'f'),B=np.zeros(hidden,'f'),b=np.array(np.log(m/(1-m)),'f'))
        K=['A','a','B','b'];M={k:np.zeros_like(w[k]) for k in K};V={k:np.zeros_like(w[k]) for k in K};s=0;total=epochs*(len(x)//batch)
        for e in range(epochs):
            o=r.permutation(len(x))
            for i in range(len(x)//batch):
                j=o[i*batch:(i+1)*batch];u=(x[j]-w['mu'])/w['sd'];h=np.tanh(u@w['A']+w['a']);d=((sig(h@w['B']+w['b'])-y[j])/m/batch).astype('f');dh=np.outer(d,w['B'])*(1-h*h)
                g=dict(A=u.T@dh,a=dh.sum(0),B=h.T@d,b=d.sum());s+=1;lr=rate*(.5+.5*np.cos(np.pi*s/total))
                for k in K:M[k]=.9*M[k]+.1*g[k];V[k]=.999*V[k]+.001*g[k]**2;w[k]=(w[k]-lr*(M[k]/(1-.9**s))/(np.sqrt(V[k]/(1-.999**s))+1e-8)).astype('f')
        l=nll(apply(w,px),py).mean();print(kind,rate,f'{l:.6f}, removes {100*(1-l/nll(np.full(len(py),m),py).mean()):.2f}%',flush=True)
        if best is None or l<best[0]:best=(l,dict(w,kind=kind))
    np.savez(out,**best[1])
def groups(p,y,n): # the error is the group's own, or what its predicted chance would give if that's more, for groups with no ten at all
    o=np.argsort(p,kind='stable');size=(y**2).sum()/y.sum();return [(p[i].mean(),y[i].mean(),max(y[i].std(),(p[i].mean()*size)**.5)/len(i)**.5,len(i),y[i].sum()) for i in np.array_split(o,n)]
def test(learn,name,*models):
    p,y=deals(name),np.array(chance(name),float);base=float(np.mean(chance(learn)));l0=nll(np.full(len(y),base),y);last=l0;print(f'{len(y)} deals, {100*y.mean():.4f} ± {100*y.std()/len(y)**.5:.4f}%, worth {y.sum():.0f} tens. A constant guess: {l0.mean():.6f}')
    for m in models:
        k,f=m.split('=');q=ask(f,p);l=nll(q,y);d=last-l;se=d.std()/len(d)**.5
        print(f'\n{k}: log loss {l.mean():.6f}, removes {100*(1-l.mean()/l0.mean()):.2f}%; step {100*d.mean()/l0.mean():.2f} ± {100*se/l0.mean():.2f}, {d.mean()/se:.1f} errors');last=l
        g=groups(q,y,10);print('tenths %:',' '.join(f'{100*a[1]:.3f}' for a in g),f'| kindest over unkindest {g[-1][1]/max(g[0][1],1e-12):.1f}')
        g=groups(q,y,20);z=[(a[1]-a[0])/a[2] for a in g];print('honest?',sum(abs(v)<=2 for v in z),'of 20 within 2, worst',f'{max(z,key=abs):.1f}')
        o=np.argsort(-q)
        for s in (.01,.001):i=o[:int(s*len(o))];print(f'  top {100*s:g}%: says {100*q[i].mean():.2f}, is {100*y[i].mean():.2f} ± {100*y[i].std()/len(i)**.5:.2f}, worth {y[i].sum():.0f} tens')
if __name__=='__main__':
    if len(sys.argv)<3:sys.exit(__doc__)
    globals()[sys.argv[1]](*sys.argv[2:])
