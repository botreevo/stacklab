"""Counting from 9 to come, and the refitted near curve: how far shown numbers move (PLAN.md, "Two small changes to the live %"). python3 tools/tennine.py FOLDER, as tools/tencap.py, with nine-SAMPLE-J.txt by tools/tennine.js."""
import json,os,sys
os.environ['RENET']='1';sys.path[:0]=['tools','app'];import numpy as np,tensearched as X
D=sys.argv[1]+'/';P=np.array(json.load(open('app-luck/ten-parts.json'))['shown']['near']).ravel();R=np.array(json.load(open(D+'curves.json'))['old']['near']).ravel()
for nm,s in(('strong',D+'b/near/test'),('untidy',D+'untidy')):
    z=np.load(s+'.npz');d=z['d'];w=z['wt'];a=np.empty(len(d));f=np.zeros(len(d),int);C=np.full(len(d),np.nan);M=np.zeros(len(d),int)
    for j in range(4):
        t=np.loadtxt(f'{s}-old-{j}.txt',ndmin=2);a[j::4]=t[:,0];f[j::4]=t[:,1];I=np.arange(j,len(d),4)
        for l in open(f'{D}nine-{os.path.basename(s)}-{j}.txt'):i,m,c,_=l.split();C[I[int(i)]]=float(c);M[I[int(i)]]=int(m)
    n=d[:,0];x=np.stack([n,np.maximum(a,1e-12)],1);p=X.says(x,None,P)*(a>0);r=X.says(x,None,R)*(a>0);use=f==0
    def note(a,b):return (abs(a-b)>=.01)&(abs(a-b)>=.1*np.maximum(a,b))
    k=use&(n==9)&(C>=0);W=w;big=k&(np.maximum(p,C)>=.01);print(nm,'9 to come: counted',W[k].sum()/W[use&(n==9)&(M<4)].sum(),'of those with 2 or 3 to make;',big.sum(),'boards with 1%%+, noticeable moves by weight %.3f, unweighted %.3f'%(W[big&note(p,C)].sum()/W[big].sum(),note(p,C)[big].mean()))
    print('   share of all boards at 9 that are 1%%+: %.3f'%(W[big].sum()/W[use&(n==9)].sum()))
    for lo,hi in((.01,.03),(.03,.1),(.1,.3),(.3,1.01)):
        q=k&(p>=lo)&(p<hi)
        if q.sum()<20:continue
        o=np.argsort(C[q]);cw=np.cumsum(W[q][o])/W[q].sum();print('   shows %4.1f%% on average: truth %.1f%%, 10 to 90%% of boards %.1f to %.1f%%; refit shows %.1f%% (%d)'%(100*(p*W)[q].sum()/W[q].sum(),100*(C*W)[q].sum()/W[q].sum(),*(100*C[q][o][np.searchsorted(cw,v)] for v in(.1,.9)),100*(r*W)[q].sum()/W[q].sum(),q.sum()))
    e=lambda v,b:np.exp(np.sqrt((W[b]*np.log(np.maximum(v[b],1e-6)/np.maximum(C[b],1e-6))**2)[C[b]>0].sum()/W[b][C[b]>0].sum()));b=k&(C>=.01);print('   typical factor off, truth 1%%+: shown now %.2f, refit %.2f'%(e(p,b),e(r,b)))
    # wrongly shown on dead boards
    q=k&(C==0)&(p>=.01);print('   1%%+ shown where the truth is 0: %.4f of the 1%%+ shown'%(W[q].sum()/W[k&(p>=.01)].sum()))
    y=d[:,2];g=z['G'].astype(int)
    for lo,hi in((9,9),(10,10),(10,20),(11,20),(9,20)):
        b=use&(n>=lo)&(n<=hi);bb=b&(np.maximum(p,r)>=.01);v=np.bincount(g[b],((y*np.log(np.maximum(r,1e-7)/np.maximum(p,1e-7))-(r-p))*w)[b],100);t=(y*w)[b].sum()
        print('   refit, %d to %d: likelier by %+.3f ± %.3f; noticeable %.4f of the 1%%+; typical move %.3f of itself, largest %.1f points'%(lo,hi,100*v.sum()/t,100*np.sqrt(((v-v.mean())**2).sum()*100/99)/t,W[bb&note(p,r)].sum()/W[bb].sum(),np.sum(W[bb]*abs(r-p)[bb]/np.maximum(p,r)[bb])/W[bb].sum(),100*abs(r-p)[bb].max()))
