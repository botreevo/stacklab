"""python3 tools/tenpack.py IN.bin H1 H2 OUT.weights [CHECK.bin]: the small network of tools/tenlate.py in 8 bits.
OUT: "LATE", uint32 H1, H2, then for each of the two layers a float32 unit a row, a float32 bias a row and int8 weights, row by row (weight = unit x number), then H2 float32 last weights and the last bias. CHECK.bin: what that comes to, in floats, for LATENET in src/tenplay.c"""
import numpy as np,sys
f,H1,H2,o=sys.argv[1],int(sys.argv[2]),int(sys.argv[3]),sys.argv[4];p=np.fromfile(f,'<f4');i=0
def take(*s):
    global i;n=int(np.prod(s));v=p[i:i+n].reshape(s);i+=n;return v
W1,b1,W2,b2,W3,b3=take(H1,46),take(H1),take(H2,H1),take(H2),take(H2),take(1);assert i==len(p);out=b'LATE'+np.array([H1,H2],'<u4').tobytes();back=[]
for W,b in((W1,b1),(W2,b2)):
    u=(abs(W).max(1)/127).astype('<f4');q=np.clip(np.rint(W/u[:,None]),-127,127).astype('i1');out+=u.tobytes()+b.astype('<f4').tobytes()+q.tobytes();back+=[(q*u[:,None]).ravel(),b]
out+=W3.astype('<f4').tobytes()+b3.astype('<f4').tobytes();open(o,'wb').write(out);print(len(out),'bytes')
if len(sys.argv)>5:np.concatenate(back+[W3,b3]).astype('<f4').tofile(sys.argv[5])
