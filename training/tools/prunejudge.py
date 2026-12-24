"""Pruners at an equal number of replies kept: python3 tools/prunejudge.py NAME=JUDGE.csv ...    the first is today's, at its 80%
JUDGE.csv: src/prunetrain.c judge, the same boards for each. For each: the share kept that keeps as many replies over all boards as today's, and by covered holes the replies kept,
how often the best is lost, and the value lost in points a piece, with errors over ten blocks of games. `apart`: also one share for boards with two or more holes and one for
the rest, chosen for the least loss over all at the same number of replies."""
import numpy as np, sys
D = {}
for a in sys.argv[1:]: n, f = a.split('=', 1); D[n] = np.loadtxt(f, delimiter=',', skiprows=1).reshape(10, 3, -1, 7)
import os; share = float(os.environ.get('SHARE', '.8')) # or at another share of today's
at = lambda x, m: np.stack([[[np.interp(m, x[b, h, :, 2], x[b, h, :, k]) for k in range(3, 7)] for h in range(3)] for b in range(10)]) # block, holes, (pieces, kept, lost, value)
first = list(D)[0]; t = at(D[first], share).sum((0, 1)); want = t[1] / t[0]; base = None; masses = 1 - .5 * .8 ** np.linspace(0, 40, 401)
def show(name, r):
    global base
    v = np.concatenate([r, r.sum(1, keepdims=True)], 1); v = v[:, :, 1:] / v[:, :, :1]; m, e = v.mean(0), v.std(0, ddof=1) / 10 ** .5
    if base is None: base = v
    d = v[:, :, 2] / base[:, :, 2]; print(f'{name:28s}', '  '.join(f'{w}: kept {m[i,0]:.2f} lost {m[i,1]*100:.2f}% value {m[i,2]:.2f} ({(d[:, i].mean() - 1) * 100:+.0f} ± {d[:, i].std(ddof=1) / 10 ** .5 * 100:.0f}%)' for i, w in enumerate(('none', 'one', 'two or more', 'all'))))
for n, x in D.items():
    g = np.stack([at(x, m).sum(0) for m in masses]); kept, val = g[:, :, 1] / g[:, :, 0].sum(1)[:, None], g[:, :, 3]; m = np.interp(want, kept.sum(1), masses); show(f'{n} {m:.3f}', at(x, m))
    best = min((val[i, :2].sum() + np.interp(want - kept[i, :2].sum(), kept[:, 2], val[:, 2]), i) for i in range(401) if kept[0, 2] <= want - kept[i, :2].sum() <= kept[-1, 2]); i = best[1]; h = np.interp(want - kept[i, :2].sum(), kept[:, 2], masses)
    r = at(x, masses[i]); r[:, 2] = at(x, h)[:, 2]; show(f'{n} apart {masses[i]:.3f}/{h:.3f}', r)
