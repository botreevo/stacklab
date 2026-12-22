"""Win share from the files of `goal match`, one per rule and part: python3 match.py DIR. Files are RULE.PART.csv."""
import csv,sys,statistics as st
from pathlib import Path
D={}
for f in Path(sys.argv[1]).glob('*.csv'):
    for r in csv.DictReader(open(f)): D.setdefault(f.name.split('.')[0],{}).setdefault(int(r['start']),[]).append(r)
for n in sorted(D):
    w=[st.mean(float(r['win']) for r in v) for v in D[n].values()]; R=[r for v in D[n].values() for r in v]
    base=next((D[k] for k in ('prior',) if k in D and k!=n),None); c=''
    if base: e=[st.mean(float(r['win']) for r in D[n][s])-st.mean(float(r['win']) for r in base[s]) for s in D[n] if s in base]; c=f"  over prior {100*st.mean(e):+.2f} ± {100*st.stdev(e)/len(e)**.5:.2f}"
    print(f"{n:8} {len(w)} starts: win {100*st.mean(w):.2f} ± {100*st.stdev(w)/len(w)**.5:.2f}%  points {st.mean(int(r['score'])-int(r['rival']) for r in R):+.0f}  topped {100*st.mean(int(r['topped']) for r in R):.0f} v {100*st.mean(int(r['rival_topped']) for r in R):.0f}{c}")
