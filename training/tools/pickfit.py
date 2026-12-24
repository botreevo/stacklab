"""How far playouts are likely to move the gap between a landing and the search's own, for winplay.c: python tools/pickfit.py OUT KNOWN LABELS KNOWN_ROOM
In points of win share: gap ~ N(mu, s^2), and one playout's noise. KNOWN and KNOWN_ROOM are directories of `winplay known` on the deals of LABELS (from
winfit labels, same build) and of results/win/room.csv.gz (EVERY=10 LATE=0, built without SWIFT)."""
import csv, glob, gzip, os, sys
import numpy as np, torch


def known(d):
    out = {}
    for f in sorted(glob.glob(d + '/*.csv')):
        for r in csv.DictReader(open(f)):
            out.setdefault((int(r['start']), int(r['turn'])), []).append(r)
    return out


def room():
    P = {}
    for r in csv.DictReader(gzip.open(os.path.dirname(os.path.abspath(__file__)) + '/../results/win/room.csv.gz', 'rt')):
        if r['turn'] != '0':
            P.setdefault((int(r['start']), int(r['turn'])), []).append(r)
    return P


L=np.dtype([('start','i4'),('turn','i4'),('cand','u1'),('of','u1'),('lead','u1'),('k','u1'),('worth','f4'),('gap','f4'),('w','f4',(2,36)),('leaf',[('rows','u2',20),('l','i2'),('m','i2')],7)])
def feats(q,i):
    o,z=q[0],q[i];p=float(o['chance']);S=100*float(z['searched']);one=float(z['one']);kn=one>-1;one=max(-5,min(5,100*one)) if kn else 0
    return [1,np.log(p*(1-p)+.001),int(o['lines'])/130,np.log1p(abs(S)),kn,one,max(one,0),np.log1p(abs(one)),int(o['own_depth'])>1,int(o['own_depth'])>2,int(z['depth'])>1,z['quick']=='1',o['quick']=='1',int(z['height'])-int(o['height']),int(z['cleared'])-int(o['cleared']),int(o['lines'])<30,S]
if __name__=='__main__':
    K=known(sys.argv[2]);X=[];y=[];D=[];n=[]
    for f in sorted(glob.glob(sys.argv[3]+'/*.lab')):
        a=np.fromfile(f,L)
        if a['start'].min()>max(k[0] for k in K): break
        base=0
        for r in a:
            if r['cand']==0: base=r['worth'];continue
            q=K.get((int(r['start']),int(r['turn'])))
            if q is None: continue
            assert abs(float(q[r['cand']]['gap'])-r['gap'])<2e-5
            X.append(feats(q,r['cand']));y.append(100*(r['worth']-base));D.append(r['start'])
    X=np.array(X,np.float32);y=np.array(y,np.float32);D=np.array(D);print(X.shape,'gap sd',y.std())
    # sigma: from the room test's scored pairs
    KR=known(sys.argv[4]);P=room();A=[];B=[]
    for k,c in P.items():
        q=KR.get(k)
        if q is None: continue
        for r in c:
            i=int(r['cand'])
            if i and i<len(q) and r['scored']=='1' and float(r['gain_se'])>0 and abs(float(q[i]['gap'])-float(r['gap']))<2e-5: A.append(feats(q,i));B.append(np.log(100*float(r['gain_se'])*128**.5))
    A=np.array(A,np.float32);B=np.array(B,np.float32);A_=A[:,:16];w=np.linalg.solve(A_.T@A_+3*np.eye(16),A_.T@B);r=B-A_@w;print('log sigma: sd',B.std(),'left',r.std(),'n',len(B));sg=w.copy();sg[0]+=0
    T=torch.tensor;Xt=T(X);yt=T(y);ls=T(X[:,:16]@sg)
    held=T(D%5==0);m=torch.zeros(17,requires_grad=True);s=torch.zeros(16,requires_grad=True);nu=torch.zeros(1,requires_grad=True)
    spread=lambda l: .03+torch.exp(1.4-torch.nn.functional.softplus(1.4-l)) # .03 to about 4
    def nll(k):
        mu=Xt[k]@m;v=spread(Xt[k][:,:16]@s)**2+torch.exp(2*ls[k])/12
        return (.5*torch.log(v)+.5*(yt[k]-mu)**2/v).mean()+1e-3*(s[1:]**2).sum()+1e-3*(m[1:16]**2).sum()
    opt=torch.optim.LBFGS([m,s],max_iter=600,line_search_fn='strong_wolfe')
    def c(): opt.zero_grad();l=nll(~held);l.backward();return l
    opt.step(c);opt.step(c);print('nll fitted',float(nll(~held)),'held',float(nll(held)),'held with constant s, mu=S', end=' ')
    with torch.no_grad():
        mu=Xt@m;sd=spread(Xt[:,:16]@s);print('sd of gap: quantiles',np.quantile(sd.numpy(),[.05,.25,.5,.75,.95,.99]).round(2))
        for nm in ((sd<.3),(sd>=.3)&(sd<.6),(sd>=.6)&(sd<1),(sd>=1)&(sd<2),(sd>=2)):
            nm=nm&held
            if nm.sum()>50: print(int(nm.sum()),'guess sd %.2f, found %.2f'%(float((sd[nm]**2).mean()**.5),max(0,float(((yt[nm]-mu[nm])**2-torch.exp(2*ls[nm])/12).mean()))**.5),'mean gap guess %.2f found %.2f'%(float(mu[nm].mean()),float(yt[nm].mean())))
    names='1 logpq lines logS known one onepos logone own2 own3 alt2 quickalt quickown dheight dcleared late S'.split()
    for i,nm in enumerate(names): print('%-9s mu %+.3f  log s %+.3f  log sigma %+.3f'%(nm,float(m[i]),float(s[i]) if i<16 else 0,float(sg[i]) if i<16 else 0))
    np.savetxt(sys.argv[1],np.r_[m.detach().numpy(),s.detach().numpy(),sg][None],fmt='%.6g')
