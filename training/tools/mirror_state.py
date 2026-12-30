"""Mirror a whole training state of the row-and-column network: the network, its slow copy, Adam's two averages, the
running average if there is one (AVERAGE=n builds), and the boards being played. Training goes on as if the run had
settled on the other side. Piece streams, clocks and counters are kept, so the pieces to come are not mirrored.

usage: mirror_state.py IN/state.bin OUT/state.bin WIDTH ROWF COLF HID [ATTENTION KNOWS HEADS WORK] [--if-left]     (DEEP=0, 64 boards; needs NumPy)
The four in the middle are for a network of src/attention.h.

It prints where the lowest column is on the 64 boards being played. With --if-left it writes a mirrored state only if
the well has settled on the left. If it has settled on the right, OUT is a plain copy. If on neither, it writes nothing
and exits with status 3: train on for 400 updates and ask again. Settled means that one edge is the lowest column on
at least half the boards and the other edge on at most 15%.
"""
import sys,numpy as np
args=[a for a in sys.argv[1:] if a!='--if-left'];ask='--if-left' in sys.argv
H,R,C,D=map(int,args[2:6]);BOARDS=64;looks=args[6:10]
parts=[(13,H),(10*H+1,R),(18*H+1,C),(18*R+10*C+16,D),(D+1,D),(2,D+1)]
if looks:
    L,E,W,M=map(int,looks);G,P=6,16 # groups of rows, and those with the ten columns
    parts=[(13,H),(10*H+1,R),(18*H+1,C),(3*R,E),(C,E),(P,E),(16,E)]
    for l in range(L):parts+=[(E,E)]*4+[(W*P,P),(E+1,M),(M,E)]
    parts+=[(P*E+16,D),(2,D+1)]
n=sum(a*b for a,b in parts)
board=np.dtype([('cols','<u4',10),('rows','<u2',20),('rest','<i4',5)])
raw=bytearray(open(args[0],'rb').read());a=16*n
rest=4*BOARDS+4+4+4*BOARDS+4+4 # piece streams, shuffle, donors, clocks, cursor, updates done
end=a+BOARDS*board.itemsize+rest;extra=len(raw)-end
spread=4*4*(D+1)*112 # the outputs of SPREAD=1 builds, after the running average. They read hidden sums, which mirroring keeps
if extra not in (0,4*n,4*n+spread):sys.exit(f'{args[0]}: {len(raw)} bytes, but this shape has {end}, or {end+4*n} with a running average')
def turned(w):
    out=[];i=0
    for r,c in parts:out.append(w[i:i+r*c].reshape(r,c).copy());i+=r*c
    kernel,rows,cols=out[:3]
    kernel[:12]=kernel[:12].reshape(4,3,H)[:,::-1].reshape(12,H)
    rows[:10*H]=rows[:10*H].reshape(10,H,R)[::-1].reshape(10*H,R)
    if looks:
        to=[*range(G),*range(P-1,G-1,-1)];out[5][:]=out[5][to];dense=out[-2];dense[:P*E]=dense[:P*E].reshape(P,E,D)[to].reshape(P*E,D)
        for l in range(L):a=out[7+7*l+4];a[:]=a.reshape(W,P,P)[:,to][:,:,to].reshape(W*P,P)
        return np.concatenate([x.ravel() for x in out])
    dense=out[3];k=18*R;dense[k:k+10*C]=dense[k:k+10*C].reshape(10,C,D)[::-1].reshape(10*C,D)
    return np.concatenate([x.ravel() for x in out])
live=np.frombuffer(bytes(raw[a:a+BOARDS*board.itemsize]),board).copy()
for b in live: # the columns and the rows must describe the same board, or the layout is wrong
    assert all((int(b['rows'][i])>>(9-j)&1)==(int(b['cols'][j])>>(19-i)&1) for i in range(20) for j in range(10)),'not a state of this shape'
low=np.array([[int(x).bit_length() for x in b['cols']] for b in live]).argmin(1) # the first of equals, as in tests/sides.c
left,right=(low==0).mean(),(low==9).mean();side='left' if left>=.5 and right<=.15 else 'right' if right>=.5 and left<=.15 else 'neither'
print(f'lowest column at the left edge on {left:.0%} of boards, at the right on {right:.0%}: settled on {side}')
if ask and side=='neither':sys.exit(3)
if ask and side=='right':print('copied unchanged')
else:
    for at in [4*n*k for k in range(4)]+([end] if extra else []): # net, target, m, v, and the running average
        raw[at:at+4*n]=turned(np.frombuffer(bytes(raw[at:at+4*n]),'<f4')).tobytes()
    live['cols']=live['cols'][:,::-1];live['rows']=[[int(f'{r:010b}'[::-1],2) for r in b] for b in live['rows']]
    raw[a:a+BOARDS*board.itemsize]=live.tobytes();print('mirrored')
open(args[1],'wb').write(raw)
