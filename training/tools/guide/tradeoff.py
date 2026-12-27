"""The tradeoff rule as a program. python3 tradeoff.py TAG first | pairs | read
pairs: finds them in TAG/all.bin and writes TAG/t-pairs.npy and TAG/t-all.bin, the boards to ask about. read: how each network chooses at 30, 40 and 50%, from TAG/t-NAME-RATE.bin"""
import sys
from feats import *
def allof(tag,boards,lands):
    a=np.fromfile(f'{tag}/{boards}',A);raw=np.fromfile(f'{tag}/{lands}','u1');off=np.zeros(len(a)+1,int);p=0;parts=[]
    for i in range(len(a)):
        n=int(raw[p:p+4].view('i4')[0]);p+=4;parts.append(raw[p:p+n*L.itemsize]);p+=n*L.itemsize;off[i+1]=off[i]+n
    return a,off,np.concatenate(parts).view(L)
def find(a,off,land):
    n=len(a);idx=np.repeat(np.arange(n),np.diff(off));b=F(a['rows']);f=F(land['rows']);X=feats(f,b,idx,land);ln=land['lines'].astype(int);ng=f.gaps-b.gaps[idx];fin=land['fin']>0
    even=np.abs(np.diff(f.h[:,:9],axis=1)).sum(1)+6*X['pits 3+ deep'];trick=np.maximum.reduceat(ln,off[:-1])==4
    burn=(ln>=2)&(ln<4)&~fin&(ng<=0);wait=(ln==0)&~fin&(ng<=0)&(X['column 10']==0)&~(f.h[:,8]>b.h[idx,8]) # a wait that builds on column 9 isn't one
    P=[]
    for i in np.where((b.gaps==0)&~trick&(b.run>=4)&(b.top>=10))[0]: # tidy, four rows ready, no trick on offer, ten high
        r=np.arange(off[i],off[i+1]);x=r[burn[r]];y=r[wait[r]]
        if len(x)and len(y):
            x=x[even[x].argmin()];y=y[even[y].argmin()]
            if even[y]>=even[x]+2:P.append((i,x,y))      # waiting leaves it at least 2 rougher
    return np.array(P)
if __name__=='__main__':
    tag,what=sys.argv[1:3]
    if what=='first': # keep only the boards that can count, to save listing the rest
        a=np.fromfile(f'{tag}/all.bin',A);b=F(a['rows']);np.savetxt(f'{tag}/boards.txt',[len(a)],'%d');k=(b.gaps==0)&(b.run>=4)&(b.top>=10);print(k.sum(),'of',len(a),'boards');a[k].tofile(f'{tag}/some.bin')
    elif what=='pairs':
        a,off,land=allof(tag,'some.bin','land.bin');P=find(a,off,land);print(len(P),'pairs on',len(a),'boards');P=P[np.random.default_rng(7).permutation(len(P))[:1500]];a[P[:,0]].tofile(f'{tag}/t-all.bin');np.save(f'{tag}/t-pairs.npy',np.stack([P[:,0],P[:,1]-off[P[:,0]],P[:,2]-off[P[:,0]]],1))
    else:
        a,off,land=allof(tag,'t-all.bin','t-land.bin');P=np.load(f'{tag}/t-pairs.npy');x=off[:-1]+P[:,1];y=off[:-1]+P[:,2];head=np.zeros(off[-1]*3+len(a),bool);head[off[:-1]*3+np.arange(len(a))]=True;import os
        D={}
        for r in(30,40,50):
            for k in 'ABCDEFG':
                q=f'{tag}/t-{k}-{r}.bin'
                if os.path.exists(q):
                    v=np.fromfile(q,'f4')[~head].reshape(-1,3)[:,1];D[k,r]=v[x]-v[y];w=D[k,r]>0;best=np.array([v[s:e].max() for s,e in zip(off[:-1],off[1:])]);print(r,k,f'burn {100*w.mean():.1f} ± {100*(w.mean()*(1-w.mean())/len(w))**.5:.1f}%  median margin {np.median(D[k,r]):+.3f} tricks. its own pick is the burn {100*(best==v[x]).mean():.0f}%, the wait {100*(best==v[y]).mean():.0f}%')
        K=[k for k in 'ABCDEFG' if (k,30) in D and (k,50) in D];s=np.stack([D[k,30]>0 for k in K]);g=np.stack([D[k,50]>0 for k in K]);m=len(K)-1
        print(len(P),'pairs. of',K,': at least',m,'go from burning at 30 to waiting at 50 on',f'{100*((s&~g).sum(0)>=m).mean():.1f}%, back on {100*((~s&g).sum(0)>=m).mean():.1f}%; any one network that changes goes that way',f'{100*(s&~g).sum()/((s!=g).sum()):.0f}%')
