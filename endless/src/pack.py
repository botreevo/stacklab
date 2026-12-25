"""Packs a network's weights for the page: pack.py network|pruner BITS IN OUT, BITS one number, or one for each layer as 16,16,16,8,16,16,16. IN holds the player's floats, OUT is what unpack.js reads.
Each column of a layer, the weights into one feature, shares a scale, and its weights are whole numbers of 8 or 16 bits. The constants added at the end of each layer stay floats."""
import sys
import numpy as np
SHAPES={'network':[(13,24),(241,36),(433,24),(904,96),(97,96),(97,1),(97,1)],'pruner':[(13,16),(161,24),(289,16),(596,128),(129,128),(129,380)]}
def pack(kind,bits,flat):
    head=[];body=b'';at=0
    layers=SHAPES[kind];bits=bits*len(layers) if len(bits)==1 else bits
    for(rows,width),b in zip(layers,bits,strict=True):
        x=flat[at:at+rows*width].reshape(rows,width);at+=rows*width
        last=16 if rows==904 else 1 # what the network is told about the price, and its constants
        w,rest=x[:-last],x[-last:];most=2**(b-1)-1
        scale=(abs(w).max(0)/most).astype('<f4');scale[scale==0]=1
        body+=scale.tobytes()+np.clip(np.rint(w/scale),-most,most).astype(f'<i{b//8}').tobytes()+rest.astype('<f4').tobytes()
        head+=[rows,width,last,b]
    assert at==flat.size
    return np.array([len(layers)]+head,'<u2').tobytes()+body
if __name__=='__main__':
    kind,bits,a,b=sys.argv[1:];open(b,'wb').write(pack(kind,[*map(int,bits.split(','))],np.fromfile(a,'<f4')))
