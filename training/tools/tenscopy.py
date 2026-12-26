# The reading of results/shared-layers/four/tens-why.csv: seven sides of 20,000 games on 61,000,000 in one folder.   python3 tools/tenscopy.py FOLDER
import sys,numpy as np
src=open(sys.path[0]+'/tensturdy.py').read().split("(ca, la)")[0]
sys.argv=['x',sys.argv[1],'61000000','20000','a','b'];exec(src)
V={n:less(*load(n)) for n in ('s1','s2','c1','c2','wide','e3','taught90')}
raw={n:load(n)[0].mean() for n in V}
V['shared']=(V['s1']+V['s2'])/2;V['control']=(V['c1']+V['c2'])/2;V['halfway']=(V['shared']+V['taught90'])/2
def p(n,v):m,s=v.mean(),v.std(ddof=1)/len(v)**.5;print(f'{n:28s} {m:.4f} se {s:.4f} errors {m/s:.2f}')
for n in V:p(n+(f' raw {raw[n]:.4f}' if n in raw else ''),V[n])
for a,b in (('control','halfway'),('control','shared'),('c1','s1'),('c2','s2'),('control','e3'),('c1','e3'),('c2','e3'),('control','taught90'),('c1','c2'),('wide','s2'),('wide','shared'),('wide','e3'),('wide','c2'),('wide','control'),('wide','taught90')):p(a+' less '+b,V[a]-V[b])
x,y,z=V['shared'],V['control'],V['taught90'];T=z.mean()-x.mean();f=(z.mean()-y.mean())/T;g=(z-y)-f*(z-x);print('share lost in copying',f,g.std(ddof=1)/len(g)**.5/T)
