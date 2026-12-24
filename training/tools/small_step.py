"""The race of the playout step on the small network (PLAN.md): python3 tools/small_step.py WORK/race [EVERY.csv]. Prints nothing until every race is there."""
import csv, os, sys
import numpy as np
K = ['play', 'said'] + [k for k in ('own', 'more', 'deep') if os.path.exists(sys.argv[1] + f'/{k}-2-0.csv')]; P = ['start', 'large'] + [k + s for k in K for s in ('-2', '-3')]; d = sys.argv[1]; T, L, N, X, C = ({} for _ in range(5)); rows = []
if any(not os.path.exists(f'{d}/{p}-{b}.luck.csv') for p in P for b in range(32)): sys.exit('not complete')
for p in P:
    a, l = [], []
    for b in range(32): a += csv.DictReader(open(f'{d}/{p}-{b}.csv')); l += csv.DictReader(open(f'{d}/{p}-{b}.luck.csv'))
    assert len(a) == 8192 and all((x['block'], x['race'], x['tetrises']) == (y['block'], y['race'], y['tetrises']) for x, y in zip(a, l))
    T[p], N[p], X[p], C[p] = (np.array([float(x[k]) for x in a]) for k in ('tetrises', 'nes', 'topped', 'lines')); L[p] = np.array([float(y['luck']) for y in l])
    rows += [(p, x['block'], x['race'], x['nes'], x['topped'], x['tetrises'], x['lines'], y['luck']) for x, y in zip(a, l)]
def less(p): # Tetrises less luck, at a slope from the other half, as tools/luck.py
    z = np.empty(8192); s = [np.polyfit(L[p][i::2], T[p][i::2], 1)[0] for i in (0, 1)]
    for i in (0, 1): z[i::2] = T[p][i::2] - s[1 - i] * L[p][i::2]
    return z
Z = {p: less(p) for p in P}; e = lambda v: (v.mean(), v.std(ddof=1) / len(v) ** .5)
for p in P: print(f'{p:8} luck out {"%.3f +/- %.3f" % e(Z[p])}   plain {"%.2f +/- %.2f" % e(T[p])}   Tetris rate {400 * T[p].sum() / C[p].sum():.1f}%   NES {"%.0f +/- %.0f" % e(N[p])}   topped {100 * X[p].mean():.1f}%   luck {"%.0f +/- %.0f" % e(L[p])}')
for k in K: Z[k], T[k], N[k], X[k] = ((V[k + '-2'] + V[k + '-3']) / 2 for V in (Z, T, N, X))
for a, b in [(k + s, o) for k in K for s in ('', '-2', '-3') for o in ('start', 'large')] + [('play', 'said'), ('start', 'large')] + [q for q in (('own', 'said'), ('more', 'own'), ('deep', 'said'), ('more', 'said')) if q[0] in K]:
    m, s = e(Z[a] - Z[b]); print(f'{a:6} less {b:5}  luck out {m:+.3f} +/- {s:.3f} ({m / s:+.1f})   plain {"%+.3f +/- %.3f" % e(T[a] - T[b])}   NES {"%+.0f +/- %.0f" % e(N[a] - N[b])}   topped {100 * (X[a] - X[b]).mean():+.1f}')
if len(sys.argv) > 2: w = csv.writer(open(sys.argv[2], 'w')); w.writerow('player,block,race,nes_points,topped,tetrises,lines,luck_points'.split(',')); w.writerows(rows)
