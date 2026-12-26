import numpy as np
A=np.dtype([('rows','u2',20),('piece','u1'),('from','u1'),('spare','u2'),('group','u4')])
L=np.dtype([('rows','u2',20),('grid','i2'),('row','i2'),('col','i2'),('lines','u1'),('fin','u1')])
R=np.dtype([('soon','f4'),('tetrises','i2'),('lines','i2'),('singles','i2'),('died','i2'),('at20','i2'),('at50','i2'),('rows','u2',20)])
N='IOJLSZT';NETS='ABCDEF'
BITS=(1<<np.arange(9,-1,-1)).astype('u2')
def cells(rows):  # (...,20,10) bool, row 0 the top
    return (rows[...,None]&BITS)>0
def heights(c): # 20 - first filled row from top
    any_=c.any(-2); return np.where(any_,20-c.argmax(-2),0)
def load(tag):
    a=np.fromfile(f'{tag}/all.bin',A);raw=np.fromfile(f'{tag}/land.bin','u1');off=np.zeros(len(a)+1,int);p=0;parts=[]
    for i in range(len(a)):
        n=int(raw[p:p+4].view('i4')[0]);p+=4;parts.append((p,n));p+=n*L.itemsize;off[i+1]=off[i]+n
    land=np.concatenate([raw[q:q+n*L.itemsize] for q,n in parts]).view(L)
    V=[]
    head=np.zeros(off[-1]*3+len(a),bool);head[off[:-1]*3+np.arange(len(a))]=True
    for k in NETS:
        v=np.fromfile(f'{tag}/v-{k}.bin','f4');assert len(v)==len(head);V.append(v[~head].reshape(-1,3))
    return a,off,land,np.stack(V)      # V[net,landing,(glance,ahead,risk)]
class F: # what a person can see
    def __init__(s,rows):
        c=cells(rows);s.h=heights(c).astype(int);s.filled=c.sum(-2);s.gapcol=s.h-s.filled;s.gaps=s.gapcol.sum(-1)
        s.top=s.h.max(-1);s.steps=np.abs(np.diff(s.h[...,:9],axis=-1));s.c=c
        s.rowfull9=(c.sum(-1)==9)
        # rows ready for a trick: full but for column 10, counted from the bottom of column 10's opening, together
        ready=(c[...,:9].all(-1))&~c[...,9]; s.ready=ready
        # deepest run of ready rows starting right at column 10's surface
        run=np.zeros(s.top.shape,int);alive=np.ones(s.top.shape,bool);h10=s.h[...,9]
        for k in range(16):
            y=19-(h10+k);ok=np.take_along_axis(ready,np.clip(y,0,19)[...,None],-1)[...,0]&(y>=0);alive&=ok;run+=alive
        s.run=run
