"""Where the networks' choice changes with the trick rate. Loads TAG-rates"""
import sys,os
from feats import *
def loadr(tag,nets,rates):
    a=np.fromfile(f'{tag}/all.bin',A);raw=np.fromfile(f'{tag}/land.bin','u1');off=np.zeros(len(a)+1,int);p=0;parts=[]
    for i in range(len(a)):
        n=int(raw[p:p+4].view('i4')[0]);p+=4;parts.append(raw[p:p+n*L.itemsize]);p+=n*L.itemsize;off[i+1]=off[i]+n
    land=np.concatenate(parts).view(L);head=np.zeros(off[-1]*3+len(a),bool);head[off[:-1]*3+np.arange(len(a))]=True;V={}
    for k in nets:
        for r in rates:
            v=np.fromfile(f'{tag}/v-{k}-{r}.bin','f4');assert len(v)==len(head),(k,r);V[k,r]=v[~head].reshape(-1,3)
    return a,off,land,V
if __name__=='__main__':
    nets='ABDE';a,off,land,V=loadr('tr-rates',nets,(30,50));n=len(a);idx=np.repeat(np.arange(n),np.diff(off));b=F(a['rows']);f=F(land['rows']);ln=land['lines'].astype(int);ng=f.gaps-b.gaps[idx]
    best={k:np.array([off[i]+v[off[i]:off[i+1],1].argmax() for i in range(n)]) for k,v in V.items()}
    s=np.stack([best[k,30] for k in nets]);g=np.stack([best[k,50] for k in nets])
    print('boards',n,'pick changes 30 to 50, by network',np.round((s!=g).mean(1),3),'all change',round((s!=g).all(0).mean(),3))
    S=(s==s[0]).all(0);G=(g==g[0]).all(0);m=S&G&(s[0]!=g[0]);print('same pick at 30, same at 50, different',m.sum(),round(m.mean(),3))
    i=np.where(m)[0];x=s[0][i];y=g[0][i]
    from collections import Counter
    print('lines at 30, at 50',Counter(zip(ln[x].tolist(),ln[y].tolist())).most_common(12))
    print('new gaps 30/50',Counter(zip(np.clip(ng[x],-1,2).tolist(),np.clip(ng[y],-1,2).tolist())).most_common(8))
    t=(ln[x]>0)&(ln[x]<4)&(ln[y]==0);print('burn at 30, wait at 50',t.sum());j=i[t]
    for nme,z in(('top',b.top[j]),('gaps',b.gaps[j]),('ready',b.run[j]),('col10',b.h[j,9]),('lines',ln[x[t]]),('col9-10',b.h[j,8]-b.h[j,9])):print(nme,np.bincount(np.clip(z,0,16)))
    np.save('flip-boards.npy',np.stack([i,x,y],1))
