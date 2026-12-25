"""Part B of "A cheap look four ahead" (PLAN.md): python3 tools/cheapjudge.py OUT. Prints nothing until all is judged. Tetrises a race over the record player, the mean of the judge's 10 and 30 pieces."""
import csv, os, re, sys, numpy as np
O = sys.argv[1]; P = ['look8', 'plain8', 'look5', 'plain5']; S = range(4100, 4132)
if not os.path.exists(O + '/alldone'): sys.exit('not all judged')
M = [((int(r[1]), int(r[2])), int(r[0]), (s - 4100) * 16 + int(r[1]), float(r[3]) / 1200, float(r[4]) / 1200, s) for s in S for r in csv.reader(open(f'{O}/{s}.judged'))]
moves = {}
for (r, l), p, race, a, b, s in M: moves.setdefault((race, l), np.zeros((4, 3)))[p] = a, b, 1
race = np.array([k[0] for k in moves]); X = np.array(list(moves.values())); N = 512
def show(name, v): # v: one figure a move
    r = np.bincount(race, v, N); e = r.std(ddof=1) / N ** .5; q = np.sort(v ** 2)[::-1]; return f'{name:18} {r.mean():+.3f} +/- {e:.3f}  {r.mean() / e:4.1f} errors, ten largest moves {100 * q[:10].sum() / q.sum():.0f}% of the squares'
g = X[:, :, :2].mean(2); ms = {p: [float(open(f'{O}/{s}.{p}.ms').read().split()[0]) for s in S] for p in P}
for i, p in enumerate(P): print(show(p, g[:, i]), f'  after 10 {X[:, i, 0].sum() / N:+.3f}, after 30 {X[:, i, 1].sum() / N:+.3f}, changes {X[:, i, 2].sum() / N:.1f} a race, {np.mean(ms[p]):.2f} ms a move, four at once')
for a, b in ((0, 1), (2, 3), (0, 2)): print(show(f'{P[a]} less {P[b]}', g[:, a] - g[:, b]))
