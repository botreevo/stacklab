#!/usr/bin/env python3
"""What a player loses in the last pieces of a race, from src/headroom.c run with LAST=30 STEP=10 and DEEP.

  python3 tools/endings.py [--csv OUT.csv] PLAYOUTS.csv ...     each beside its .deep file

In Tetrises a race, adding up the moves with at most n pieces left. Every race gives one move in STEP, so a race's sum is
STEP times its positions' gains. Races that end early count with what they had. The last race of a file may be cut short, so
it's left out. Errors are across races.
  playouts: measured. Picks with 7/8 of the playouts, shrunk toward the search's gap, and scores on the other 1/8.
  limit:    the best of all the playouts' averages, scored on themselves. Noise can only raise that, so perfect choices win less.
  perfect:  estimated. The true differences follow whatever distribution makes the playouts' averages likeliest, in each group of
            pieces left. 90% range from resampling races.
  normal:   the estimate tools/headroom.py makes, for comparison: the search's gaps are off by a normal error. It takes the player
            to have chosen by the look the gaps come from, but it looked further, so this is too high, here even above the limit.
  deep:     the same search with far more time, scored by the same playouts, none of which it was picked with.
"""
import argparse, csv, numpy as np
a = argparse.ArgumentParser(); a.add_argument('files', nargs='+'); a.add_argument('--step', type=int, default=10); a.add_argument('--csv'); a = a.parse_args()
GROUPS = [(2, 5), (6, 10), (11, 15), (16, 20), (21, 30)]; FOLDS = 8; rng = np.random.default_rng(1)
P, races = [], 0
for f in a.files:
    D = {}; deep = {int(r[0]): int(r[3]) for r in csv.reader(open(f[:-4] + '.deep'))}
    for r in csv.reader(open(f)):
        q = D.setdefault(int(r[0]), dict(race=int(r[1]), left=int(r[2]), height=int(r[3]), k=int(r[6]), own={}, x={})); i = int(r[7]); q['own'][i] = float(r[8])
        if q['k'] > 1: q['x'].setdefault(i, []).append(float(r[15]) / 1200)
    last = max(q['race'] for q in D.values())
    for n, q in D.items():
        if q['race'] == last: continue
        q.update(file=f, id=races + q['race'], deep=deep[n]); P.append(q)
    races += last
race = np.array([q['id'] for q in P]); left = np.array([q['left'] for q in P]); N = len(P)
pos, G, Y = [], [], []
for n, q in enumerate(P):
    for i in range(1, q['k']): pos.append(n); G.append((q['own'][i] - q['own'][0]) / 1200); Y.append(np.array(q['x'][i]) - np.array(q['x'][0]))
pos, G, Y = np.array(pos), np.array(G), np.array(Y); size = Y.shape[1]; group = np.array([[lo <= l <= hi for lo, hi in GROUPS].index(True) for l in left])
print(f'{N} positions from {races} races, {len(set(pos.tolist()))} with a rival, {len(G)} rivals, {size} playouts each')
G = np.maximum(G, -1)  # a deep choice that ends the race has no value

def over(z, w=None):
    """Sum a race for each n, and its error across races."""
    out = []
    for n in (5, 10, 15, 20, 30):
        s = np.bincount(race, z * (left <= n), races) * a.step; out.append((s.mean(), s.std(ddof=1) / races ** .5) if w is None else np.average(s, weights=w))
    return out
def fits(w):
    """For each group the line from the search's gap to the playouts' and the variance of what it misses."""
    A, B = Y[:, ::2].mean(1), Y[:, 1::2].mean(1); f = np.zeros(len(G)); t = np.zeros(len(G))
    for g in range(len(GROUPS)):
        u = group[pos] == g; v = np.maximum(w[pos][u], 1e-9); b, c = np.polyfit(G[u], (A[u] + B[u]) / 2, 1, w=v ** .5); f[u] = b * G[u] + c; t[u] = max(np.average((A[u] - f[u]) * (B[u] - f[u]), weights=v), 0)
    return f, t
