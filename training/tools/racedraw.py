"""Reads the races of the 10,000-piece dial trained at its race's prices (PLAN.md, "The 10,000-piece dial trained only at the prices its race uses").
   racedraw.py CSV [CSV2]   rows of two players, `draw` and `record` (the old draw), on blocks 606-609. With two files, one per training seed, also their mean."""
import csv,sys,numpy as np
se=lambda x:x.std(ddof=1)/len(x)**.5
f=lambda x:f'{x.mean():+.2f} +/- {se(x):.2f}'
def read(path):
 D={}
 for r in csv.DictReader(open(path)):D.setdefault(r['player'],{})[r['block'],int(r['race'])]=[float(r['tetrises']),float(r['tetrises'])-float(r['luck']),float(r['points'])/12000,int(r['pieces'])<10000,float(r['tetrises'])==0,float(r['lines'])]
 K=sorted(D['draw']);assert set(D)=={'draw','record'} and K==sorted(D['record']) and len(K)==1024
 return K,{p:np.array([D[p][k] for k in K],float) for p in D}
leads=[]
for path in sys.argv[1:]:
 K,D=read(path);print(path)
 for p,a in D.items():print(f'  {p:7} Tetrises {f(a[:,0])}, luck out {f(a[:,1])}, NES% {f(a[:,2])}, rate {400*a[:,0].sum()/a[:,5].sum():.1f}%, ended early {a[:,3].sum():.0f}, no Tetris {a[:,4].sum():.0f}')
 d=D['draw']-D['record'];leads.append(d[:,1]);x=d[:,1]
 print(f'  lead    Tetrises {f(d[:,0])}, luck out {f(x)} ({x.mean()/se(x):.1f} errors), NES% {f(d[:,2])}')
 print('  by block',*[f(x[[k[0]==b for k in K]]) for b in sorted({k[0] for k in K})])
 g=np.array([x[i:i+64].mean() for i in range(0,1024,64)]);print(f'  error by 64 races {se(g):.2f}')
 e=(D['draw'][:,3]==0)&(D['record'][:,3]==0);print(f'  both finish: {e.sum()}, luck out {f(x[e])}, Tetrises {f(d[e,0])}')
if len(leads)==2:
 x=(leads[0]+leads[1])/2;print(f'mean of two seeds, race by race: luck out {f(x)} ({x.mean()/se(x):.1f} errors)')
