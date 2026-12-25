"""Reads tools/look8pick.sh OUT, once all is judged: Tetrises a race over the record player for each setting of ordinary search, the mean of the judge's 10 and 30 pieces, and each less the best."""
import csv, os, sys, numpy as np
O = sys.argv[1]; P = ['k90', 'k95', 'k98', 'r6']; S = range(4100, 4132); N = 512; R = np.zeros((4, N)); c = np.zeros(4)
if not os.path.exists(O + '/alldone'): sys.exit('not all judged')
for s in S:
    for r in csv.reader(open(f'{O}/{s}.judged')): R[int(r[0]), (s - 4100) * 16 + int(r[1])] += (float(r[3]) + float(r[4])) / 2400; c[int(r[0])] += 1
f = lambda v: f'{v.mean():+.3f} +/- {v.std(ddof=1) / N ** .5:.3f}'; best = R.mean(1).argmax()
for i, p in enumerate(P): print(f'{p:4} {f(R[i])}   less the best {f(R[i] - R[best])}   changes {c[i] / N:.1f} a race, {np.mean([float(open(f"{O}/{s}.{p}.ms").read().split()[0]) for s in S]):.2f} ms a move, four at once')
