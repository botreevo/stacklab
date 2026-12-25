"""Which values are nearest the truth among good landings of a piece: python3 tools/tenteachers.py VALUES.csv [OUT.csv]     PLAN.md, "Can averages of short playouts teach the perfect-ten network?"
VALUES: from src/tenteachers.c on the positions of results/tens/loss/positions.csv.gz. Everything is a share of a position's mean over its good landings (within 10% of the best two pieces ahead, next to no pruning, by the network that was judged), weighed by the
chance at stake. Truth: six groups of searched playouts, or two to 10 to come; the error's square is a mean of products of separate groups, so the truth's own noise is out of it, and so is the playouts' own under "endless". Errors: positions resampled 1,000 times."""
import gzip, sys, csv, numpy as np
rng = np.random.default_rng(3); C = 12.25 / 1e5
V = {}
for l in open(sys.argv[1]):
    x = l.split(','); V[int(x[0]), int(x[1])] = np.array(x[2:], float)
P = []
for pos, l in enumerate(gzip.open('results/tens/loss/positions.csv.gz', 'rt')):
    x = l.split(','); k = int(x[8])
    if k < 2: continue
    y = np.array(x[10:], float).reshape(k, -1); good = y[:, 4] >= .9 * y[:, 4].max()
    if good.sum() < 2: continue
    v = np.stack([V[pos, j] for j in range(k)]); P.append(dict(stretch=int(x[0]), take=float(x[4]), s=y[good, 4].mean() * C, g=y[good, 7:].reshape(good.sum(), -1, 3) , v=v[good]))
K = (P[0]['v'].shape[1] - 12) // 6
def cen(h): h = h - h.mean(0); return h - h.mean(1, keepdims=True)
def noluck(get, put, scale):  # the luck out: one slope for each stretch, by all its positions together
    for a in {p['stretch'] for p in P}:
        J = [p for p in P if p['stretch'] == a]; D = np.vstack([cen(get(p) / p['s']).reshape(-1, get(p).shape[2]) for p in J]); b = np.linalg.lstsq(D[:, 1:], D[:, 0], rcond=None)[0]
        for p in J: h = get(p) / p['s']; p[put] = h[:, :, 0] - h[:, :, 1:] @ b
noluck(lambda p: p['g'][:, :6], 'S', 1); noluck(lambda p: p['g'][:, 6:], 'F', 1)
for h, n in enumerate((3, 6, 12)):
    at = 9 + h * (1 + 2 * K); noluck(lambda p: p['v'][:, at + 1:at + 1 + 2 * K].reshape(len(p['v']), K, 2), f'q{n}', 1)
names = {'value': 1, 'one piece on': 2, 'two on': 3, 'three on': 4}
w = np.array([p['s'] / p['take'] for p in P]); d = np.array([len(p['v']) - 1 for p in P]); share = lambda h: h / h.mean()
def rows(q):  # each position's part of the mean of (guess - truth)^2, unbiased
    o = {}
    for t in q:
        c = lambda e: e - e.mean(0)
        for n, i in names.items():
            r = []
            for p in P: e = c(p[t] / p[t].mean() - share(p['v'][:, i])[:, None]); g = e.shape[1]; s = e.sum(1); r.append((s @ s - (e * e).sum()) / (g * (g - 1)))
            o[n, t] = np.array(r)
        for n in (3, 6, 12):
            full = []; noise = []
            for p in P:
                T = c(p[t] / p[t].mean()); X = c(p[f'q{n}'] / p[f'q{n}'].mean()); g = T.shape[1]; k = X.shape[1]
                tt = ((T.sum(1) ** 2).sum() - (T * T).sum()) / (g * (g - 1)); xx = ((X.sum(1) ** 2).sum() - (X * X).sum()) / (k * (k - 1)); xt = X.mean(1) @ T.mean(1); full.append(tt + xx - 2 * xt); noise.append((X * X).sum() / k - xx)
            o[f'{n} pieces, endless', t] = np.array(full)
            for m in (8, 24, 64): o[f'{n} pieces, {m} times', t] = np.array(full) + np.array(noise) / m
    return o
def main():
    o = rows('SF'); B = [rng.integers(0, len(P), len(P)) for _ in range(1000)]; m = lambda r, i=slice(None): (w[i] @ r[i]) / (w[i] @ d[i]); root = lambda x: 100 * np.sign(x) * abs(x) ** .5
    ms = lambda i: 1000 * np.mean(np.concatenate([p['v'][:, i] for p in P])); time = {n: ms(i + 4) for n, i in names.items()}
    for h, n in enumerate((3, 6, 12)):
        for k in (8, 24, 64): time[f'{n} pieces, {k} times'] = k * ms(9 + h * (1 + 2 * K))
        time[f'{n} pieces, endless'] = float('nan')
    print(len(P), 'positions,', sum(len(p['v']) for p in P), 'good landings'); out = [['values', 'ms', 'error % by the judge', 'error of that', 'error % by the full judge', 'error of that']]
    for n in dict.fromkeys(a for a, _ in o):
        r = [n, '%.3f' % time[n]]
        for t in 'SF': x = m(o[n, t]); r += ['%.3f' % root(x), '%.3f' % np.std([root(m(o[n, t], b)) for b in B])]
        out.append(r); print(*r, sep=' | ')
    def less(a, b):
        for t in 'SF': f = lambda i=slice(None): m(o[a, t], i) - m(o[b, t], i); s = np.std([f(b_) for b_ in B]); print(f'{a} less {b}, {"judge" if t == "S" else "full judge"}: {1e4 * f():+.2f} +- {1e4 * s:.2f} squared %, {f() / s:+.1f} errors')
    less('6 pieces, endless', 'one piece on'); less('6 pieces, endless', 'two on'); less('6 pieces, endless', 'three on')
    for k in (8, 24, 64):
        a = f'6 pieces, {k} times'; ok = [n for n in names if time[n] <= time[a]]; less(a, min(ok, key=lambda n: m(o[n, 'S'])))
    if len(sys.argv) > 2: csv.writer(open(sys.argv[2], 'w'), lineterminator='\n').writerows(out)
main()
