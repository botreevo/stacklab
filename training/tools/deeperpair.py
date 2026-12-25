"""Two deeper looks on the same positions, paired: python3 tools/deeperpair.py THREE_DIR FOUR_DIR FIRST LAST    (folders farD of tools/deeperlook.sh)"""
import sys
import numpy as np
R=lambda f:np.atleast_1d(np.genfromtxt(f,delimiter=',',names=True))
def g(d,s):
    v=R(f'{d}/race-{s}.values');x=np.zeros(len(v));r=np.zeros(len(v))
    for e in('csv','extra'):
        a=R(f'{d}/race-{s}.{e}')
        if a.size:at=a['position'].astype(int);x[at]+=a['luckless']*a['rounds'];r[at]+=a['rounds']
    two=np.stack([v['two1'],v['two2'],v['two3']],1);t=np.where(np.arange(3)<v['landings'][:,None],two,-np.inf);w=np.sort(t,1)
    return x/np.maximum(r,1),w[:,2]-w[:,1]
A=[];B=[]
gaps=[]
for s in range(int(sys.argv[3]),int(sys.argv[4])+1):
    a,gap=g(sys.argv[1],s);b,_=g(sys.argv[2],s);A.append(a);B.append(b);gaps.append(gap)
A,B,G=map(np.array,(A,B,gaps))
def t(n,x):
    q=np.sort((x-x.mean()).ravel()**2);print(f'{n}: {1e4*x.mean():+.2f} +/- {1e4*max(x.std()/x.size**.5,x.mean(1).std(ddof=1)/len(x)**.5):.2f}, ten largest {100*q[-10:].sum()/q.sum():.0f}%')
t('three',A);t('four',B);t('four less three',B-A)
for l in(20,40):t(f'four less three, gap<{l}',(B-A)*(G<l))
