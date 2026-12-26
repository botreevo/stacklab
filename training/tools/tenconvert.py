"""ten-ending-4 for the app: its well is on the left and its clock is on a scale of 100, so the file is written the other way round, and its clock's weights are refitted to the app's 340 scale.
Run from training/: python3 tools/tenconvert.py IN.bin OUT.weights exact|refit. exact leaves the clock on 100, for code that's told so. Checked for the columns build of tools/tenscratch.sh only."""
import sys;sys.path.insert(0,'app')
import numpy as np,export as E
x=np.fromfile(sys.argv[1],'<f4');at=0;got=[]
for s in ((13,16),(161,24),(289,16),(608,64),(65,64),(65,),(65,)):k=int(np.prod(s));got.append(x[at:at+k].reshape(s));at+=k
kernel,rows,cols,dense,residual,out,_=got;k,b=kernel[:12].reshape(4,3,16),kernel[12]
d=np.concatenate([dense[:432],dense[432:592].reshape(10,16,64).reshape(160,64),dense[592:607]]).astype(float)
def clock(n,scale):t=13*np.log(1+n)/np.log(1+scale);return np.concatenate([np.exp(-.5*(np.arange(14)-t[:,None])**2),n[:,None]/scale],1)
bias=dense[607].astype(float)
if sys.argv[3]=='refit':
    n=np.arange(0,101.);want=clock(n,100)@d[592:]+bias;A=np.concatenate([clock(n,340),np.ones((101,1))],1);w=np.linalg.lstsq(A,want,rcond=1e-5)[0];print('clock refit, largest error in a hidden sum',abs(A@w-want).max(),'largest weight',abs(w).max(),'was',abs(d[592:]).max());d[592:]=w[:15];bias=w[15]
E.write(sys.argv[2],[k.reshape(4,3,1,16),b,rows[:160].reshape(1,10,16,24),rows[160],cols[:288].reshape(18,1,16,16),cols[288],d,bias,residual[:64],residual[64],out[:64,None],out[64:]])
