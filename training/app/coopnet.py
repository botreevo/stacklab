"""The network for co-op to a hundred Tetrises in the app's format, `long-value` with the pieces still needed for outputs. Run from training/app/.
python3 coopnet.py NEEDS.f64 OUT.weights TABLES.json [BITS]     outputs: points in thousands, the log of the risk, then tools/coopneeds.py's heads as they are; TABLES.json has each head's share and the constant by the Tetrises to go
python3 coopnet.py bin IN.weights OUT.bin OUT.f64 NEEDS.f64     back into src/coopfar.c's network and heads, to play a file that has been rounded or packed. OUT.bin has no dial left in it: it's told the same whatever the price"""
import json,sys
import numpy as np
from export import dialled,write,read,rounded
def heads(name):f=np.fromfile(name,'<f8');H=int(f[0]);return H,f[1:1+65*H].reshape(H,65),f[1+65*H:1+166*H].reshape(H,101),f[1+166*H:]
if __name__=='__main__' and sys.argv[1]!='bin':
    H,w,share,flat=heads(sys.argv[1]);a=dialled('../models/tetris-rc-longer-dial-1.bin')
    a[10]=np.concatenate([a[10][:,:2],w[:,:64].T],1).astype('<f4');a[11]=np.concatenate([a[11][:2],w[:,64]]).astype('<f4')
    if len(sys.argv)>4:a=[rounded(x,int(sys.argv[4])) for x in a]
    write(sys.argv[2],a);json.dump({'share':[[round(float(x),9) for x in s[1:]] for s in share],'constant':[round(float(x),5) for x in flat[1:]]},open(sys.argv[3],'w'))
elif __name__=='__main__':
    a=read(sys.argv[2]);H,w,share,flat=heads(sys.argv[5]);k,kb,r,rb,c,cb,d,db,e,eb,o,ob=[np.array(x) for x in a]
    kernel=np.concatenate([k.reshape(4,3,16)[:,::-1].reshape(12,16),kb[None]]);rows=np.concatenate([r.reshape(10,384)[::-1].reshape(160,24),rb[None]]);cols=np.concatenate([c.reshape(288,16),cb[None]])
    d=np.concatenate([d[:432],d[432:592].reshape(10,16,64)[::-1].reshape(160,64),np.zeros((15,64),'f4'),db[None]])
    np.concatenate([x.astype('<f4').ravel() for x in (kernel,rows,cols,d,np.concatenate([e,eb[None]]),np.r_[o[:,0],ob[0]],np.r_[o[:,1],ob[1]])]).tofile(sys.argv[3])
    np.concatenate([[H],np.concatenate([o[:,2:].T,ob[2:,None]],1).ravel(),share.ravel(),flat]).astype('<f8').tofile(sys.argv[4])
