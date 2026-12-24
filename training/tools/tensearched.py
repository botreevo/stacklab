"""The chance to show for a player that searches: fits a multiple of the network's own chance to what that player goes on to do. For `chance` in app-luck/ten-luck.js.
ln(happens / network says), both with the game's ending in: a curve in pieces to come and ln(says) (tools/tenclaims.py's, down to 3 pieces), and with HEAD=1 also 64 weights on the network's last hidden layer.
python3 tools/tensearched.py fit WEIGHTS FIT_PREFIX OUT.json        penalties are chosen on halves by games; OUT holds both fits
python3 tools/tensearched.py test WEIGHTS TEST_PREFIX OUT.json BANDS.csv
Games: PREFIX-0, -1 ... each .claims and .boards from src/tenplay.c, KIND=1 DEPTH=8 SAYS=8 and the search's settings."""
import sys,glob,json,os
import numpy as np
sys.path[:0]=[os.path.dirname(os.path.abspath(__file__)),os.path.dirname(os.path.abspath(__file__))+'/../app'];os.environ.setdefault('FIT','');os.environ.setdefault('TEST','')
import tenclaims as T
from export import read
T.N=np.array([3,4,5,6,7,8,9,10,12,17,25,38,55,75,100.]);FACTOR=12.25
def hidden(w,b,n): # the last hidden layer, 64 numbers a board
    act=lambda x:np.where(x>0,x,.05*x);ck,cb,rk,rb,lk,lb,d1,b1,d2,b2,ok,ob=[np.asarray(a,np.float32) for a in w];ck=ck.reshape(12,16);rk=rk.reshape(160,24);lk=lk.reshape(18,16,16)
    pat=np.array([[p>>11-i&1 for i in range(12)] for p in range(4096)],np.float32);seen=act(pat@ck+cb).astype(np.float32);line=np.full((len(b),21),4095,np.int64);line[:,:20]=2049|b.astype(np.int64)<<1
    p=np.zeros((len(b),18,10),np.int64)
    for r in range(4):
        for j in range(10):p[:,:,j]|=(line[:,r:r+18]>>9-j&7)<<9-3*r
    a=seen[p];r=act(a.reshape(len(b),18,160)@rk+rb).reshape(len(b),432);c=act(np.einsum('nyjk,ykm->njm',a,lk,optimize=True)+lb).reshape(len(b),160)
    t=13*np.log(1+n)/np.log(341);clock=np.stack([np.exp(-(j-t)**2/2) for j in range(14)]+[n/340],1).astype(np.float32)
    h=act(np.concatenate([r,c,clock],1)@d1+b1);return act(h@d2+b2)+h,ok.ravel(),ob
def load(weights,prefix):
    w=read(weights);D,H,G=[],[],[]
    for f in sorted(glob.glob(prefix+'-*.csv'),key=lambda f:int(f.split('-')[-1][:-4])):
        d=np.fromfile(f[:-4]+'.claims','f4').reshape(-1,3).astype(float);b=np.fromfile(f[:-4]+'.boards','u2').reshape(-1,20);assert len(d)==len(b)
        k=(d[:,0]%1==0)&(d[:,0]>=3);four=np.array([bin(i).count("1") for i in range(1024)]);k&=(four[b].sum(1)+4*d[:,0]>40)|(d[:,0]>8);d,b=d[k],b[k];h=[]
        for i in range(0,len(d),20000):
            x,ok,ob=hidden(w,b[i:i+20000],d[i:i+20000,0]);z=np.exp(np.clip(x@ok+ob[0],-8,10)-10);assert abs(z/d[i:i+20000,1]-1).max()<2e-3,abs(z/d[i:i+20000,1]-1).max();h.append(x.astype(np.float32))
        D.append(d);H.append(np.concatenate(h));G.append(np.full(len(d),len(G)))
    d=np.concatenate(D);d[:,1:]*=FACTOR;return d,np.concatenate(H),np.concatenate(G)
