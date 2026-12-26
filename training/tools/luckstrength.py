# The strength for every luck level, from tools/pushluck.sh's games: python3 tools/luckstrength.py WORK hunt|points > strengths.csv
# Level L should have a push of 0.0425 |L|. WORK has games at a grid of strengths, the same draws at each: gS_*.csv for hunts (ten3), aS_*.csv for points (app). On each side of 0, ln(strength) is fitted as a polynomial of degree 6 in ln(push): a cubic missed hunts by up to 2.6%, and from 6 on the strengths hardly move.
# Errors: the games are drawn again 400 times, the same ones at every strength. fit_miss: the largest miss of any grid point from its curve, as a share of the push. loose_low, loose_high: strengths whose push is within 3% of what's wanted.
# pooled: the same strengths if all outcomes are pooled, so that the hunt's third from last, with four outcomes, weighs 4/7 of another choice.
import sys,glob,re
import numpy as np
W,kind=sys.argv[1:3];pre={'hunt':'g','points':'a'}[kind];P=.0425
runs={}
for f in glob.glob(f'{W}/{pre}*_*.csv'):
    m=re.fullmatch(pre+r'(-?[\d.]+)_\d+\.csv',f.split('/')[-1])
    if m: runs.setdefault(float(m[1]),[]).append(np.loadtxt(f,delimiter=',',ndmin=2))
runs={s:np.vstack(v) for s,v in runs.items()};runs={s:a[np.argsort(a[:,0])] for s,a in runs.items()};ids=next(iter(runs.values()))[:,0];assert all((a[:,0]==ids).all() for a in runs.values());G=len(ids)
def sums(a): # by game: choices, sum of their mean squares; the same pooled
    if kind=='points': return np.stack([a[:,6],a[:,7],a[:,6],a[:,7]])
    return np.stack([a[:,3]+a[:,10],a[:,4]+a[:,11],a[:,3]+4/7*a[:,10],a[:,4]+4/7*a[:,11]])
rng=np.random.default_rng(1);draw=np.stack([np.ones(G)]+[np.bincount(rng.integers(0,G,G),minlength=G) for _ in range(400)])
rows=[]
for side in(1,-1):
    S=sorted(abs(s) for s in runs if s*side>0)
    if not S:continue # only one side was played
    T=np.stack([draw@sums(runs[side*s]).T for s in S]) # strength, draw, sums
    L=np.arange(1,21);out=[]
    for k in(0,2):
        push=np.sqrt(T[:,:,k+1]/T[:,:,k]);want=np.log(P*L);res=[];c=None
        for d in range(push.shape[1]):
            c=np.polyfit(np.log(push[:,d]),np.log(S),6);res.append(np.exp(np.polyval(c,want)))
            if d==0:
                grid=np.linspace(np.log(push[:,0].min()),np.log(push[:,0].max()),4000);curve=np.polyval(c,grid);assert (np.diff(curve)>0).all()
                miss=np.abs(np.interp(np.log(S),curve,grid)-np.log(push[:,0])).max();lo,hi=np.exp(np.polyval(c,want+np.log(.97))),np.exp(np.polyval(c,want+np.log(1.03)))
                assert k or want[0]>grid[0]-.02 and want[-1]<grid[-1]+.02,'a level lies past the grid'
        res=np.array(res);out.append((res[0],res[1:].std(0,ddof=1),lo,hi,miss));assert (np.diff(res[0])>0).all()
    for i,l in enumerate(L):
        a,b=out;rows.append((side*l,P*l,side*a[0][i],a[1][i],100*a[1][i]/a[0][i],a[2][i],a[3][i],a[4],side*b[0][i],b[1][i]))
rows.append((0,0)+(0,)*8);rows.sort()
print('level,push,strength,strength_err,err_percent,loose_low,loose_high,fit_miss,strength_pooled,pooled_err,games')
for r in rows: print('%d,%.4f,%.5g,%.2g,%.2f,%.4g,%.4g,%.4f,%.5g,%.2g'%r+f',{G}')
