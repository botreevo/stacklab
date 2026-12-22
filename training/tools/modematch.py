"""Is a small network hurt by harder pieces like a large one that slips, when both play the same in ordinary games?

usage: python3 tools/modematch.py DIR known.json OUT.csv [DESIGN]

The large network (price 1e7) at several slip rates makes a curve: what a setting is worth against ordinary Tetrises a
life, and against ordinary pieces a life. Each small network is compared with that curve at its own Tetrises, then at
its own lifetime. small_over_slipping above 1 means harder pieces cut the small network's Tetrises more.
Intervals resample games, in the hard games and in ordinary ones."""
import json, math, re, sys
from pathlib import Path
import numpy as np
src, known, out = Path(sys.argv[1]), json.load(open(sys.argv[2])), sys.argv[3]; design = sys.argv[4] if len(sys.argv) > 4 else 'rank'
rng = np.random.default_rng(1); B = 2000
load = lambda d, p: np.array([[float(x) for x in l.split(',')] for l in open(src / d / f'{p}.csv')]) if (src / d / f'{p}.csv').exists() else np.zeros((0, 6))
def rate(g): # Tetrises and pieces a life; row 0 the estimate, the rest resampled games
    i = np.vstack([np.arange(len(g)), rng.integers(0, len(g), (B, len(g)))]); d = np.maximum(g[:, 5][i].sum(1), .5)
    return (g[:, 4][i].sum(1) + .5) / d, g[:, 3][i].sum(1) / d
def normal(p):
    g = load('normal', p)
    if len(g) and g[:, 5].sum() >= 10: return rate(g)
    if p in known: return tuple(np.full(B + 1, float(v)) for v in known[p]) # millions of pieces, taken as exact
slips = [p.stem for p in (src / design).glob('price 1e7, *% slips.csv')]
small = ['points 100', 'points 500', 'Tetrises 15000', 'Tetrises 50000', 'Tetrises 150000']
truth = {p: normal(p) for p in slips + small}; rows = []
for s in sorted({float(l.split(',')[0]) for p in small if (src / design / f'{p}.csv').exists() for l in open(src / design / f'{p}.csv')}):
    worth = {}
    for p, t in truth.items():
        g = load(design, p); g = g[g[:, 0] == s] if len(g) else g
        if t is not None and len(g) and g[:, 5].sum() >= 20: worth[p] = t[0] / rate(g)[0]
    curve = [p for p in slips if p in worth]
    if len(curve) < 3: continue
    for p in small:
        if p not in worth: continue
        row = [s, p, len(load(design, p)[load(design, p)[:, 0] == s]), round(truth[p][0][0], 1), round(truth[p][1][0]), f'{worth[p][0]:.3g}']
        for by in (0, 1):
            r = []
            for b in range(B + 1):
                pts = sorted((math.log(truth[q][by][b]), math.log(worth[q][b])) for q in curve); r.append(worth[p][b] / math.exp(np.interp(math.log(truth[p][by][b]), *zip(*pts))))
            x = [truth[q][by][0] for q in curve]; inside = min(x) <= truth[p][by][0] <= max(x)
            row += [f'{worth[p][0] / r[0]:.3g}', f'{r[0]:.2f}', *(f'{q:.2f}' for q in np.quantile(r[1:], [.025, .975]))] if inside else [''] * 4
        rows.append(row)
head = 'strength,small_network,games,ordinary_tetrises,ordinary_pieces,worth,slipping_at_same_tetrises,small_over_slipping,low,high,slipping_at_same_lifetime,small_over_slipping_lifetime,low_lifetime,high_lifetime'
open(out, 'w').write('\n'.join([head, *(','.join(map(str, r)) for r in rows)]) + '\n'); print(open(out).read())
for p in slips: print(p, 'no ordinary games yet' if truth[p] is None else [round(float(v[0])) for v in truth[p]])
