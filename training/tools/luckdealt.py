"""How much luck the app's luck levels deal, from tools/luckdealt.sh. usage: python3 tools/luckdealt.py WORK OUT.csv
Luck dealt: a game's sum of ln(7 x the odds of the piece dealt). Its average is given twice: from the pieces dealt, and from the odds alone (each deal's average over its own odds), which has the same average and far less noise.
Place: where the typical game stands among the games at level 0 by the luck of its pieces in points, on the bell curve, as tools/appluck.py has it."""
import csv, sys
from pathlib import Path
from statistics import NormalDist
import numpy as np
N = NormalDist(); W = Path(sys.argv[1]); out = []
def load(kind):
    A = {}
    for p in sorted(W.glob(kind + '_*.csv')):
        A.setdefault(float(p.stem.split('_')[1]), []).extend(list(csv.reader(open(p))))
    return A
def place(ref, x):
    s = np.sort(ref); return np.array([N.inv_cdf((a + b + 1) / 2 / (len(s) + 1)) for a, b in zip(np.searchsorted(s, x), np.searchsorted(s, x, 'right'))])
def rows(game, G, at0):
    for l in sorted(G):
        n, got, due, pts, tetrises, whole = G[l]; m = len(n); se = lambda x: x.std(ddof=1) / m ** .5
        u = place(at0, pts); err = np.std([np.median(np.random.default_rng(i).choice(u, m)) for i in range(300)]); top = np.sort(due)[::-1]
        pull = 2.4 + 1.5 * (l - 2) if l >= 2 else -2.3 + 1.6 * (l + 2) if l <= -2 else l
        out.append(dict(game=game, level=f'{l:g}', pull=f'{pull:g}', games=m, pieces_counted=f'{n.mean():.1f}', luck_dealt=f'{due.mean():.3f}', error=f'{se(due):.3f}', from_pieces=f'{got.mean():.3f}', from_pieces_error=f'{se(got):.3f}',
            a_piece=f'{due.sum() / n.sum():.4f}', typical_game=f'{np.median(due):.3f}', share_in_top_tenth=f'{100 * top[:m // 10].sum() / top.sum():.0f}' if l else '', one_game_varies=f'{got.std(ddof=1):.2f}',
            place=f'{np.median(u):.2f}', place_error=f'{err:.2f}', tetrises=f'{tetrises.mean():.2f}', played_to_the_end=f'{100 * whole.mean():.1f}'))
T = load('ten'); A = {l: np.array([[float(v) for v in r[-8:]] + [float(r[3]), float(r[2]) == 100] for r in R]) for l, R in T.items()}
for name, k in (('100 pieces, played on', 0), ('100 pieces, stopped when ten is impossible', 4)):
    G = {l: (a[:, k], a[:, k + 1], a[:, k + 2], a[:, k + 3], a[:, 8], a[:, 9] if k == 0 else a[:, 4] == 97) for l, a in A.items()}; rows(name, G, G[0][3])
A = {l: np.array([[float(v) for v in r] for r in R]) for l, R in load('whole').items()}
if 0 in A: G = {l: (a[:, 4], a[:, 6], a[:, 7], a[:, 8], a[:, 2], a[:, 5] == 0) for l, a in A.items()}; rows('130 lines', G, G[0][3])
with open(sys.argv[2], 'w', newline='') as f: w = csv.DictWriter(f, out[0].keys(), lineterminator='\n'); w.writeheader(); w.writerows(out)
for r in out: print(*r.values(), sep=' | ')
for l in (0, 1, 2):
    p = W / f'same/{l}.csv'
    if p.exists():
        a = np.array([[float(v) for v in r[-10:]] for r in csv.reader(open(p))]); x, y = a[:, 8], a[:, 9]; r = y.mean() / x.mean()
        print(f'on the boards of level {l}, {len(a)} games: a pull of 1 would deal {x.mean():.2f} a game, 2.4 {y.mean():.2f}, {r:.2f} +/- {(y - r * x).std() / len(a) ** .5 / x.mean():.2f} times')
