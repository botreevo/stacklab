"""Which length of playout finds what the search has wrong, at equal time (PLAN.md, "What lessons would teach what a deep search doesn't already see?", step 2)
   RIGHT=runs-ten/lost/right.csv python3 tools/tenfar.py LANDINGS FOLDER cand LESSONS...    the first three as tools/tenleft.py's, LESSONS: src/tenfar.c's lines
   On a board, e is what the 1,600 playouts say is wrong with the search's gaps and s what a lesson says. Worth: cov(e,s)^2 / (var(e) (var(s) + noise)), with noise that of as many playouts as take the time of 8 of 6 pieces. The two sets of playouts are separate, and variances are products of separate groups, so no noise is in them."""
import sys,numpy as np
files=sys.argv[4:];sys.argv=sys.argv[:4];sys.path.insert(0,'tools');import tenleft as A
NAME=A.names[0];L=(6,12,18,24,99);G=A.G;D={};EACH=int(__import__('os').environ.get('EACH',8))
for f in files:
    for l in open(f):x=l.split(',');D[int(x[0]),int(x[2]),int(x[3])]=np.array(x[4:],float)
P=[p for p in A.P if all((p['k'],j,q) in D for j in p['at'] for q in L)];n=len(P);W=np.array([p['w'] for p in P]);C=np.zeros((n,5));S=np.zeros((n,5));N=np.zeros((n,5));T=np.zeros((n,5));E=np.zeros(n);LE=np.zeros((n,5))
cross=lambda d:((d.sum(1)**2-(d*d).sum(1))/(G*(G-1))).mean()
for i,q in enumerate(L):
    for lo,hi in A.T.ST:
        J=[k for k in range(n) if P[k]['st']==(lo,hi)];z={k:np.array([D[P[k]['k'],j,q][1:] for j in P[k]['at']]) for k in J};w={k:P[k]['w']/P[k]['v'] for k in J}
        f=sum(w[k]*P[k]['y'].mean() for k in J)/sum(w[k]*z[k].mean() for k in J)
        for k in J:
            p=P[k];c=lambda d:d-d.mean(0);v=p[NAME,3][:,None];y=c(p['y'])/p['size'];x=f*c(z[k])/p['size'];u=c(v)/p['size'];e=u-y;s=u-x
            C[k,i]=(e.mean(1)*s.mean(1)).mean();S[k,i]=cross(s);N[k,i]=EACH*x.var(1,ddof=1).mean();T[k,i]=np.mean([D[p['k'],j,q][0] for j in p['at']]);E[k]=cross(e);LE[k,i]=cross(np.concatenate([x-y.mean(1)[:,None]],1))-y.var(1,ddof=1).mean()/G
def figures(i):
    w=W[i][:,None];a=lambda x:(w*x[i]).sum(0)/w.sum();c,s,z,t=a(C),a(S),a(N),a(T);e=(W[i]*E[i]).sum()/W[i].sum();m=8*t[0]/t;return np.maximum(c,0)**2/(e*np.maximum(s+z/m,1e-12)),c/e,s,z,t,a(LE),e
odd=np.array([p['k']%2 for p in P]);R=np.random.default_rng(2)
def show(name,I):
    f=figures(I);B=np.array([figures(R.choice(I,len(I)))[0] for _ in range(4000)]);print(f'{name}: {len(I)} boards, error of the search {1e4*f[6]:.2f}');print('length,worth_percent,low,high,share_of_the_error_a_perfect_pupil_takes_off,error_of_the_lesson,noise_a_playout,ms')
    for j,q in enumerate(L):print(q if q<99 else 'end',*(f'{x:.3f}' for x in(100*f[0][j],*np.percentile(100*B[:,j],(2.5,97.5)),1-f[5][j]/f[6],1e4*f[5][j],1e4*f[3][j],1e3*f[4][j])),sep=',')
    return f[0],B
if __name__=='__main__':
    a,_=show('even boards, to choose on',np.flatnonzero(odd==0));j=1+int(np.argmax(a[1:]));print('chosen:',L[j])
    b,B=show('odd boards, to read',np.flatnonzero(odd==1));d=B[:,j]-B[:,0];print(f'{L[j]} against 6 there: {b[j]/b[0]:.2f} times ({np.percentile(B[:,j]/B[:,0],2.5):.2f} to {np.percentile(B[:,j]/B[:,0],97.5):.2f}), ahead by {(b[j]-b[0])/d.std():.1f} errors')
    show('all, for information',np.arange(n))
