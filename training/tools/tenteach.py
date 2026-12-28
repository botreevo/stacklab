"""What could lessons from played-out results bring? (PLAN.md, "Can ten-candidate-1 learn better values from played-out results?")   RIGHT=... python3 tools/tenteach.py OUT.csv FILE...
Errors are drawn in the fitted shape of tools/tenlost2.py, at a part of their size, with the real noise of the playouts on top. shown: what picks checked outright would show.
gain f: a pupil that knows a share f of the errors' variance chooses again; its choices by the true worth. % of all tens."""
import os,sys,numpy as np
import tenlost as t,tenlost2 as u
rng=np.random.default_rng(7);SIZES=(0,.25,.5,.75,1);F=(0,1/6,1/3,1);CAPPED=int(os.environ.get("CAPPED","1"));TRIALS=40 # CAPPED=1, added after the first reading: the player's own search had already turned the others down, so none is thought better than today's before it learns
def shown(J,cal,T,data): # as in tools/tenlost.py, half picks and half scores
    s=0
    for p,d in zip(J,data):
        m=cal*p['gap']
        for a,o in((d[:,:4],d[:,4:]),(d[:,4:],d[:,:4])):
            s2=np.delete(a,p['now'],0).var(1,ddof=1).mean()/4;w=T[p['bin']]/(T[p['bin']]+s2+1e-12);e=m+w*(a.mean(1)-m);e[p['now']]=0;s+=p['w']*o[int(np.argmax(e))].mean()/2
    return s
out=sys.argv[1];P=t.load(sys.argv[2:]);tot={s:np.zeros((TRIALS,1+len(F))) for s in SIZES};real=0;L=['stretch,size,shown,'+','.join(f'gain {f:.2f}' for f in F)]
for (lo,hi),S in t.prepare(P):
    J=[p for p in S if p['n']>1]
    if CAPPED:
        for p in J:p['gap']=np.minimum(p['gap'],0)
    cal=t.calibrate(J);R=u.rows(J,cal);f=u.shape(R);M=100*(hi-lo+1)/sum(p['w'] for p in S);mean=[(g*u.GRID).sum() for g in f];var=[(g*u.GRID**2).sum()-m*m for g,m in zip(f,mean)]
    real+=M*shown(J,cal,np.maximum(t.sizes(J,cal),0),[p['d'] for p in J])
    print((lo,hi),'fitted errors, mean and sd %:',[(round(100*a,1),round(100*b**.5,1)) for a,b in zip(mean,var)],'noise of 1,600 playouts %',round(100*np.sqrt(np.average([u.noise(p['d'],p['now'])**2 for p in J],weights=[p['w'] for p in J])),1))
    for s in SIZES:
        A=np.zeros((TRIALS,1+len(F)))
        for q in range(TRIALS):
            data=[];Q=[]
            for p in J:
                e=np.zeros(p['n']);sd=np.zeros(p['n']);mu=np.zeros(p['n'])
                for j in range(p['n']):
                    if j!=p['now']:b=p['bin'][j];e[j]=s*rng.choice(u.GRID,p=f[b]);mu[j]=s*mean[b];e[j]-=mu[j]*CAPPED;mu[j]*=1-CAPPED;sd[j]=s*var[b]**.5
                T=cal*p['gap']+e;T[p['now']]=0;r=(p['d']-p['d'].mean(1,keepdims=True))*(8/7)**.5;d=r[:,rng.integers(0,8,8)]*rng.choice([-1,1],8)+T[:,None];data.append(d)
                z=dict(p);z['d']=d;Q.append(z)
                for i,g in enumerate(F):
                    k=cal*p['gap']+mu+g*(e-mu)+(g*(1-g))**.5*sd*rng.standard_normal(p['n']);k[p['now']]=0;A[q,1+i]+=M*p['w']*T[int(np.argmax(k))]
            A[q,0]=M*shown(Q,cal,np.maximum(t.sizes(Q,cal),0),data)
        tot[s]+=A;L.append(f'{lo} to {hi},{s},'+','.join(f'{x:.2f}' for x in A.mean(0)))
w=[]
for s in SIZES:
    a=tot[s].mean(0);sd=tot[s][:,0].std(ddof=1);se=(sd**2+4.16**2)**.5;w.append(np.exp(-.5*((real-a[0])/4.16)**2));L.append(f'all,{s},'+','.join(f'{x:.2f}' for x in a))
w=np.array(w)/sum(w);g=sum(x*tot[s].mean(0) for x,s in zip(w,SIZES));L.append('all,weighed,'+','.join(f'{x:.2f}' for x in g))
L.append('really shown,,%.2f,,,'%real);L.append('weights of the sizes,'+' '.join(f'{x:.2f}' for x in w)+',,,,');open(out,'w').write('\n'.join(L)+'\n');print('\n'.join(L))
