#!/usr/bin/env python3
"""How much better choices would add, from src/headroom.c's playouts.

  python3 tools/headroom.py [--moves 340] [--csv OUT.csv] PLAYOUTS.csv ...

--moves is how many moves of a race the positions stand for: 60 if they were all taken with LAST=60.
Everything is in % of the maximum score of 340 pieces, counting one changed choice at a time. Errors are across races.
  chosen by playouts: measured. Picks with 7/8 of the playouts, each shrunk toward the search's own gap, and scores on the rest.
  perfect choices: estimated. The search's gaps are off by a normal error whose size comes from how far halves of the playouts agree.
"""
import argparse, csv, sys, numpy as np
MARKS = [0, 3, 10, 30, 100]; FOLDS = 8
a = argparse.ArgumentParser(); a.add_argument('files', nargs='+'); a.add_argument('--moves', type=int, default=340); a.add_argument('--csv'); a = a.parse_args()
rng = np.random.default_rng(1); D = {}
for f in a.files:
    for r in csv.reader(open(f)):
        if len(r) != 16: continue  # a run still going can end mid-line
        q = D.setdefault((f, int(r[0])), dict(race=(f, int(r[1])), left=int(r[2]), height=int(r[3]), holes=int(r[4]), piece=int(r[5]), k=int(r[6]), x={}, own={})); i = int(r[7]); q['own'][i] = float(r[8])
        if q['k'] > 1: q['x'].setdefault(i, []).append([float(v) for v in r[10:]])
size = max((len(q['x'][0]) for q in D.values() if q['k'] > 1), default=0)
Q = [q for q in D.values() if q['k'] == 1 or len(q['x']) == q['k'] and all(len(v) == size for v in q['x'].values())]; N = len(Q)
ids = {r: i for i, r in enumerate(dict.fromkeys(q['race'] for q in Q))}; race = np.array([ids[q['race']] for q in Q]); left = np.array([q['left'] for q in Q])
pos, G, Y = [], [], []  # each rival: its position, the search's gap, and its playouts minus the chosen landing's, at each mark
for n, q in enumerate(Q):
    for i in range(1, q['k']): pos.append(n); G.append(q['own'][i] - q['own'][0]); Y.append((np.array(q['x'][i]) - np.array(q['x'][0]))[:, :len(MARKS)])
pos, G, Y = np.array(pos), np.array(G), np.array(Y); PC = a.moves * 100 / 40800
print(f'{N} positions from {len(ids)} races, {len(set(pos.tolist()))} with a rival, {len(G)} rivals, {size} playouts each')

def across(z):
    """Standard error of the mean of z over positions, across races."""
    d = np.bincount(race, z - z.mean(), len(ids)); return (d ** 2).sum() ** .5 / len(z)
def best(e, n, rows):
    m = np.zeros((rows, e.shape[1])); np.maximum.at(m, n, e); return m
def errors(A, B, g, w=None):
    """The line from the search's gap to the playouts' and the variance of what it misses."""
    b, c = np.polyfit(g, (A + B) / 2, 1, w=None if w is None else np.sqrt(w)); f = b * g + c; return f, np.average((A - f) * (B - f), weights=w)
def perfect(A, B, g, n, rows, w=None, draws=200):
    f, t = errors(A, B, g, w); return best(f[:, None] + max(t, 0) ** .5 * rng.normal(size=(len(f), draws)), n, rows).mean(1), t
rows = []
for m, t in enumerate(MARKS):
    if not t: continue  # the network's own value of each landing, before anything is played
    y = Y[:, :, m]; A, B = y[:, ::2].mean(1), y[:, 1::2].mean(1); se = y.std(1, ddof=1) / size ** .5
    z, tau2 = perfect(A, B, G, pos, N); boot, sds = [], []
    for _ in range(200):  # resample races by weight
        w = np.bincount(rng.integers(0, len(ids), len(ids)), minlength=len(ids))[race].astype(float); u, s = perfect(A, B, G, pos, N, np.maximum(w[pos], 1e-12), 20); boot.append(np.average(u, weights=w)); sds.append(max(s, 0) ** .5)
    got = np.zeros(N); f, _ = errors(A, B, G); tt = max(tau2, 0)
    for k in range(FOLDS):
        out = np.arange(size) % FOLDS == k; s2 = se ** 2 * FOLDS / (FOLDS - 1); s = (tt * y[:, ~out].mean(1) + s2 * f) / (tt + s2 + 1e-9); o = y[:, out].mean(1); top = best(s[:, None], pos, N)[:, 0]
        hit = s >= top[pos]; hit &= s > 0; got += np.bincount(pos[hit], o[hit], N) / FOLDS
    lo, hi = np.percentile(boot, [5, 95]); print(f'{t:4} pieces: noise {se.mean():4.0f} points, search error {tt ** .5:4.0f} ({np.percentile(sds, 5):.0f} to {np.percentile(sds, 95):.0f}); chosen by playouts {got.mean() * PC:+.2f} +- {across(got) * PC:.2f}%; perfect {z.mean() * PC:.2f}% ({lo * PC:.2f} to {hi * PC:.2f}), {z.mean():.2f} points a move')
    if a.moves == 340 and t:
        for name, s in (('last 60', left <= 60), ('61-200', (left > 60) & (left <= 200)), ('over 200', left > 200)):
            u = s[pos]
            if u.sum() > 20: v, tt = perfect(A[u], B[u], G[u], pos[u], N); print(f'       {name:9} left: {s.sum():5} positions, search error {max(tt, 0) ** .5:3.0f}, perfect {v[s].mean():.2f} points a move')
if a.csv:
    with open(a.csv, 'w') as f:
        w = csv.writer(f, lineterminator='\n'); w.writerow('file race left height holes piece rivals rival search_gap'.split() + [f'{c}_{t}' for t in MARKS for c in ('even_playouts', 'odd_playouts', 'se')])
        at = {}
        for i, n in enumerate(pos): at.setdefault(int(n), []).append(i)
        for n, q in enumerate(Q):
            h = [q['race'][0].split('/')[-1].split('.')[0], q['race'][1], q['left'], q['height'], q['holes'], q['piece'], q['k'] - 1]
            if n not in at: w.writerow(h + [0, ''] + [''] * 3 * len(MARKS))
            for j, i in enumerate(at.get(n, []), 1): w.writerow(h + [j, round(G[i], 1)] + [round(float(v), 1) for m in range(len(MARKS)) for v in (Y[i, ::2, m].mean(), Y[i, 1::2, m].mean(), Y[i, :, m].std(ddof=1) / size ** .5)])
