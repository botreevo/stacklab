# A perfect-ten network with its well on the left and a clock of 100 (ten-ending-4), as one with its well on the right and the clock of 340 the other goals have, so it can teach a part shared with them.
#   python3 tools/tenturn.py IN.bin OUT.bin [same]     same: the clock stays as it was, on 100, so the turned network says the same of every turned board (for tools/tenseek.sh).   tools/tenconvert.py does the same and writes the app's form
import sys,numpy as np
x=np.fromfile(sys.argv[1],'<f4').copy();at=0;P=[]
for s in ((13,16),(161,24),(289,16),(608,64),(65,64),(65,),(65,)):k=int(np.prod(s));P.append(x[at:at+k].reshape(s));at+=k
kernel,rows,cols,dense,*_=P
kernel[:12]=kernel[:12].reshape(4,3,16)[:,::-1].reshape(12,16).copy();rows[:160]=rows[:160].reshape(10,16,24)[::-1].reshape(160,24).copy();dense[432:592]=dense[432:592].reshape(10,16,64)[::-1].reshape(160,64).copy()
def clock(n,scale):t=13*np.log(1+n)/np.log(1+scale);return np.concatenate([np.exp(-.5*(np.arange(14)-t[:,None])**2),n[:,None]/scale,np.ones((len(n),1))],1)
if sys.argv[3:]!=['same']:
    n=np.arange(0,101.);want=clock(n,100)@dense[592:].astype(float);A=clock(n,340);w=np.linalg.lstsq(A,want,rcond=1e-5)[0];print('largest error in a hidden sum',abs(A@w-want).max(),'largest weight',abs(w).max());dense[592:]=w
x.tofile(sys.argv[2])
