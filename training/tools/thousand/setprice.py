import csv,io,os,subprocess,sys
from math import log
s=sys.argv[1];M=os.path.abspath('../../models')+'/';T='tetris-only-1-24000-avg3000'
def ratio(p):
    f=f'turns-{s}.txt';open(f,'w').write(f'record ./crace .0004 .8 {M}adaptive/{T}-three-ahead.txt {M}pruner/{T}-medium.net {M}survival/tetris-only-1-leaffit-then-playouts-1-dial-risk.bin\n{s} ./rrace {p:.8f} .8 {M}adaptive/simple-{s}-three-ahead.txt {M}pruner/simple-{s}-medium.net {M}playouts/simple-{s}.bin\n')
    r=list(csv.DictReader(io.StringIO(subprocess.run([sys.executable,'../../tools/turns.py',f,'40','3','60'],capture_output=True,text=True,check=True).stdout)))[1]
    print(f"{s},{p:.8f},{r['ratio']},{r['se']}",flush=True);return float(r['ratio'])
t=[(.00017,ratio(.00017))]
while abs(t[-1][1]-1)>.02 and len(t)<7:
    if len(t)==1:q=t[0][0]*t[0][1]**2.2
    else:
        (a,x),(b,y)=sorted(t,key=lambda v:abs(log(v[1])))[:2];k=min(max(log(x/y)/log(a/b),-1),-.2);q=a*x**(-1/k)
    t.append((q,ratio(q)))
if abs(t[-1][1]-1)>.02:sys.exit('not within .02')
open(f'price-{s}','w').write(f'{t[-1][0]:.8f}\n')
