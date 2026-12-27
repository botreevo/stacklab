# A perfect-ten network with its well on the left and a clock of 100 (ten-ending-4), as one with its well on the right and the clock of 340 the other goals have, so it can teach a part shared with them.
#   python3 tools/tenturn.py IN.bin OUT.bin [same]     same: the clock stays as it was, on 100, so the turned network says the same of every turned board (for tools/tenseek.sh).   tools/tenconvert.py does the same and writes the app's form
import sys,numpy as np
# The larger network with columns (SHAPE="-DWIDTH=20 -DROWF=30 -DCOLF=20 -DHID=80") is known by its size.
x=np.fromfile(sys.argv[1],'<f4').copy();at=0;P=[]
W,R,C,H={51898:(16,24,16,64),80632:(20,30,20,80)}[len(x)];row=18*R # channels, features a row, features a column, hidden; where the columns' part of the hidden layer starts
for s in ((13,W),(10*W+1,R),(18*W+1,C),(row+10*C+16,H),(H+1,H),(H+1,),(H+1,)):k=int(np.prod(s));P.append(x[at:at+k].reshape(s));at+=k
kernel,rows,cols,dense,*_=P
assert at==len(x);kernel[:12]=kernel[:12].reshape(4,3,W)[:,::-1].reshape(12,W).copy();rows[:10*W]=rows[:10*W].reshape(10,W,R)[::-1].reshape(10*W,R).copy();dense[row:row+10*C]=dense[row:row+10*C].reshape(10,C,H)[::-1].reshape(10*C,H).copy()
def clock(n,scale):t=13*np.log(1+n)/np.log(1+scale);return np.concatenate([np.exp(-.5*(np.arange(14)-t[:,None])**2),n[:,None]/scale,np.ones((len(n),1))],1)
if sys.argv[3:]!=['same']:
    n=np.arange(0,101.);want=clock(n,100)@dense[row+10*C:].astype(float);A=clock(n,340);w=np.linalg.lstsq(A,want,rcond=1e-5)[0];print('largest error in a hidden sum',abs(A@w-want).max(),'largest weight',abs(w).max());dense[row+10*C:]=w
x.tofile(sys.argv[2])
