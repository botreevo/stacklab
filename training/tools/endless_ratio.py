"""Tetrises a life over the seeds of tools/searchlives.py, and ratios of one player to the next: endless_ratio.py LIVES.csv LIVES.csv ...
A life is one over the mean chance of dying a Tetris, over seeds. Its error is the spread of the seeds, or what searchlives.py gives for each if that is larger.
A ratio is of two such lives; the seeds only fix the pieces, which stop being alike after the first other choice, so their errors add. 95% ranges."""
import csv,sys
from math import exp,log,sqrt
from pathlib import Path
last=None
for f in sys.argv[1:]:
    r=[x for x in csv.DictReader(open(f)) if x.get('tetrises_per_life')];n=len(r);d=[1/float(x['tetrises_per_life']) for x in r];m=sum(d)/n
    spread=sqrt(sum((x-m)**2 for x in d)/max(1,n-1)/n)/m;own=sqrt(sum((x*float(y['rel_se']))**2 for x,y in zip(d,r)))/n/m;e=max(spread,own)
    s=f"{Path(f).stem}: {n} seeds, {1e-6/m:.1f}M ({1e-6/m*exp(-1.96*e):.1f} to {1e-6/m*exp(1.96*e):.1f}), error {e:.1%} (seeds {spread:.1%}, replays {own:.1%}), rate {sum(float(x['tetris_rate_pct']) for x in r)/n:.2f}%"
    if last:q=sqrt(e*e+last[1]**2);t=last[0]/m;s+=f"; {t:.2f} times {last[2]} ({t*exp(-1.96*q):.2f} to {t*exp(1.96*q):.2f})"
    print(s);last=(m,e,Path(f).stem)
