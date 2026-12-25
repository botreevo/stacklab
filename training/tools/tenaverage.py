"""Reads tools/tenaverage.sh's games, paired: python3 tools/tenaverage.py BASE NAME=DIR... [--out FILE]     each NAME's games are DIR/NAME-FIRST.csv, and BASE is one of the names. Only when all parts are in."""
import csv,glob,sys
import numpy as np
a=sys.argv[1:];out=a[a.index('--out')+1] if '--out' in a else None;a=a[:a.index('--out')] if out else a
def games(n,d):
    F=sorted(glob.glob(f'{d}/{n}-*.csv'));x=np.concatenate([np.loadtxt(f,delimiter=',',skiprows=1,usecols=(0,3)) for f in F]);return x[:,0],1225*x[:,1]
G={n:games(n,d) for n,d in (s.split('=') for s in a[1:])};ids,base=G[a[0]];rows=[['networks','games','tens, %','error','less '+a[0],'error','errors']]
for n,(i,x) in G.items():
    assert (i==ids).all(),n;d=x-base;e=d.std()/len(d)**.5;rows.append([n,len(x),'%.4f'%x.mean(),'%.4f'%(x.std()/len(x)**.5),'%+.4f'%d.mean(),'%.4f'%e,'%.1f'%(d.mean()/e if e else 0)])
for r in rows:print(*r,sep=' | ')
if out:csv.writer(open(out,'w'),lineterminator='\n').writerows(rows)
