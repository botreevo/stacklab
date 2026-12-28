"""A second reading of src/tenlost.c, added after the first (RESULTS.md): the errors may lean one way. python3 tools/tenlost2.py OUT.csv FILE...
The spread of (landing less today's, over what the look said) is fitted as any shape on a grid, by EM, given each landing's own noise.
model: what perfect choices would gain with errors of that shape, from each board's own playouts. shown: picks by one half of the playouts with the shape fitted
on other boards, scored by the other half: a low figure that nothing here can raise."""
import sys,numpy as np
import tenlost as t
GRID=np.concatenate([np.arange(-2,-.5,.1),np.arange(-.5,.601,.02)]);rng=np.random.default_rng(2)
def noise(a,now):return max(np.delete(a,now,0).var(1,ddof=1).mean()/a.shape[1],1e-6)**.5
def lik(r,s):z=(r-GRID)/s;return np.exp(-.5*(z*z-(z*z).min()))
def rows(J,cal,half=None):
    out=[]
    for p in J:
        a=p['d'] if half is None else p['d'][:,half];s=noise(a,p['now']);m=a.mean(1)
        out.append([(p['bin'][j],p['w'],lik(m[j]-cal*p['gap'][j],s)) for j in range(p['n']) if j!=p['now']])
    return out
def shape(R):
    f=[]
    for b in range(len(t.BIN)+1):
        x=[(w,l) for r in R for c,w,l in r if c==b];w=np.array([q[0] for q in x]);L=np.stack([q[1] for q in x]);g=np.ones(len(GRID))/len(GRID)
        for _ in range(150):q=L*g;q/=q.sum(1,keepdims=True);g=(w[:,None]*q).sum(0)/w.sum()
        f.append(g)
    return f
def gains(J,R,f,cal): # mean over 200 draws of the best landing's lead on today's
    out=[]
    for p,r in zip(J,R):
        o=[j for j in range(p['n']) if j!=p['now']];top=np.zeros(200)
        for j,(b,_,l) in zip(o,r):
            c=np.cumsum(l*f[b]);top=np.maximum(top,cal*p['gap'][j]+GRID[np.minimum(np.searchsorted(c,rng.random(200)*c[-1]),len(GRID)-1)])
        out.append(top.mean())
    return np.array(out)
def shown(J,f,cal):
    out=[]
    for p in J:
        o=[j for j in range(p['n']) if j!=p['now']];g=0
        for A,B in((slice(0,4),slice(4,8)),(slice(4,8),slice(0,4))):
            r=rows([p],cal,A)[0];m=[cal*p['gap'][j]+(l*f[b]*GRID).sum()/(l*f[b]).sum() for j,(b,_,l) in zip(o,r)];k=int(np.argmax(m))
            if m[k]>0:g+=p['d'][o[k]][B].mean()/2
        out.append(g)
    return np.array(out)
if __name__=='__main__':
    out=sys.argv[1];P=t.load(sys.argv[2:]);T=[]
    for (lo,hi),S in t.prepare(P):
        m=hi-lo+1
        for p in S:p['model']=p['shown']=0.;p['moves']=m/sum(q['w'] for q in S)
        def run(S):
            J=[p for p in S if p['n']>1];cal=t.calibrate(J);R=rows(J,cal);return J,cal,R,shape(R)
        J,cal,R,f=run(S);g=gains(J,R,f,cal);W=sum(p['w'] for p in S)
        for p,x in zip(J,g):p['model']=x
        for h in(0,1):
            _,c2,_,f2=run([p for p in S if p['k']//5%2!=h]);H=[p for p in J if p['k']//5%2==h]
            for p,x in zip(H,shown(H,f2,c2)):p['shown']=x
        b=[]
        for _ in range(100):
            s=[S[i] for i in rng.integers(0,len(S),len(S))];jj,c,r,ff=run(s);b.append(100*m*sum(p['w']*x for p,x in zip(jj,gains(jj,r,ff,c)))/sum(p['w'] for p in s))
        sh=np.array([p['w']*p['shown'] for p in S]);se=100*m*np.std(sh)*len(S)**.5/W
        T.append(((lo,hi),100*m*sum(p['w']*p['model'] for p in S)/W,np.std(b),100*m*sh.sum()/W,se))
    L=['stretch,model,model_se,shown,shown_se,model_a_move,model_a_move_se']
    for s,a,b,c,d in T:n=s[1]-s[0]+1;L.append(f'{s[0]} to {s[1]},{a:.2f},{b:.2f},{c:.2f},{d:.2f},{a/n:.3f},{b/n:.3f}')
    q=lambda i:sum(x[i]**2 for x in T)**.5
    L.append(f'all,{sum(x[1] for x in T):.2f},{q(2):.2f},{sum(x[3] for x in T):.2f},{q(4):.2f},,');open(out,'w').write('\n'.join(L)+'\n');print('\n'.join(L))
