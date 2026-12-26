"""Boards from the middle of real games, for training games to start on (TENFROM=1 in src/zen.c):   python3 tools/tenstarts.py OUT GAMES.claims...     each with its .boards, from src/tenplay.c
Pieces to come 20 to 89. A board is taken if the player's own chance of ten there is between LOW (.05) and HIGH (.75) of what the best tenth of boards with as many to come have. As many from each ten pieces, EACH (40000)."""
import os,sys
import numpy as np
low,high,each=float(os.environ.get('LOW',.05)),float(os.environ.get('HIGH',.75)),int(os.environ.get('EACH',40000));C=[];B=[]
for f in sys.argv[2:]:
    c=np.fromfile(f,'<f4').reshape(-1,3);b=np.fromfile(f[:-7]+'.boards','<u2').reshape(-1,20);assert len(c)==len(b);k=(c[:,0]>=20)&(c[:,0]<90);C.append(c[k,:2]);B.append(b[k])
c,b=np.concatenate(C),np.concatenate(B);n=c[:,0].astype(int);r=np.zeros(len(n))
for k in range(20,90):q=n==k;r[q]=c[q,1]/np.quantile(c[q,1],.9)
ok=(r>=low)&(r<=high);assert ((np.unpackbits(b.view('u1'),axis=1).sum(1)+4*n)%40==0).all();rng=np.random.default_rng(1);take=[]
for k in range(20,90,10):q=np.flatnonzero(ok&(n>=k)&(n<k+10));print(f'{k} to {k+9} to come: {((n>=k)&(n<k+10)).sum()} boards, {len(q)} in the band, {min(each,len(q))} taken');take.append(rng.permutation(q)[:each])
t=np.concatenate(take);np.concatenate([n[t,None].astype('<u2'),b[t].astype('<u2')],1).tofile(sys.argv[1]);print(len(t),'boards')
