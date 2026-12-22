"""Mirror a whole training state of the row-and-column network: the network, its slow copy, Adam's two averages and the
boards being played. Training goes on as if the run had settled on the other side. Piece streams, clocks and counters
are kept, so the pieces to come are not mirrored.

usage: mirror_state.py IN/state.bin OUT/state.bin WIDTH ROWF COLF HID        (DEEP=0, 64 boards; needs NumPy)
"""
import sys,numpy as np
H,R,C,D=map(int,sys.argv[3:7]);BOARDS=64
parts=[(13,H),(10*H+1,R),(18*H+1,C),(18*R+10*C+16,D),(D+1,D),(2,D+1)];n=sum(a*b for a,b in parts)
raw=bytearray(open(sys.argv[1],'rb').read())
def turned(w):
    out=[];i=0
    for a,b in parts:out.append(w[i:i+a*b].reshape(a,b).copy());i+=a*b
    kernel,rows,cols,dense=out[:4]
    kernel[:12]=kernel[:12].reshape(4,3,H)[:,::-1].reshape(12,H)
    rows[:10*H]=rows[:10*H].reshape(10,H,R)[::-1].reshape(10*H,R)
    a=18*R;dense[a:a+10*C]=dense[a:a+10*C].reshape(10,C,D)[::-1].reshape(10*C,D)
    return np.concatenate([x.ravel() for x in out])
for k in range(4): # net, target, m, v
    a=4*n*k;raw[a:a+4*n]=turned(np.frombuffer(bytes(raw[a:a+4*n]),'<f4')).tobytes()
board=np.dtype([('cols','<u4',10),('rows','<u2',20),('rest','<i4',5)]);a=16*n
live=np.frombuffer(bytes(raw[a:a+BOARDS*board.itemsize]),board).copy()
for b in live: # the columns and the rows must describe the same board, or the layout is wrong
    assert all((int(b['rows'][i])>>(9-j)&1)==(int(b['cols'][j])>>(19-i)&1) for i in range(20) for j in range(10)),'not a state of this shape'
live['cols']=live['cols'][:,::-1];live['rows']=[[int(f'{r:010b}'[::-1],2) for r in b] for b in live['rows']]
raw[a:a+BOARDS*board.itemsize]=live.tobytes();open(sys.argv[2],'wb').write(raw)
