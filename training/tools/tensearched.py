"""The chance to show for a player that searches: fits a multiple of the network's own chance to what that player goes on to do. For `chance` in app-luck/ten-luck.js.
ln(happens / network says), both with the game's ending in: a curve in pieces to come and ln(says) (tools/tenclaims.py's, down to 3 pieces), and with HEAD=1 also 64 weights on the network's last hidden layer.
python3 tools/tensearched.py fit WEIGHTS FIT_PREFIX OUT.json        penalties are chosen on halves by games; OUT holds both fits
python3 tools/tensearched.py test WEIGHTS TEST_PREFIX OUT.json BANDS.csv
python3 tools/tensearched.py sample WEIGHTS PREFIX OUT           for the average one piece ahead: picks boards with 3 to 22 to come, OUT.npz, and OUT-0.json to OUT-3.json for tools/tensahead.js, which writes OUT-0.txt ...
python3 tools/tensearched.py near OUT CURVE.json                  its curve, added to CURVE.json as "near". nearly OUT CURVE.json BANDS.csv: scores it, without a fit
Where tools/tensahead.js was run with COUNT, near leaves out the boards it counted, and nearly takes its number for them.
RENET=1: WEIGHTS is another network than the one whose chances the games hold, so its own are worked out.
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
BOARDS=[];GAMES=[] # of each board load kept: its rows, its game
def load(weights,prefix):
    w=read(weights);D,H,G=[],[],[]
    for f in sorted(glob.glob(prefix+'-*.csv'),key=lambda f:int(f.split('-')[-1][:-4])):
        d=np.fromfile(f[:-4]+'.claims','f4').reshape(-1,3).astype(float);b=np.fromfile(f[:-4]+'.boards','u2').reshape(-1,20);assert len(d)==len(b)
        k=(d[:,0]%1==0)&(d[:,0]>=3);four=np.array([bin(i).count("1") for i in range(1024)]);k&=(four[b].sum(1)+4*d[:,0]>40)|(d[:,0]>8);GAMES.append(np.cumsum(d[:,0]>=96)[k]+(len(G)<<20));d,b=d[k],b[k];h=[]
        for i in range(0,len(d),20000):
            x,ok,ob=hidden(w,b[i:i+20000],d[i:i+20000,0]);z=np.exp(np.clip(x@ok+ob[0],-8,10)-10);same=abs(z/d[i:i+20000,1]-1).max()<2e-3;assert same or os.environ.get('RENET');d[i:i+20000,1]=z;h.append(x.astype(np.float32))
        D.append(d);BOARDS.append(b);H.append(np.concatenate(h));G.append(np.full(len(d),len(G)))
    d=np.concatenate(D);d[:,1:]*=FACTOR;return d,np.concatenate(H),np.concatenate(G)
def fit(d,H,lam,ridge,wt=1): # quasi-Poisson; ridge None: the curve alone
    k,v=T.basis(d[:,0],d[:,1]);m=len(T.N)*len(T.L);q=0 if ridge is None else H.shape[1];w=np.zeros(m+q);w[:m]=.5;s=.05;P=np.zeros((m+q,m+q));P[:m,:m]=T.penalty(lam)
    if q:P[m:,m:]=np.eye(q)*ridge
    x,y=d[:,1]*wt,d[:,2]*wt;eta=lambda w:(w[k]*v).sum(0)+(H@w[m:] if q else 0);loss=lambda w:(lambda e:(x*np.exp(np.minimum(e,30))-y*e).sum()/s+w@P@w/2)(eta(w));l0=loss(w)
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
def gain(d,p,wt=1):return ((d[:,2]*np.log(p/d[:,1])-(p-d[:,1]))*wt).sum()/.05 # how much likelier the outcomes are than by the network alone
if __name__=='__main__':
    if sys.argv[1] in ('near','nearly'):
        what,out,js=sys.argv[1:4];z=np.load(out+'.npz');d,wt,G=z['d'].copy(),z['wt'],z['G'];J=json.load(open(js));a=np.empty(len(d))
        sure=np.zeros(len(d),int)
        for j in range(4):t=np.loadtxt(f'{out}-{j}.txt',ndmin=2);a[j::4]=t[:,0];sure[j::4]=t[:,1] if t.shape[1]>1 else 0
        old=d[:,1].copy();print(len(d),'boards,',(a<=0).sum(),'without a chance one piece ahead, which made',(d[a<=0,2]*wt[a<=0]).sum()/(d[:,2]*wt).sum(),'of all');k=a>0;k&=(what=='nearly')|(sure==0);d[:,1]=a;d,wt,G,old,sure=d[k],wt[k],G[k],old[k],sure[k]>0;T.N=np.array([3,4,5,6,7,8,9,10,12,17,25,38,55,75,100.])
        far=lambda:(lambda e:says(e,None,np.array(sum(J['curve'],[]))))(np.stack([d[:,0],old,d[:,2]],1))
        if what=='near':
            half=G%2==0;s={lam:sum(gain(d[~h],says(d[~h],None,fit(d[h],None,lam,None,wt[h])),wt[~h]) for h in (half,~half)) for lam in (1,10,100,1000)};lam=max(s,key=s.get);print(s);w=fit(d,None,lam,None,wt);J['near']=w.reshape(len(T.N),-1).round(3).tolist();json.dump(J,open(js,'w'));sys.exit()
        p=np.where(sure,d[:,1],says(d,None,np.array(sum(J['near'],[]))));q=far();print('counted out, or the network\'s own:',np.bincount(d[sure,0].astype(int)),'of',np.bincount(d[:,0].astype(int)));o=open(sys.argv[4],'w');o.write('pieces_from,pieces_to,shown_from,shown_to,boards,shown_percent,happens_percent,happens_over_shown,se,gain_over_board_only_per_1000,gain_se\n')
        for lo,hi in ((3,4),(5,6),(7,8),(9,11),(12,16),(17,20)):
            for l,h in ((0,1),(0,.003),(.003,.01),(.01,.03),(.03,.1),(.1,.3),(.3,1)):
                k=(d[:,0]>=lo)&(d[:,0]<=hi)&(p>=l)&((p<h)|(h==1))
                if k.sum()<100:continue
                P,Y,W=p[k],d[k,2],wt[k];r=(Y*W).sum()/(P*W).sum();se=np.sqrt((((Y-r*P)*W)**2).sum())/(P*W).sum();g=1000*(Y*np.log(P/q[k])-(P-q[k]));m=(g*W).sum()/W.sum();line=[lo,hi,l,h,int(k.sum())]+['%.4g'%v for v in (100*(P*W).sum()/W.sum(),100*(Y*W).sum()/W.sum(),r,se,m,np.sqrt((((g-m)*W)**2).sum())/W.sum())]
                o.write(','.join(map(str,line))+'\n');print(*line,'<-- off' if abs(r-1)>3*se else '')
        sys.exit()
    what,weights,prefix,out=sys.argv[1:5];d,H,G=load(weights,prefix);print(len(d),'boards from',G.max()+1,'files',flush=True)
    if what=='sample':
        b=np.concatenate(BOARDS);r=np.random.default_rng(5);p=[];four=np.array([bin(i).count("1") for i in range(1024)]);wt=np.zeros(len(d))
        for k,m in ((d[:,1]>.002,100000),(d[:,1]<=.002,40000)):
            k=np.flatnonzero(k&(d[:,0]<=22));m=min(m,len(k));wt[k]=len(k)/m;p.append(r.choice(k,m,replace=False));print(len(k),'boards, picked',m)
        p=r.permutation(np.concatenate(p));np.savez(out+'.npz',d=d[p],G=G[p],wt=wt[p])
        for j in range(4):open(f'{out}-{j}.json','w').write(''.join(json.dumps(dict(board=b[i].tolist(),left=int(d[i,0]),tetrises=int(10-(four[b[i]].sum()+4*d[i,0])//40)))+'\n' for i in p[j::4]))
    elif what=='fit':
        mid,sd=H.mean(0),H.std(0)+1e-6;Z=(H-mid)/sd;half=G%2==0;best={}
        if os.environ.get('CHOSEN'):x,y=map(float,os.environ['CHOSEN'].split(','));best={None:(0,x,None),'head':(0,x,y)} # penalties chosen before
        for ridge in () if best else (None,100,1000,10000):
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
            for lo,hi,a,b,c,q,s,h,r,z in T.table(e,p/12.25,np.concatenate(GAMES)):
                o.writerow([name,lo,hi,a,min(b,1),c]+['%.4g'%(100*v) for v in (q,s,h)]+['%.3f'%r,'%.3f'%z])
                if b-a>8 or abs(r-1)>3*z:print(lo,hi,a,b,c,'network %.3f shows %.3f happens %.3f'%(100*q,100*s,100*h),'%.3f +- %.3f'%(r,z),'<-- off' if abs(r-1)>3*z else '')
