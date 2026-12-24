"""A weak player with fixed mistakes: units 1 to 32 of the many-strengths network, and in the other 32 a random network that always has the same opinion of a board,
added to every output with weight L. No training. python3 tools/opinion.py models/units/32.bin OUTDIR [SEED [L...]]   SEED (1) picks the random network   (PLAN.md, "One network, many strengths")"""
import sys
import numpy as np
NET=[('kernel',(13,16)),('rows',(161,24)),('cols',(289,16)),('dense',(608,64)),('residual',(65,64)),('out',(65,)),('win',(65,)),('head',(65,10))]
def load(f):
    z=np.fromfile(f,'<f4');d={};i=0
    for n,s in NET:k=int(np.prod(s));d[n]=z[i:i+k].reshape(s).copy();i+=k
    assert i==len(z);return d
def save(d,f):np.concatenate([d[n].ravel() for n,_ in NET]).astype('<f4').tofile(f)
rng=np.random.default_rng(int(sys.argv[3]) if len(sys.argv)>3 else 1);b=load(sys.argv[1]);u=lambda n,*s:np.sqrt(6/n)*(rng.random(s)-.5)
r={k:v.copy() for k,v in b.items()}
r['kernel'][:12,8:]=u(12,12,8);r['rows'][:160,12:]=u(80,160,12)*(np.arange(160)%16>=8)[:,None];r['cols'][:288,8:]=u(144,288,8)*(np.arange(288)%16>=8)[:,None]
x=np.arange(592);f=np.where(x<432,x%24>=12,(x-432)%16>=8);r['dense'][:592,32:]=u(296,592,32)*f[:,None];h=u(32,32)
for l in [float(x) if '.' in x else int(x) for x in sys.argv[4:]] or (0,4,8,10,12,14,16,18,20,24,32):r['head'][32:64]=(l*h)[:,None];save(r,f'{sys.argv[2]}/{l}.bin')
