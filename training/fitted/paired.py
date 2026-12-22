"""Paired differences between two players on the same races. usage: paired.py NEW.csv OLD.csv [PLAYER in OLD]"""
import csv, sys, numpy as np
def read(f, who=None): return {(r['block'], r['race']): r for r in csv.DictReader(open(f)) if who is None or r['player'] == who}
a, b = read(sys.argv[1]), read(sys.argv[2], sys.argv[3] if len(sys.argv) > 3 else None); k = sorted(a.keys() & b.keys())
x, y = (np.array([float(z[i]['points']) for i in k]) for z in (a, b)); t, u = (np.array([z[i]['topped'] == '1' for i in k]) for z in (a, b)); d = x - y; e = len(k)**.5
print(f'{len(k)} races: {x.mean():.0f} ± {x.std() / e:.0f} against {y.mean():.0f} ± {y.std() / e:.0f}, difference {d.mean():+.1f} ± {d.std() / e:.1f}; topped out {t.mean():.1%} against {u.mean():.1%}; same score in {(d == 0).mean():.0%}')
