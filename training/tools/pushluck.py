# Reads tools/pushluck.sh's files: python3 tools/pushluck.py WORK NAME...     one line a name, its runs put together. Standard errors go by game.
# The hunt's columns: myths %, the game's own ending (third from last a piece that still works comes 1 time in 4) | the same if the third from last never ends the hope
import sys,glob,re,math
import numpy as np
W=sys.argv[1]
def load(name):
    f=sorted(x for x in glob.glob(f'{W}/{name}_*.csv') if re.fullmatch(re.escape(name)+r'_\d+',x.split('/')[-1][:-4]))
    if not f: return None,None
    a=np.vstack([np.loadtxt(x,delimiter=',',ndmin=2) for x in f])
    d=[np.fromfile(x[:-4]+'.deals',np.float32) for x in f if glob.glob(x[:-4]+'.deals')]
    return a,(np.concatenate(d) if d else None)
def ratio(m,n): # sqrt(sum m / sum n) and its error, by game
    r=m.sum()/n.sum();e=math.sqrt(((m-r*n)**2).sum())/n.sum();return math.sqrt(r),(e/2/math.sqrt(r) if r else 0)
def mean(x): return x.mean(),x.std(ddof=1)/math.sqrt(len(x))
def read(name):
    a,d=load(name)
    if a is None: return None
    if a.shape[1]==10 and name[:3] not in('app','bes'): # the hunt
        works=a[:,2];n,ms,got,var,low=a[:,3],a[:,4],a[:,5],a[:,7],a[:,8]
        o=dict(games=len(a),myth=mean(works/4),sure=mean((works>0)*1.),push=ratio(ms,n),got=mean(got),short=ms.sum()/2/len(a),deals=n.mean(),R=ratio(var,n),low=low.sum()/ms.sum() if ms.sum() else 0)
        k=len(a)//2;o['halves']=[ratio(ms[i],n[i])[0] for i in(slice(0,k),slice(k,None))];o['full']=int((works>0).sum());return o
    best=a.shape[1]==10
    n,ms,got=(a[:,4],a[:,9],a[:,6]) if best else (a[:,6],a[:,7],a[:,8])
    o=dict(games=len(a),tetrises=mean(a[:,2]),points=mean(a[:,1]),done=(a[:,5]==0).mean(),push=ratio(ms,n),got=mean(got),short=ms.sum()/2/len(a),deals=n.mean())
    if not best:o['R']=ratio(a[:,10],n)
    k=len(a)//2;o['halves']=[ratio(ms[i],n[i])[0] for i in(slice(0,k),slice(k,None))]
    if d is not None and d.sum()>0:
        s=np.sort(d)[::-1];o['top1']=s[:len(s)//100].sum()/s.sum();o['median']=math.sqrt(np.median(d))
    return o
if __name__=='__main__':
    for name in sys.argv[2:]:
        o=read(name)
        if o is None: print(name,'-');continue
        s=f"{name:14s} {o['games']:6d} push {o['push'][0]:.4f}±{o['push'][1]:.4f} ({o['halves'][0]:.3f},{o['halves'][1]:.3f}) dealt {o['got'][0]:.3f}±{o['got'][1]:.3f} short {o['short']:.3f} deals {o['deals']:.1f}"
        if 'R' in o:s+=f" R {o['R'][0]:.4f}"
        if 'myth' in o:s+=f" myth {100*o['myth'][0]:.3f}±{100*o['myth'][1]:.3f}% | {100*o['sure'][0]:.3f}±{100*o['sure'][1]:.3f}% low {o['low']:.2f}"
        else:s+=f" top1% {o.get('top1',0):.2f} median {o.get('median',0):.3f} T {o['tetrises'][0]:.2f}±{o['tetrises'][1]:.2f} pts {o['points'][0]:.0f} done {100*o['done']:.0f}%"
        print(s)
