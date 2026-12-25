"""Two safety figures for luck in hunts: the largest push in one deal, and how unlikely the luck dealt was. python3 tools/safeluck.py WORK NAME...     games made by tools/pushluck.sh with EVERY=1; a NAME ends in its level
1 in N: e to the sum of ln(7 x odds) over the pieces dealt, how many times likelier those pieces were than from a fair deal. The third from last counts by its average"""
import numpy as np,glob,sys
S=sys.argv[1]+'/'
B={'1':.180625,'2':.7225,'5':4.515625,'10':18.0625,'20':72.25}
def load(n):
    g=[];big=[]
    for f in sorted(glob.glob(S+n+'_*.csv')):
        a=np.loadtxt(f,delimiter=',',ndmin=2); g.append(a)
        try: d=np.fromfile(f[:-3]+'deals',np.float32)
        except OSError: d=None
        i=0
        for r in a:
            m=d[i:i+int(r[1])] if d is not None else np.zeros(1); i+=int(r[1]); big.append(max(m.max(initial=0),r[11]))
        if d is not None: assert i==len(d),(n,i,len(d))
    return np.vstack(g),np.array(big)
print('name,hunts,tens,se,push spent: mean 5% 95%,unspent %,largest deal as push (root mean square of x): median 99% most,luck dealt ln: median, 1 in N median, 95%: 1 in N')
for n in sys.argv[2:]:
    a,b=load(n); T=100*a[:,12]; s=a[:,4]+a[:,11]; l=a[:,5]+a[:,13]; B0=B.get(n.lstrip('abcdefghijklmnopqrstuvwxyz').lstrip('-'))
    print(n,len(a),'%.2f ± %.2f'%(T.mean(),T.std()/len(a)**.5),'spent %.2f (%.2f to %.2f)'%(s.mean(),*np.percentile(s,[5,95])),'left %.1f%%'%(100-100*s.mean()/B0) if n[0]!='a' else '','largest %.2f %.2f %.2f'%tuple(np.sqrt([np.median(b),np.percentile(b,99),b.max()])),'luck median 1 in %.3g, 95th 1 in %.3g'%tuple(np.exp(np.percentile(l,[50,95]))))
