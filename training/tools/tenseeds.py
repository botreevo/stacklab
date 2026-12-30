#!/usr/bin/env python3
"""Several networks from different seeds as one player for tools/tenlast.py: their games' mean.
     tenseeds.py TODAY A B... [+ TODAY A B...] > FILE     after a +, the same boards with other pieces (SEED). Each is a prefix of src/tenlast.c's parts (runs-ten/last/counted1 for counted1.0 to .39) with one player in it; TODAY's is the first in its files. Then: tenlast.py candidate,A,B,mean FILE"""
import glob, sys
def games(p, k=1):
    d = {}
    for f in glob.glob(p + ".[0-9]*"):
        for l in open(f):
            r = l.strip().split(","); d[int(r[0])] = (r[:4], [float(x) for x in r[4:8]])
    return d
sets = " ".join(sys.argv[1:]).split(" + ")
for n, names in enumerate(sets):
  a = [games(p) for p in names.split()]
  assert all(set(x) == set(a[0]) for x in a)
  for g in sorted(a[0]):
    assert all(x[g][0] == a[0][g][0] for x in a)
    new = [x[g][1] for x in a[1:]]
    print(",".join([str(g + n * 1000000)] + a[0][g][0][1:] + [f"{v:.8g}" for c in [a[0][g][1]] + new + [[sum(q) / len(q) for q in zip(*new)]] for v in c]))
