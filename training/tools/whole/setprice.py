"""Equal time by the clock: setprice.py NAME BINARY TABLE PRUNER NETWORK START -> price at which it takes the record network's time a move, from tools/turns.py."""
import subprocess,sys,csv,io
from math import log,exp
import os;M=os.path.abspath('../../models')+'/';T1P=M+'pruner/tetris-only-1-24000-avg3000-medium.net';T1T=M+'adaptive/tetris-only-1-24000-avg3000-three-ahead.txt'
name,binary,table,pruner,net,start=sys.argv[1:7]
def ratio(p):
    open(f'turns-{name}.txt','w').write(f'record ./crace .00028 .8 {T1T} {T1P} {M}playouts/tetris-only-1-leaffit-then-playouts-1.bin\n{name} {binary} {p:.8f} .8 {table} {pruner} {net}\n')
    o=subprocess.run([sys.executable,'../../tools/turns.py',f'turns-{name}.txt'],capture_output=True,text=True,check=True).stdout
    r=list(csv.DictReader(io.StringIO(o)))[1];print(f"{name},{p:.8f},{r['ratio']},{r['se']}",flush=True);return float(r['ratio'])
p=float(start);t=[(p,ratio(p))]
while abs(t[-1][1]-1)>.02 and len(t)<7:
    if len(t)==1:q=t[0][0]*t[0][1]**2.2
    else:
        (a,x),(b,y)=sorted(t,key=lambda v:abs(log(v[1])))[:2];k=log(x/y)/log(a/b);k=min(max(k,-1),-.2);q=a*x**(-1/k)
    t.append((q,ratio(q)))
if abs(t[-1][1]-1)>.02:sys.exit('not within .02')
open(f'price-{name}','w').write(f'{t[-1][0]:.8f}\n')
