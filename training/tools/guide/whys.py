"""Why: what the seven pieces can do on the two boards of each pair. python3 whys.py TAG"""
import sys,subprocess,numpy as np
tag=sys.argv[1]
from feats import *
import os
a,off,land,V=load(tag)
def after(rows): # rows (k,20): for each of 7 pieces what it can do. returns dict of (k,7) bools
    k=len(rows);q=np.zeros(k*7,A);q['rows']=np.repeat(rows,7,0);q['piece']=np.tile(np.arange(7),k);q.tofile('w-in.bin');subprocess.run(['./ask-A','list','w-in.bin','w-out.bin'],check=True)
    raw=np.fromfile('w-out.bin','u1');o=np.zeros(k*7+1,int);p=0;parts=[]
    for i in range(k*7):
        n=int(raw[p:p+4].view('i4')[0]);p+=4;parts.append(raw[p:p+n*L.itemsize]);p+=n*L.itemsize;o[i+1]=o[i]+n
    ld=np.concatenate(parts).view(L);idx=np.repeat(np.arange(k*7),np.diff(o));b=F(q['rows']);f=F(ld['rows']);X=feats(f,b,idx,ld);own=feats(b,b,np.arange(k*7),dict(lines=np.zeros(k*7,int)))
    ng=f.gaps-b.gaps[idx];ok=(ld['fin']==0)&(ng<=0);ln=ld['lines'].astype(int);rough=lambda g:np.abs(np.diff(g.h[:,:9],axis=1)).sum(1)
    d=rough(f)-rough(b)[idx];slot=X['pits 3+ deep']>own['pits 3+ deep'][idx]
    any_=lambda m:np.bincount(idx,m,k*7).reshape(k,7)>0
    calm=ok&(ln==0)&(X['column 10']==0)&~slot
    return dict(place=any_(calm),smooth=any_(calm&(d<=0)),wait9=any_(calm&(f.h[:,8]==b.h[idx,8])),clear=any_(ok&(ln>0)&~slot),either=any_((calm|(ok&(ln>0)&~slot))),trick=any_(ln==4))
if __name__=='__main__':
  rng=np.random.default_rng(1)
  for r in ('low-beside','no-deep-slot','burn-opens-a-gap','burn-no-clean-place'):
    P=np.load(f'{tag}/pairs-{r}.npy');P=P[rng.permutation(len(P))[:3000]]
    x,y=after(land['rows'][P[:,1]]),after(land['rows'][P[:,2]])
    print(r,len(P))
    for k in x:print(f'   {k:7s} pieces of 7: better {x[k].sum(1).mean():.2f} other {y[k].sum(1).mean():.2f}  no piece-trouble (7 of 7) {100*(x[k].all(1)).mean():.0f}% v {100*(y[k].all(1)).mean():.0f}%  by piece',''.join(N),np.round(100*x[k].mean(0)).astype(int),np.round(100*y[k].mean(0)).astype(int))
