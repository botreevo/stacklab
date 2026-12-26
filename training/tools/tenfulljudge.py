"""How near the truth are several networks' values among good landings, by playouts all the way down to 10 to come?   python3 tools/tenfulljudge.py JUDGE.csv[,JUDGE2.csv] NAME=VALUES.csv...
JUDGE: src/tenteachers.c full; with two, by two networks, the truth is their mean and each judge is also given alone. VALUES: tenteachers values. The first NAME is compared with.
As in tools/tenteachers.py: good landings, shares of the position's mean, weighed by the chance at stake. The square is a product of two halves of the playouts, so their noise is out. Errors: positions resampled 2,000 times."""
import sys, gzip, csv, numpy as np
C = 12.25 / 1e5; rng = np.random.default_rng(4); files = sys.argv[1].split(','); J = []
for f in files:
    d = {}
    for l in open(f): x = np.array(l.split(','), float); d[int(x[0]), int(x[1])] = (x[3::2], x[4::2])
    J.append(d)
names = [a.split('=')[0] for a in sys.argv[2:]]; V = []
for a in sys.argv[2:]:
    d = {}
    for l in open(a.split('=', 1)[1]): x = l.split(',', 8); d[int(x[0]), int(x[1])] = [float(v) for v in x[3:7]]
    V.append(d)
P = []
for pos, l in enumerate(gzip.open('results/tens/loss/positions.csv.gz', 'rt')):
    x = l.split(','); k = int(x[8])
    if k < 2: continue
    y = np.array(x[10:], float).reshape(k, -1); g = np.flatnonzero(y[:, 4] >= .9 * y[:, 4].max())
    if len(g) < 2: continue
    P.append(dict(stretch=int(x[0]), take=float(x[4]), s=y[g, 4].mean() * C, x=[np.stack([j[pos, i][0] for i in g]) for j in J], l=[np.stack([j[pos, i][1] for i in g]) for j in J], v=np.array([[v[pos, i] for i in g] for v in V])))
cen = lambda h: h - h.mean(0)
for q in range(len(J)): # the luck out: one slope for each stretch and judge
    for a in {p['stretch'] for p in P}:
        I = [p for p in P if p['stretch'] == a]; X = np.concatenate([cen(p['x'][q] / p['s']).ravel() for p in I]); L = np.concatenate([cen(p['l'][q] / p['s']).ravel() for p in I]); b = X @ L / (L @ L)
        for p in I: p.setdefault('t', []).append((p['x'][q] - b * p['l'][q]) / p['s'])
w = np.array([p['s'] / p['take'] for p in P]); d = np.array([len(p['x'][0]) - 1 for p in P]); B = [rng.integers(0, len(P), len(P)) for _ in range(2000)]; m = lambda r, i=slice(None): 1e4 * (w[i] @ r[i]) / (w[i] @ d[i])
def error(n, h, judges):
    o = []
    for p in P:
        g = p['v'][n, :, h]; g = cen(g / g.mean()); half = []
        for k in (0, 1): t = np.mean([p['t'][q][:, k::2].mean(1) / p['t'][q].mean() for q in judges], 0); half.append(g - cen(t))
        o.append(half[0] @ half[1])
    return np.array(o)
print(len(P), 'positions,', sum(d) + len(P), 'landings; squared error in squared % of the chance, then less', names[0]); out = [['judge', 'values', 'network', 'squared_error', 'se', 'less_first', 'se']]
sets = [('both', list(range(len(J))))] + [(f.split('/')[-1], [q]) for q, f in enumerate(files)] if len(J) > 1 else [(files[0].split('/')[-1], [0])]
for t, j in sets:
    for h, what in enumerate(('own value', 'one piece on', 'two on', 'three on')):
        e = [error(n, h, j) for n in range(len(V))]
        for n, name in enumerate(names):
            f = e[n] - e[0]; r = [t, what, name, '%.2f' % m(e[n]), '%.2f' % np.std([m(e[n], b) for b in B]), '%.2f' % m(f), '%.2f' % np.std([m(f, b) for b in B])]; out.append(r); print(*r, sep=' | ')
if len(J) > 1: # how far the two judges disagree with each other, noise out
    o = []
    for p in P: a = [cen(p['t'][0][:, k::2].mean(1) / p['t'][0].mean()) - cen(p['t'][1][:, k::2].mean(1) / p['t'][1].mean()) for k in (0, 1)]; o.append(a[0] @ a[1])
    o = np.array(o); print('the judges less each other: %.2f +- %.2f' % (m(o), np.std([m(o, b) for b in B])))
csv.writer(open(files[0].rsplit('/', 1)[0] + '/fulljudge.csv', 'w'), lineterminator='\n').writerows(out)
