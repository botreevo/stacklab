"""A network that keeps its open column on the left judges the rules' test pairs in a mirror. python3 leftside.py TAG MODEL PRICE BOARDS   needs ./ask-L, built by leftside.sh for its shape"""
import sys,subprocess
from lib import *
tag,model,price,most=sys.argv[1:5];a=np.fromfile(f'{tag}/all.bin',A);off=np.zeros(len(a)+1,int);raw=np.fromfile(f'{tag}/land.bin','u1');p=0;parts=[]
for i in range(len(a)):
    n=int(raw[p:p+4].view('i4')[0]);p+=4;parts.append(raw[p:p+n*L.itemsize]);p+=n*L.itemsize;off[i+1]=off[i]+n
land=np.concatenate(parts).view(L);flip=lambda r:(cells(r)[...,::-1]*BITS).sum(-1).astype('u2');sw=np.array([0,1,3,2,5,4,6],'u1')
rules={k:np.load(f'{tag}/pairs-{k}.npy')[:int(most)] for k in('low-beside','tidy-wait','no-deep-slot','burn-opens-a-gap','burn-no-clean-place')}
use=np.unique(np.concatenate([P[:,0] for P in rules.values()]));m=a[use].copy();m['rows']=flip(m['rows']);m['piece']=sw[m['piece']];m.tofile('l-in.bin')
subprocess.run(['./ask-L','list','l-in.bin','l-land.bin'],check=True);subprocess.run(['./ask-L','ask',model,price,'l-in.bin','l-v.bin'],check=True)
raw=np.fromfile('l-land.bin','u1');v=np.fromfile('l-v.bin','f4');p=q=0;W={}
for i in use:
    n=int(raw[p:p+4].view('i4')[0]);p+=4;r=raw[p:p+n*L.itemsize].view(L)['rows'];p+=n*L.itemsize;q+=1;w=v[q:q+3*n].reshape(-1,3)[:,1];q+=3*n
    W[i]={x.tobytes():float(y) for x,y in zip(r,w)}
print('rule,pairs,missing in the mirror,left-sided network agrees %,error')
for k,P in rules.items():
    fx,fy=flip(land['rows'][P[:,1]]),flip(land['rows'][P[:,2]]);w=[];lost=0
    for i,x,y in zip(P[:,0],fx,fy):
        g,h=W[i].get(x.tobytes()),W[i].get(y.tobytes())
        if g is None or h is None:lost+=1
        else:w.append(g>h)
    z=np.mean(w);print(k,len(w),lost,f'{100*z:.1f}',f'{100*(z*(1-z)/len(w))**.5:.1f}',sep=',')
