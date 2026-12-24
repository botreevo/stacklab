"""spend.csv: what fewer playouts would have done to the gate's errors, from its own playouts: python3 results/middle/spend.py WORK. Errors are by move, averaged over the separate batches the 32 playouts hold (seldom: eight random quarters)."""
import csv, glob, sys
import numpy as np
sys.path.insert(0, 'tools'); a = sys.argv; W = a[1] + '/'; sys.argv = ['middlegate.py', 'none', '/dev/null', '/dev/null']
src = open('tools/middlegate.py').read(); g = {}; i = src.index('def risky'); exec(src[i:src.index("\nif do ==")], g); risky = g['risky']
out = csv.writer(open('results/middle/spend.csv', 'w'), lineterminator='\n'); out.writerow('network risky_share risky_playouts calm_playouts calm_boards_played playouts_share error_times'.split())
for name in ('middle711', 'middle712', 'kept701', 'kept702'):
    E, r = [], []
    for f in sorted(glob.glob(f'{W}{name}.*.ask')):
        for q, l in zip(open(f), open(f[:-3] + 'v')): q = q.split(); v = np.array(l.split()[4:], float).reshape(2, 2, -1)[:, 1]; E.append(v[1] - v[0]); r.append(risky(q[5], q[8]))
    E, r = np.array(E), np.array(r); full = (E.mean(1) ** 2).sum()
    for m, c, q in ((32, 32, 1), (32, 32, .25), (32, 16, 1), (32, 8, 1), (16, 16, 1), (16, 8, 1), (16, 4, 1), (8, 8, 1), (8, 4, 1), (4, 4, 1)):
        s = lambda X, n: (X.reshape(len(X), -1, n).mean(2) ** 2).sum(0).mean()
        v = s(E[r], m) + (s(E[~r], c) if q == 1 else np.mean([(E[~r][np.random.default_rng(t).random((~r).sum()) < q].mean(1) ** 2).sum() for t in range(8)]) / q ** 2)
        out.writerow([name, f'{r.mean():.3f}', m, c, q, f'{(r.mean() * m + (~r).mean() * c * q) / 32:.3f}', f'{(v / full) ** .5:.3f}'])
