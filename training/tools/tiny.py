"""Finer steps between no units and one: a network of one unit of each kind (109 weights), with only some of them on, each step trained for itself (src/tiny.c).
  tiny.py make ONE.bin DIR      ONE.bin: models/units/1.bin. Writes DIR/start.bin and DIR/FAMILY-LEVEL.mask
  tiny.py grow SMALL.bin OUT.bin   back to a full-size goals network, for dropplay
FAMILY-LEVEL: cells-n, the pattern sees its first n cells of 12; inputs-n, the unit has the first n of its 28 row and column inputs; weights-n, n of the 109, every layer cut alike.
In each the order is by size in ONE.bin, largest first, so a step has all the weights of the one before."""
import sys,numpy as np
def net(H,R,C,D):return [('kernel',(13,H)),('rows',(10*H+1,R)),('cols',(18*H+1,C)),('dense',(18*R+10*C+16,D)),('residual',(D+1,D)),('out',(D+1,)),('win',(D+1,)),('head',(D+1,10))]
FULL,SMALL=(16,24,16,64),(2,2,2,16)
def load(f,k):
    z=np.fromfile(f,'<f4');d={};i=0
    for n,s in net(*k):m=int(np.prod(s));d[n]=z[i:i+m].reshape(s).copy();i+=m
    assert i==len(z);return d
def zero(k):return {n:np.zeros(s,'f4') for n,s in net(*k)}
def save(d,f):np.concatenate([v.ravel() for v in d.values()]).astype('<f4').tofile(f)
def at(k): # where the one unit's weights are, layer by layer: bias first where there is one
    H,R,C,D=k;s=18*R+10*C;y=np.arange
    return dict(kernel=(y(13),0*y(13)),rows=(y(11)*H,0*y(11)),cols=(y(19)*H,0*y(19)),dense=(np.r_[y(18)*R,18*R+y(10)*C,s+y(16)],np.zeros(44,int)),residual=(np.array([0,D]),np.zeros(2,int)),head=(np.r_[np.zeros(10,int),np.full(10,D)],np.r_[y(10),y(10)]))
def move(d,a,b):
    o=zero(b);p,q=at(a),at(b)
    for n in p:o[n][q[n]]=d[n][p[n]]
    return o
if sys.argv[1]=='grow':save(move(load(sys.argv[2],SMALL),SMALL,FULL),sys.argv[3]);sys.exit()
one=move(load(sys.argv[2],FULL),FULL,SMALL);out=sys.argv[3];save(one,out+'/start.bin');P=at(SMALL);W={n:np.abs(one[n][P[n]]) for n in P};assert sum(map(len,W.values()))==109
def write(name,on):
    m=zero(SMALL)
    for n in P:m[n][P[n]]=on[n]
    save(m,f'{out}/{name}.mask');print(name,int(sum(v.sum() for v in on.values())),flush=True)
def all_():return {n:np.ones(len(v)) for n,v in W.items()}
def top(v,n):o=np.zeros(len(v));o[np.argsort(-v,kind='stable')[:n]]=1;return o
for n in (1,2,3,4,5,6,8,10,12):o=all_();o['kernel'][:12]=top(W['kernel'][:12],n);write(f'cells-{n}',o)
for n in (1,2,3,4,6,8,9,10,11,12,16,22):o=all_();o['dense'][:28]=top(W['dense'][:28],n);write(f'inputs-{n}',o)
rank=[]
for n,v in W.items():
    i=np.argsort(-v,kind='stable');rank+=[((k+.5)/len(v),n,j) for k,j in enumerate(i)]
rank.sort(key=lambda r:r[0])
for c in (10,20,30,40,50,60,70,80,90,91,92,93,94,95,96,98,100,105):
    o={n:np.zeros(len(v)) for n,v in W.items()}
    for _,n,j in rank[:c]:o[n][j]=1
    write(f'weights-{c}',o)
