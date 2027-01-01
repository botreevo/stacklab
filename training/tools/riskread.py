#!/usr/bin/env python3
"""Is the lesson on risk kept? By the rule in PLAN.md, "How the close pairs are taught", point 2, on the tuning pairs.   riskread.py SAID.csv WEIGHT OUT
SAID.csv is what tools/closetrain.sh calls leaves for two networks named `without` and `with`. Writes WEIGHT to OUT if it's kept, otherwise 0."""
import csv,sys,numpy as np
R=list(csv.DictReader(open(sys.argv[1])));c=lambda k,rows:np.array([float(r[k]) for r in rows])
calm=[r for r in R if r['kind']!='high'];high=[r for r in R if r['kind']=='high' and float(r['risk_error'])>0]
live=(np.sign(c('with_risk',high))-np.sign(c('without_risk',high)))*c('risk',high)/2
off=(c('with_said',calm)-c('gap',calm))**2-(c('without_said',calm)-c('gap',calm))**2
m=lambda v:(v.mean(),v.std(ddof=1)/len(v)**.5);(a,ae),(b,be)=m(live),m(off);keep=a>0 and b<=2*be
print(f'who lives longer, high: {a:+.5f} +- {ae:.5f}. Error variance of calm gaps: {b:+.6f} +- {be:.6f}. The lesson on risk is {"kept" if keep else "not kept"}')
open(sys.argv[3],'w').write(sys.argv[2] if keep else '0')