def fit(d,H,lam,ridge): # quasi-Poisson; ridge None: the curve alone
    k,v=T.basis(d[:,0],d[:,1]);m=len(T.N)*len(T.L);q=0 if ridge is None else H.shape[1];w=np.zeros(m+q);w[:m]=.5;s=.05;P=np.zeros((m+q,m+q));P[:m,:m]=T.penalty(lam)
    if q:P[m:,m:]=np.eye(q)*ridge
    x,y=d[:,1],d[:,2];eta=lambda w:(w[k]*v).sum(0)+(H@w[m:] if q else 0);loss=lambda w:(lambda e:(x*np.exp(np.minimum(e,30))-y*e).sum()/s+w@P@w/2)(eta(w));l0=loss(w)
    for _ in range(60):
        mu=x*np.exp(np.minimum(eta(w),30));r=(mu-y)/s;g=P@w;C=P.copy();a=mu/s
        for i in range(4):
            g[:m]+=np.bincount(k[i],v[i]*r,m)
            for j in range(4):C[:m,:m]+=np.bincount(k[i]*m+k[j],v[i]*v[j]*a,m*m).reshape(m,m)
        if q:
            g[m:]+=H.T@r;A=H*np.sqrt(a)[:,None];C[m:,m:]+=A.T@A
            for i in range(4):
                o=np.argsort(k[i],kind='stable');kk=k[i][o];cut=np.flatnonzero(np.diff(kk,prepend=-1));B=np.add.reduceat(H[o]*(v[i]*a)[o,None],cut,0);C[kk[cut],m:]+=B;C[m:,kk[cut]]+=B.T
        step=np.linalg.solve(C,-g);t=min(1.,3/abs(step).max())
        while not (l1:=loss(w+t*step))<=l0 and t>1e-9:t/=2
        w=w+t*step
        if l0-l1<1e-4:break
        l0=l1
    return w
def says(d,H,w):
    k,v=T.basis(d[:,0],d[:,1]);m=len(T.N)*len(T.L);return np.minimum(1,d[:,1]*np.exp((w[k]*v).sum(0)+(H@w[m:] if len(w)>m else 0)))
def gain(d,p):return (d[:,2]*np.log(p/d[:,1])-(p-d[:,1])).sum()/.05 # how much likelier the outcomes are than by the network alone
if __name__=='__main__':
    what,weights,prefix,out=sys.argv[1:5];d,H,G=load(weights,prefix);print(len(d),'boards from',G.max()+1,'files',flush=True)
    if what=='fit':
        mid,sd=H.mean(0),H.std(0)+1e-6;Z=(H-mid)/sd;half=G%2==0;best={}
        for ridge in (None,10,100,1000,10000):
            for lam in ((1,10,100) if ridge is None else (best[None][1],)):
                s=0
                for a in (half,~half):s+=gain(d[~a],says(d[~a],Z[~a],fit(d[a],Z[a],lam,ridge)))
                print('ridge',ridge,'penalty',lam,'on the other half %.1f'%s,flush=True);key=None if ridge is None else 'head'
                if key not in best or s>best[key][0]:best[key]=(s,lam,ridge)
        J=dict(left=T.N.tolist(),ln=T.L.tolist(),head_wins=bool(best['head'][0]>best[None][0]))
        for key in (None,'head'):
            w=fit(d,Z,best[key][1],best[key][2]);m=len(T.N)*len(T.L);J['curve' if key is None else 'head_curve']=w[:m].reshape(len(T.N),-1).round(3).tolist()
            if key:J['head']=(w[m:]/sd).tolist();J['base']=float(-(w[m:]/sd)@mid)
        json.dump(J,open(out,'w'));print(best)
    else:
        J=json.load(open(out));import csv;o=csv.writer(open(sys.argv[5],'w'),lineterminator='\n');o.writerow('fit pieces_from pieces_to shown_from shown_to boards network_percent shown_percent happens_percent happens_over_shown se'.split())
        for name in ('curve','head'):
            p=says(d,H,np.array(sum(J[name if name=='curve' else 'head_curve'],[]))) if name=='curve' else np.minimum(1,says(d,H,np.array(sum(J['head_curve'],[])+J['head']))*np.exp(J['base']));print(name,'better than the network by %.1f'%gain(d,p));e=d.copy();e[:,1:]/=12.25
            for lo,hi,a,b,c,q,s,h,r,z in T.table(e,p/12.25):
                o.writerow([name,lo,hi,a,min(b,1),c]+['%.4g'%(100*v) for v in (q,s,h)]+['%.3f'%r,'%.3f'%z])
                if b-a>8 or abs(r-1)>3*z:print(lo,hi,a,b,c,'network %.3f shows %.3f happens %.3f'%(100*q,100*s,100*h),'%.3f +- %.3f'%(r,z),'<-- off' if abs(r-1)>3*z else '')
