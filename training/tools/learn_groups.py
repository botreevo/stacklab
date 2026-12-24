"""Where playouts gain over a network's search: python3 tools/learn_groups.py HELD_OUT.csv [EXAMPLES]     lines as src/revalue.c prints them, with that network's values: run revalue first, as stored labels hold their collector's
A choice is made with one half of the playouts, shrunk as in tools/learnable.py, and valued by the other, both ways round, so it's unbiased. Then groups of positions."""
import csv, sys, numpy as np, learnable as L
P = {}
for r in csv.reader(open(sys.argv[1])): P.setdefault((int(r[0]), int(r[1]), int(r[2])), []).append((float(r[6]), float(r[11]), float(r[12]), int(r[3]), int(r[5]), r[7], r[8]))
grid = lambda s: np.array([[int(s[3 * y:3 * y + 3], 16) >> 9 - x & 1 for x in range(10)] for y in range(20)])
heights = lambda g: np.where(g.any(0), 20 - g.argmax(0), 0); holes = lambda g: int(sum(h - c for h, c in zip(heights(g), g.sum(0))))
keys = sorted(P); K = [sorted(P[k], key=lambda v: -v[0]) for k in keys]; T = np.full((len(K), 4, 3), np.nan)
for i, v in enumerate(K): T[i, :len(v)] = [x[:3] for x in v]
G = T - T[:, :1]; M = L.model(G); pick = lambda h: np.where(M['m'], M['line'] + M['w'] * (G[:, 1:, h] - M['line']), -np.inf)
I = np.arange(len(K)); g = 0; changed = 0; first = []
for h in (1, 2):
    x = pick(h); q = np.where(x.max(1) > 0, x.argmax(1) + 1, 0); g = g + G[I, q, 3 - h] / 2; changed = changed + (q > 0) / 2; first.append(q)
race = {r: i for i, r in enumerate(dict.fromkeys(k[:2] for k in keys))}; at = np.array([race[k[:2]] for k in keys]); n = len(race); W = np.random.default_rng(1).multinomial(n, [1 / n] * n, 2000)
F = []
for v in K:
    b = grid(v[0][5]); a = [grid(x[6]) for x in v]; h = heights(b); lines = [int(b.sum() + 4 - x.sum()) // 10 for x in a]; o = [holes(x) for x in a]
    piece = None
    for x, l in zip(a, lines):
        if l == 0: d = x - b; c = np.argwhere(d); c = c - c.min(0); piece = tuple(map(tuple, c)); break
    F.append(dict(height=int(h.max()), right=int(h[-1]), holes=holes(b), left=v[0][3], gap=v[0][0] - v[1][0], rivals=len(v) - 1, new=o[0] - holes(b), differ=(min(o[1:]) < o[0]) - (max(o[1:]) > o[0]), lines=max(lines), cleared=len(set(lines)) > 1, well=len({int(heights(x)[-1]) > 0 for x in a}) > 1, piece=piece))
SHAPE = {}
for name, cells in dict(I=['1111', '1/1/1/1'], O=['11/11'], T=['111/010', '010/111', '10/11/10', '01/11/01'], S=['011/110', '10/11/01'], Z=['110/011', '01/11/10'], J=['100/111', '11/10/10', '111/001', '01/01/11'], L=['001/111', '10/10/11', '111/100', '11/01/01']).items():
    for c in cells: SHAPE[tuple((y, x) for y, r in enumerate(c.split('/')) for x, z in enumerate(r) if z == '1')] = name
def show(title, groups):
    print(f'\n{title}\n  {"group":28}{"share of":>9}{"changed":>9}{"gain a":>16}{"share of":>16}\n  {"":28}{"positions":>9}{"":>9}{"position":>16}{"all gain":>16}')
    total = W @ np.bincount(at, g, n)
    for name, f in groups:
        u = np.array([bool(f(x)) for x in F]); s = W @ np.bincount(at, g * u, n); c = W @ np.bincount(at, u, n)
        if u.sum(): print(f'  {name:28}{100 * u.mean():8.1f}%{100 * changed[u].mean():8.1f}%{g[u].mean():+9.2f} +/- {(s / np.maximum(c, 1)).std():4.2f}{100 * (g * u).sum() / g.sum():8.0f} +/- {100 * (s / total).std():2.0f}%')
def ranges(k, e): return [(f'{lo} to {hi - 1}' if hi < 999 else f'{lo} or more', lambda x, lo=lo, hi=hi: lo <= x[k] < hi) for lo, hi in zip(e, e[1:])]
if __name__ == '__main__':
    print(f'{len(K)} positions; by half the playouts {g.mean():+.2f} points a position, changing {100 * changed.mean():.1f}% of choices')
    show('Piece', [(p, lambda x, p=p: SHAPE.get(x['piece']) == p) for p in 'IOTSZJL'] + [('unknown (every landing clears)', lambda x: SHAPE.get(x['piece']) is None)])
    show('Height of the stack', ranges('height', [0, 4, 7, 10, 13, 999])); show('Holes in it', ranges('holes', [0, 1, 2, 4, 999])); show('Pieces left', ranges('left', [0, 21, 61, 121, 201, 281, 999]))
    show("The search's gap to the next landing, points", ranges('gap', [0, 5, 10, 20, 35, 999]))
    show('What the landings do', [('some clear more lines', lambda x: x['cleared']), ('all clear the same', lambda x: not x['cleared']), ('one is a Tetris', lambda x: x['lines'] == 4), ("choice makes a hole, a rival doesn't", lambda x: x['new'] > 0 and x['differ'] > 0), ("a rival makes a hole, choice doesn't", lambda x: x['new'] <= 0 and x['differ'] < 0), ('holes the same', lambda x: x['differ'] == 0), ('they differ on filling the right column', lambda x: x['well'])])
    show('Put together', [('2 or more holes', lambda x: x['holes'] > 1), ('7 to 12 high', lambda x: 6 < x['height'] < 13), ('gap under 20', lambda x: x['gap'] < 20)])
    if len(sys.argv) > 2: # clearest changes: both halves choose the same rival; drawn at random among those at least 60 points better in each half
        c = [i for i in I if first[0][i] == first[1][i] > 0 and min(G[i, first[0][i], 1:]) > 60]; print(f'\n{len(c)} clear cases')
        for i in np.random.default_rng(int(sys.argv[2])).permutation(c)[:4]:
            b, x, y = (grid(z) for z in (K[i][0][5], K[i][0][6], K[i][first[0][i]][6])); top = 19 - max(heights(z).max() for z in (b, x, y)); print(f"\npiece {SHAPE.get(F[i]['piece'])}, {F[i]['left']} left, search {G[i, first[0][i], 0]:+.0f}, playouts {G[i, first[0][i], 1:].mean():+.0f}\n{'before':12}{'search':12}playouts")
            for r in range(max(top, 0), 20): print('  '.join(''.join('.#'[v] for v in z[r]) for z in (b, x, y)))
