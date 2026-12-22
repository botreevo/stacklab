"""Write the mirror image of a row-and-column network: it values a board as the original values its reflection.

usage: mirror_model.py IN.bin OUT.bin WIDTH ROWF COLF HID        (DEEP=0; needs NumPy)

Networks trained from random weights settle on a well at the left or at the right. A pruner or search table fitted
to one side does badly with a network that uses the other: check mean column heights, or run prunescreen.

Prefer a pruner fitted to a network with the same well side. The weights flip exactly, but the game is not quite
symmetric: one of four networks lost 622 +- 96 points in 340-piece races when mirrored. Race the result first.
"""
import sys,numpy as np
H,R,C,D=map(int,sys.argv[3:7]);w=np.fromfile(sys.argv[1],'<f4');parts=[(13,H),(10*H+1,R),(18*H+1,C),(18*R+10*C+16,D),(D+1,D),(2,D+1)]
assert w.size==sum(a*b for a,b in parts);out=[];i=0
for a,b in parts:out.append(w[i:i+a*b].reshape(a,b).copy());i+=a*b
kernel,rows,cols,dense=out[:4]
kernel[:12]=kernel[:12].reshape(4,3,H)[:,::-1].reshape(12,H)            # a filter's three columns
rows[:10*H]=rows[:10*H].reshape(10,H,R)[::-1].reshape(10*H,R)           # positions along a row
a=18*R;dense[a:a+10*C]=dense[a:a+10*C].reshape(10,C,D)[::-1].reshape(10*C,D) # the ten column summaries
np.concatenate([x.ravel() for x in out]).tofile(sys.argv[2])
