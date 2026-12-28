"""Boards with a hole that may still be opened, for training and for judging (PLAN.md, "Can a network learn to open a hole?"). From training/.
  python3 tools/tenopenstarts.py good OUT GAMES...      good boards with no hole, 15 to 91 to come: OUT.claims and .boards for `tenrival slips`. GAMES: names of tools/tenrefit.sh's files, with .pair. Good: claimed at half or more of the median board without a hole with as many to come. EACH (40000) for each ten pieces
  python3 tools/tenopenstarts.py join OUT SEED PART...  one file for TEN_FROM. PART: SHARE:NAME, NAME.claims, .boards and .holes (src/tenholes.c); only boards with a hole that aren't provably lost. ROOM (200000) boards, drawn again where a part has too few
  python3 tools/tenopenstarts.py spots IN OUT           src/tenback.c's boards IN as OUT.claims and OUT.boards"""
import sys,os,glob,numpy as np
what,out=sys.argv[1:3];rng=np.random.default_rng(1)
def save(name,n,b):np.stack([n,0*n,0*n-1.],1).astype('<f4').tofile(name+'.claims');b.astype('<u2').tofile(name+'.boards')
if what=='good':
    each=int(os.environ.get('EACH',40000));N=[];B=[];V=[]
    for f in sys.argv[3:]:
        n=np.fromfile(f+'.claims','<f4').reshape(-1,3)[:,0].astype(int);b=np.fromfile(f+'.boards','<u2').reshape(-1,20);v=np.fromfile(f+'.pair','<f4').reshape(-1,5)[:,:2].max(1);k=(n>=15)&(n<=91);N.append(n[k]);B.append(b[k]);V.append(v[k])
    n,b,v=map(np.concatenate,(N,B,V));low=np.zeros(92)
    for k in range(15,92):low[k]=np.median(v[(n==k)&(v>1e-4)])/2
    ok=v>=low[n];take=[]
    for k in range(15,92,10):q=np.flatnonzero(ok&(n>=k)&(n<k+10));take.append(rng.permutation(q)[:each])
    t=np.concatenate(take);save(out,n[t],b[t]);print(len(n),'boards,',int(ok.sum()),'good,',len(t),'taken')
if what=='join':
    rng=np.random.default_rng(int(sys.argv[3]));room=int(os.environ.get('ROOM',200000));L=[]
    for p in sys.argv[4:]:
        s,f=p.split(':');n=np.fromfile(f+'.claims','<f4').reshape(-1,3)[:,0].astype(int);b=np.fromfile(f+'.boards','<u2').reshape(-1,20);h=np.fromfile(f+'.holes','u1').reshape(-1,4);k=np.flatnonzero((h[:,3]==1)&(n>=10)&(n<=90));m=int(float(s)*room);t=rng.choice(k,m,m>len(k));print(f.split('/')[-1],len(n),'boards,',len(k),'with a hole that could open,',m,'places');L.append(np.concatenate([n[t,None].astype('<u2'),b[t]],1))
    x=np.concatenate(L);rng.permutation(x).tofile(out)
if what=='spots':
    x=np.fromfile(sys.argv[2],'<i4').reshape(-1,28);n=x[:,2];raw=x[:,3:].copy().view('u1').reshape(len(x),100)
    for at in range(0,61,2):
        for ty in('<u2','<u4'):
            w=20*np.dtype(ty).itemsize
            if at+w<=100:
                r=raw[:,at:at+w].copy().view(ty).reshape(-1,20)
                if r.max()<1024 and r.any() and ((np.unpackbits(r.astype('<u2').view('u1'),axis=1).sum(1)+4*n)%40==0).all():save(sys.argv[3],n,r);print(len(n),'boards');sys.exit()
    raise SystemExit('no rows found')
