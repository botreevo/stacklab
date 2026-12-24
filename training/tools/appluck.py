"""What each luck level does in the TurboStack app's game: results/luck/app-levels.csv from app-games.csv.gz. usage: python3 tools/appluck.py GAMES.csv.gz OUT.csv"""
import sys,gzip
import numpy as np,csv
from statistics import NormalDist
N=NormalDist();A={}
for r in csv.reader(gzip.open(sys.argv[1],'rt')):
    if r[0]!='player':A.setdefault((r[0],float(r[1])),[]).append([float(v) for v in r[2:]])
def place(ref,x):s=np.sort(ref);return np.array([N.inv_cdf((a+b+1)/2/(len(s)+1)) for a,b in zip(np.searchsorted(s,x),np.searchsorted(s,x,'right'))])
P=[('dist5','strong'),('zen','good'),('dist5-s02','strong, slips 2%'),('dist5-s05','strong, slips 5%'),('dist5-s10','strong, slips 10%')]
R=[]
for n,name in P:
    e=np.array(A[name,0]);print(name,len(e))
    for z in (-2,-1.5,-1,-.5,0,.5,1,1.5,2):
        d=e if z==0 else np.array(A[name,z]);u=place(e[:,6],d[:,6]);v=place(e[:,1],d[:,1]);m=np.median(u);bs=np.std([np.median(np.random.default_rng(i).choice(u,len(u))) for i in range(300)])
        r=dict(player=name,level=z,games=len(d),luck_typical=f'{m:.2f}',luck_error=f'{bs:.2f}',luck_mean=f'{u.mean():.2f}',luck_spread=f'{u.std():.2f}',beats_ordinary_games=f'{100*N.cdf(m):.0f}',by_points=f'{v.mean():.2f}',points=f'{d[:,1].mean():.0f}',points_error=f'{d[:,1].std()/len(d)**.5:.0f}',tetrises=f'{d[:,2].mean():.2f}',finishes=f'{100*(d[:,5]==0).mean():.1f}',least_odds_typical_game=f'{np.median(d[:,8]):.4f}',least_odds_ever=f'{d[:,8].min():.5f}',most_odds_typical_game=f'{np.median(d[:,9]):.3f}',most_odds_ever=f'{d[:,9].max():.3f}')
        R.append(r);print(*list(r.values())[1:])
with open(sys.argv[2],'w',newline='') as f:w=csv.DictWriter(f,R[0].keys(),lineterminator='\n');w.writeheader();w.writerows(R)
