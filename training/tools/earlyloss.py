# Is one network worse early in hunts than another? Pairs by deal the hunts of src/tenrival.c (PLAN.md, "Is ten-ending-4 alone really worse early on?"): python3 tools/earlyloss.py A.csv[.gz] B.csv[.gz] [OLD.csv.gz]     A and B: game,chance,fell. OLD: results/tens/app-new/hunts.csv.gz, whose a and b at luck 0 are pooled in
# For each: lost by so many pieces, the difference A less B with its standard error; and perfect tens, in percent, from the exact chance with 8 or fewer to come.
import sys,csv,gzip,numpy as np
def read(p,keep=lambda r:True):
    f=gzip.open(p,'rt') if p.endswith('.gz') else open(p);return np.array(sorted((int(r['game']),float(r['chance']),int(r['fell'])) for r in csv.DictReader(f) if keep(r)))
def line(name,a,b):
    assert (a[:,0]==b[:,0]).all();n=len(a);print()
    for k in(30,45,60,80,100):
        x,y=((v[:,2]>0)&(v[:,2]<=k) for v in(a,b));d=x.astype(int)-y;e=d.std(ddof=1)*n**.5;print(f'{name},{n},lost by {k},{x.sum()},{y.sum()},{d.sum()},{e:.1f},{d.sum()/e:.2f}')
    d=100/12.25*(a[:,1]-b[:,1]);print(f'{name},{n},perfect tens %,{100/12.25*a[:,1].mean():.4f},{100/12.25*b[:,1].mean():.4f},{d.mean():.4f},{d.std(ddof=1)/n**.5:.4f},{d.mean()/d.std(ddof=1)*n**.5:.2f}')
print('hunts,number,what,A,B,A_less_B,se,errors',end='');a,b=read(sys.argv[1]),read(sys.argv[2]);line('new',a,b)
if len(sys.argv)>3:o=[read(sys.argv[3],lambda r:r['who']==w and r['luck']=='0') for w in'ab'];line('first',*o);line('pooled',np.vstack([o[0],a]),np.vstack([o[1],b]))
