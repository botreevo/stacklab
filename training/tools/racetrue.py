"""A second output for a race network: the pieces really to come to a finish, a top-out counted as starting over and nothing more.
usage: python3 tools/racetrue.py OUT.npz HELD_OUT.csv RESTART GAMES.csv DUMP [GAMES.csv DUMP ...]     from src/totens.c's games and their DUMP
A straight-line fit of what was still to come on the last hidden sums and the Tetrises to go. One block of ten games in five is held out (ten, as the careless boards count through 1 to 10 to go), and judged by Tetrises to go and by what the fit says.
RESTART: pieces to a finish from an empty board with ten to go, which a top-out adds."""
import csv, sys
import numpy as np
out, table, restart = sys.argv[1], sys.argv[2], float(sys.argv[3]); X = []; Y = []; G = []; S = []; said = []; base = 0
for games, dump in zip(sys.argv[4::2], sys.argv[5::2]):
    g = {int(r[0]): (int(r[1]), int(r[2])) for r in csv.reader(open(games))}
    d = np.fromfile(dump, np.dtype([('game', '<i4'), ('t', '<i4'), ('go', '<i4'), ('sum', '<f4', 64), ('y', '<f4')])); lo = min(g); done = np.zeros(max(g) - lo + 1); total = done.copy()
    for k, (a, b) in g.items(): done[k - lo] = a; total[k - lo] = b
    k = d['game'] - lo; X.append(d['sum']); G.append(d['go']); Y.append(total[k] - d['t'] + (1 - done[k]) * restart); S.append(k + base); said.append(d['y']); base += len(total)
X, Y, G, S, said = map(np.concatenate, (X, Y, G, S, said)); held = S // 10 % 5 == 0; F = np.concatenate([X, np.eye(10, dtype='<f4')[G - 1]], 1).astype('<f8')
A = F[~held].T @ F[~held]; w = np.linalg.solve(A + 1e-3 * np.eye(74) * len(Y) / 1e3, F[~held].T @ Y[~held]); p = F @ w
np.savez(out, sums=w[:64], to_go=w[64:])
def row(what, m):
    e = Y[m] - p[m]; n = np.unique(S[m], return_inverse=True)[1]; by = np.bincount(n, e); se = np.sqrt((by ** 2).sum() - by.sum() ** 2 / len(by)) / m.sum()  # games are the unit
    return [what, int(m.sum()), len(by), f'{p[m].mean():.2f}', f'{Y[m].mean():.2f}', f'{e.mean():+.2f}', f'{se:.2f}']
rows = [['held-out boards', 'boards', 'games', 'said', 'came', 'came_less_said', 'error'], row('all', held)] + [row(f'{k} to go', held & (G == k)) for k in range(1, 11)]
q = np.quantile(p[held], np.linspace(0, 1, 11)); rows += [row(f'said {a:.0f} to {b:.0f}', held & (p >= a) & (p < b)) for a, b in zip(q, q[1:])]
# boards much worse than usual for their number to go, where a top-out is near
usual = np.array([np.median(p[G == k]) for k in range(1, 11)])[G - 1]
rows += [row(f'{a} to {b} above the middle for its number to go', held & (p - usual >= a) & (p - usual < b)) for a, b in ((5, 10), (10, 20), (20, 40), (40, 80), (80, 400))]
csv.writer(open(table, 'w'), lineterminator='\n').writerows(rows)
for r in rows: print(*r, sep=',')
