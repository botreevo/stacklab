"""How often is a network's favourite landing, without search, another than ten-ending-4's?  tenother.py DIR NAME...   DIR/NAME.csv: tenrival landings, the network second. The 1,000 strong boards and the 1,000 overhangs of turbo7/app-networks-apart.tgz. Boards where ten-ending-4 gives no landing a chance over 1e-4 are left out"""
import sys,numpy as np
D=sys.argv[1]
def fav(n):
    d=np.loadtxt(D+'/'+n+'.csv',delimiter=',',skiprows=1);b=d[:,0].astype(int);at=np.r_[np.flatnonzero(np.r_[True,np.diff(b)>0]),len(b)]
    return {b[s]:(int(d[s:e,3].argmax()),d[s:e,3].max(),int(d[s,1])) for s,e in zip(at[:-1],at[1:])}
base=fav('ending4');left=np.array([int(l.split()[0]) for l in open(D+'/bank.txt')]);F={n:fav(n) for n in sys.argv[2:]}
use=np.array([g for g in base if g<2000 and base[g][1]>1e-4]);p8=np.array([F['plain8'][g][0]!=base[g][0] for g in use])
print('boards,to_come,network,number,differs_percent,se,over_plain8,se')
for k,m in(('strong',use<1000),('overhang',use>=1000)):
  for name,(a,b) in {'all':(0,999),'2-29':(0,30),'30-59':(30,60),'60-100':(60,101)}.items():
    s=m&(left[use]>=a)&(left[use]<b)
    for n in F:
        x=np.array([F[n][g][0]!=base[g][0] for g in use])[s];y=x*1.-p8[s];q=s.sum()**.5
        print(f'{k},{name},{n},{s.sum()},{100*x.mean():.1f},{100*x.std()/q:.1f},{100*y.mean():.1f},{100*y.std()/q:.1f}')