def top(e):
    m = np.zeros((N, e.shape[1])); np.maximum.at(m, pos, e); return m
def perfect(w, draws): f, t = fits(w); return top(f[:, None] + t[:, None] ** .5 * rng.normal(size=(len(f), draws))).mean(1)
f, t = fits(np.ones(N)); got = np.zeros(N); s2 = Y.var(1, ddof=1) / size * FOLDS / (FOLDS - 1)
for k in range(FOLDS):
    out = np.arange(size) % FOLDS == k; s = (t * Y[:, ~out].mean(1) + s2 * f) / (t + s2 + 1e-12); hit = (s >= top(s[:, None])[:, 0][pos]) & (s > 0)
    got += np.bincount(pos[hit], Y[hit][:, out].mean(1), N) / FOLDS
deep = np.zeros(N); at = {}
for i, n in enumerate(pos): at.setdefault(int(n), []).append(i)
for n, q in enumerate(P):
    if q['deep']: deep[n] = Y[at[n][q['deep'] - 1]].mean()
normal = perfect(np.ones(N), 400); M = Y.mean(1); limit = top(M[:, None])[:, 0]; boot = []
grid = np.concatenate([-np.geomspace(1, .0002, 60), [0], np.geomspace(.0002, .3, 50)])
def free(w, draws):
    d = np.zeros((len(M), draws))
    for g in range(len(GROUPS)):
        u = np.where(group[pos] == g)[0]; se = np.sqrt(Y[u].var(1, ddof=1) / size + 1e-8); v = w[pos][u]
        L = np.exp(-.5 * ((M[u][:, None] - grid) / se[:, None]) ** 2) + 1e-300; p = np.ones(len(grid)) / len(grid)
        for _ in range(1500): z = L * p; z /= z.sum(1, keepdims=True); p = (v[:, None] * z).sum(0) / v.sum()
        z = L * p; c = (z / z.sum(1, keepdims=True)).cumsum(1); d[u] = grid[(rng.random((len(u), draws))[:, :, None] > c[:, None, :]).sum(2).clip(0, len(grid) - 1)]
    return top(d).mean(1)
ideal = free(np.ones(N), 200)
for _ in range(100): w = np.bincount(rng.integers(0, races, races), minlength=races).astype(float); boot.append(over(free(w[race], 8), w))
lo, hi = np.percentile(boot, [5, 95], axis=0)
print('last n | playouts, measured | limit | perfect, estimated (90%) | deep search | deep differs | normal')
for i, n in enumerate((5, 10, 15, 20, 30)):
    g, m, p, d, o = (over(z)[i] for z in (got, limit, ideal, deep, normal)); print(f'{n:2} | {g[0]:+.4f} ± {g[1]:.4f} | {m[0]:.4f} ± {m[1]:.4f} | {p[0]:.4f} ({lo[i]:.4f} to {hi[i]:.4f}) | {d[0]:+.4f} ± {d[1]:.4f} | {np.mean([q["deep"] > 0 for q in P if q["left"] <= n]):.1%} | {o[0]:.4f}')
for g, (x, y) in enumerate(GROUPS): u = group[pos] == g; print(f'{x}-{y} left: {(group == g).sum()} positions, {u.sum()} rivals, typical error {t[u][0] ** .5:.4f}, playout noise {s2[u].mean() ** .5:.4f}')
if a.csv:
    with open(a.csv, 'w') as h:
        w = csv.writer(h, lineterminator='\n'); w.writerow('race left height rivals rival deep search_gap even_playouts odd_playouts se'.split())
        for n, q in enumerate(P):
            if n not in at: w.writerow([q['id'], q['left'], q['height'], 0] + [''] * 6)
            for j, i in enumerate(at.get(n, []), 1): w.writerow([q['id'], q['left'], q['height'], q['k'] - 1, j, int(q['deep'] == j), round(G[i], 4), round(Y[i, ::2].mean(), 5), round(Y[i, 1::2].mean(), 5), round(Y[i].std(ddof=1) / size ** .5, 5)])
