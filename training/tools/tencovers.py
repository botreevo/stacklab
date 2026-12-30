"""Boards with a covered well, for training games to start on (TENFROM=1 in src/zen.c):   python3 tools/tencovers.py OUT GAMES.claims...     each with its .boards, from src/tenplay.c
Four rows full but for one column c (1 to 9) are put under boards of real games, so pieces to come drop by 9 (8 if column 10 is open there too) and as many Tetrises are still to make. KIND, a share of the boards:
  35% tidy: four more rows ready for a trick on the right between them, and column c empty all the way up above those, so that one trick opens the well
  30% any: whatever board is on top, open or not
  25% two: as any, but the four rows lack column 10 as well
  10% open: column c empty all the way up, as it is just after the trick
Real boards need a chance of ten over LOW (.1) of what the best tenth with as many to come have. No scores or moves are given, only the boards. N (120000) of them, 12 or more to come, no higher than 17 rows. SHOW=k prints k of each kind."""
import os,sys
import numpy as np
low,N,show=float(os.environ.get('LOW',.1)),int(os.environ.get('N',120000)),int(os.environ.get('SHOW',0));C=[];B=[]
for f in sys.argv[2:]:
    c=np.fromfile(f,'<f4').reshape(-1,3);b=np.fromfile(f[:-7]+'.boards','<u2').reshape(-1,20);assert len(c)==len(b);C.append(c[:,:2]);B.append(b)
c,b=np.concatenate(C),np.concatenate(B);n=np.floor(c[:,0]).astype(int);r=np.zeros(len(n))
for k in range(20,101):
    q=n==k
    if q.sum()>20:r[q]=c[q,1]/max(np.quantile(c[q,1],.9),1e-30)
ok=(r>=low)&(n>=20);n,b=n[ok],b[ok];n=np.r_[n,np.full(len(n)//50,100)];b=np.r_[b,np.zeros((len(n)-len(b),20),'<u2')] # and the empty board
b=b[:,::-1] if (b[:,0]!=0).mean()<(b[:,19]!=0).mean() else b # from the floor up here
h=(b!=0).sum(1);rng=np.random.default_rng(1);col=[1<<(10-x) for x in range(1,11)];full=1023;every=np.bitwise_or.reduce(b,1);out=[]
for kind,part in (('tidy',.35),('any',.3),('two',.25),('open',.1)):
    for x in range(1,10):
        m=col[x-1];put=[full&~m&~(1 if kind=='two' else 0)]*4+([full&~1]*4 if kind=='tidy' else []);less=sum(bin(p).count('1') for p in put)//4
        q=np.flatnonzero((n-less>=12)&(h+len(put)<=17)&(((every&m)==0) if kind in('tidy','open') else (h>0)));t=rng.choice(q,round(N*part/9))
        o=np.concatenate([np.tile(np.array(put,'<u2'),(len(t),1)),b[t]],1)[:,:20];out.append(np.concatenate([(n[t]-less)[:,None],o[:,::-1]],1).astype('<u2'))
        print(f'{kind} {x}: {len(q)} real boards to put them under, {len(np.unique(t))} used, {np.median(n[t]-less):.0f} to come')
        for i in range(show if x in (4,) else 0):print(n[t[i]]-less,'to come');print('\n'.join(format(v,'010b').replace('0','.') for v in o[i][::-1] if v))
o=rng.permutation(np.concatenate(out));cells=np.unpackbits(np.ascontiguousarray(o[:,1:]).view('u1'),axis=1).sum(1);assert ((cells+4*o[:,0].astype(int))%40==0).all();o.tofile(sys.argv[1]);print(len(o),'boards')
