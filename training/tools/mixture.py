"""Do many networks together know what the record network doesn't? PLAN.md. python3 tools/mixture.py
Weights are fitted to the playouts' gaps on four fifths of the held-out races and scored on the rest, five times over. Worth: Tetrises a race over the record's choices."""
import csv, gzip, numpy as np
from learnable import RATE
D = 'results/playouts/'; V = {}; Y = {}; HOLE = {}
def read(f):
    r = csv.reader(gzip.open(D + f, 'rt')); h = next(r); return h, r
for f in ('yardstick.csv.gz', 'sees.csv.gz', 'more-labels.csv.gz', 'self-play-kept-heldout.csv.gz'):
    h, r = read(f); a = h.index('playouts_half_1'); names = h[a + 2:]
    for x in r:
        k = tuple(map(int, x[:3])) + (int(x[4]),); y = (float(x[a]), float(x[a + 1])); assert Y.setdefault(k, y) == y
        d = V.setdefault(k, {})
        for n, v in zip(names, x[a + 2:]): d.setdefault(n, float(v))
        if 'before' in h and k[3] == 0:
            b = int(x[h.index('before')] or '0', 16); g = [b >> 12 * i & 4095 for i in range(20)] if len(x[h.index('before')]) > 30 else None
            s = x[h.index('before')].rjust(60, '0'); g = [int(s[3 * i:3 * i + 3], 16) for i in range(20)]
            HOLE[k[:3]] = sum(any(g[j] >> c & 1 for j in range(i)) and not g[i] >> c & 1 for i in range(20) for c in range(10))
keys = sorted(V); N = sorted(V[keys[0]]); X = np.array([[V[k][n] for n in N] for k in keys]); y = np.array([Y[k] for k in keys]); rec = N.index('record-1')
pos = {}; P = np.array([pos.setdefault(k[:3], len(pos)) for k in keys]); m = len(pos); race = {}; R = np.array([race.setdefault(k[:2], len(race)) for k in pos]); n = len(race)
holes = np.array([HOLE[k] for k in pos]) >= 2; print(len(N), 'networks,', m, 'positions,', n, 'races,', holes.sum(), 'with two holes or more')
start = np.flatnonzero(np.r_[True, P[1:] != P[:-1]]); end = np.r_[start[1:], len(P)]
def pick(v): return np.array([a + np.argmax(v[a:b]) for a, b in zip(start, end)])
base = pick(X[:, rec]); yy = y.mean(1); G = X - X[base][P]; g = yy - yy[base][P]; use = np.arange(len(P)) != base[P]
rng = np.random.default_rng(1); fold = rng.permutation(n) % 5; F = fold[R][P]; W = rng.multinomial(n, [1 / n] * n, 4000); size = np.bincount(R, minlength=n); K = np.cumsum(size)
def worth(v, of=None):
    d = (yy[pick(v)] - yy[base]) * RATE * (1 if of is None else of); b = (W @ np.bincount(R, d, n)) / (W @ size); return d.mean(), b.std(), (pick(v) != base).mean()
def ridge(A, b, lam): # towards the record network alone
    s = A.std(0).mean(); e = np.zeros(A.shape[1]); e[-1] = 1; return e + np.linalg.solve(A.T @ A + lam * len(b) * s * s * np.eye(A.shape[1]), A.T @ (b - A @ e))
def mixture(cols, split=False):
    cols = [c for c in cols if c != rec] + [rec]; out = np.zeros(len(P)); L = [1e-4, 1e-3, 1e-2, .1, 1, 10]; chosen = []
    for f in range(5):
        for part in ([holes[P], ~holes[P]] if split else [np.ones(len(P), bool)]):
            tr = use & (F != f) & part; q = (F + 1) % 5 == f; err = []
            for l in L: w = ridge(G[tr & ~q][:, cols], g[tr & ~q], l); err.append(((g[tr & q] - G[tr & q][:, cols] @ w) ** 2).mean())
            l = L[int(np.argmin(err))]; chosen.append(l); w = ridge(G[tr][:, cols], g[tr], l); te = (F == f) & part; out[te] = G[te][:, cols] @ w
    return out, chosen
def show(name, v, extra=''): a, s, c = worth(v); h = worth(v, holes)[:2]; print(f'{name:48} {a:+.3f} +/- {s:.3f} ({a / s:+.1f})   changes {100 * c:4.1f}%   boards with two holes or more {h[0]:+.3f} +/- {h[1]:.3f} {extra}')
fam = [i for i, x in enumerate(N) if x.startswith(('record', 'same', 'holes', 'cells', 'kept', 'labels', 'fitted', 'start'))]
print('Tetrises a race over the record network, by the playouts'); show('record and its twin, averaged', X[:, [rec, N.index('record-twin-2')]].mean(1)); show("playout-taught family, plain average", X[:, fam].mean(1)); 
for name, c, s in (('family, fitted weights', fam, False), ('ALL networks, fitted weights (decides)', range(len(N)), False), ('all, own weights with holes', range(len(N)), True)): v, l = mixture(list(c), s); show(name, v, f'ridge {l}')
def left(v): # error variance left in the gaps to the first landing, after the best line, without the playouts' noise
    f = start[P]; a = v - v[f]; b = y - y[f]; u = np.arange(len(P)) != f; s, c = np.polyfit(a[u], b[u].mean(1), 1); return ((b[u, 0] - s * a[u] - c) * (b[u, 1] - s * a[u] - c)).mean()
print('Checks: the network before its playouts, published as -0.055, and error left, published as 715 for the record')
show('fitted-1', X[:, N.index('fitted-1')]); full = X[base][P][:, rec] + mixture(list(range(len(N))))[0]
print(f'error left: record {left(X[:, rec]):.0f}, record and twin {left(X[:, [rec, N.index("record-twin-2")]].mean(1)):.0f}, all with fitted weights {left(full):.0f}')
