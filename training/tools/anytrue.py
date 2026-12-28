"""An honest number for a race network: the pieces really to come to a finish, a top-out counted as starting over and nothing more, and the chance of a top-out.
usage: python3 tools/anytrue.py fit OUT.npz GAMES.csv DUMP [GAMES.csv DUMP ...]         from src/anyrace.c's games and their DUMP, development deals only
       python3 tools/anytrue.py check FIT.npz TABLE.csv GAMES.csv DUMP [...]            the same games' kind, on deals the fit hasn't seen
Two readings of the last hidden sums, the two outputs and the Tetrises to go: pieces to the finish or the top-out (a straight line) and the chance of a top-out (logistic). The number is
the first + the second x a whole race from an empty board, which is itself read off an empty board's fit, so that it holds for races of any length.
Errors are by games. The boards of a game pull together, so each game counts once in them however long it is."""
import csv, sys
import numpy as np
KIND = np.dtype([('game', '<i4'), ('t', '<i4'), ('go', '<i4'), ('span', '<i4'), ('sum', '<f4', 64), ('y', '<f4'), ('l', '<f4')])
def load(files):
    out = []; base = 0
    for games, dump in zip(files[::2], files[1::2]):
        g = np.array([[int(x) for x in r[:3]] for r in csv.reader(open(games))]); d = np.fromfile(dump, KIND); d = d[np.isin(d['game'], g[:, 0])]
        i = np.searchsorted(g[:, 0], d['game']); out.append((d, g[i, 1] == 0, g[i, 2] - d['t'], i + base)); base += len(g)
    return [np.concatenate(x) for x in zip(*out)]
def price(d): k, n = d['go'], d['span'] + .6; return np.maximum(3, n - k - .6 + np.maximum(150 / 14, n))
def inputs(d):
    k = d['go'].astype('f8'); near = np.maximum(0, 1 - k / 30)[:, None]; s = np.concatenate([d['sum'].astype('f8'), d['y'][:, None], np.minimum(d['l'], 0)[:, None]], 1); p = np.log(price(d))
    return np.concatenate([s, np.stack([k, near[:, 0], near[:, 0] ** 2, np.log(k), 1 / k, p, p * p, np.ones(len(k))], 1), np.eye(10)[np.minimum(k.astype(int), 10) - 1][:, :9] * (k < 10)[:, None]], 1)
def said(w, d):
    X = inputs(d); return X @ w['pieces'], 1 / (1 + np.exp(-X @ w['out']))
def whole(w, span): return np.interp(span, w['spans'], w['whole'])
def number(w, d): a, b = said(w, d); return a + b * whole(w, d['span'])
def fit(out, files):
    d, dead, came, game = load(files); X = inputs(d); scale = np.maximum(X.std(0), 1e-6); scale[73] = 1; mid = X.mean(0); mid[73] = 0; Z = (X - mid) / scale; n = np.bincount(game); lam = 1e-5 * len(d) * np.eye(Z.shape[1])
    v = 1 / np.maximum(20, 14 * d['go']) # long waits are noisier in proportion to their square root, so they weigh less
    a = np.linalg.solve((Z.T * v) @ Z + lam * v.mean(), Z.T @ (v * came)); b = np.zeros(Z.shape[1]); b[73] = np.log(dead.mean() / (1 - dead.mean()))
    def loss(b): h = Z @ b; return np.logaddexp(0, h).sum() - h[dead].sum() + lam[0, 0] / 2 * (b[:73] @ b[:73] + b[74:] @ b[74:])
    lam[73, 73] = 1e-6; old = loss(b)
    for _ in range(60): # Newton, a step halved until it helps
        p = 1 / (1 + np.exp(-Z @ b)); step = np.linalg.solve((Z.T * (p * (1 - p))) @ Z + lam, Z.T @ (dead - p) - lam @ b); size = 1
        while (new := loss(b + size * step)) > old and size > 1e-6: size /= 2
        b = b + size * step; gain = old - new; old = new
        if gain < 1e-3: break
    a, b = a / scale, b / scale; a[73] -= a @ mid; b[73] -= b @ mid
    spans = []; race = [] # whole races from an empty board, by what they took
    for games, dump in zip(files[::2], files[1::2]):
        g = np.array([[int(x) for x in r[:4]] for r in csv.reader(open(games))]); e = np.fromfile(dump, KIND, count=1); s = int(e['span'][0]); full = g[g[:, 1] == 1, 3]
        if (full == s).all() and s not in spans: spans.append(s); race.append(g[:, 2].sum() / g[:, 1].sum())
    o = np.argsort(spans); print('whole races', np.array(spans)[o], np.round(np.array(race)[o], 1)); np.savez(out, pieces=a, out=b, spans=np.array(spans)[o], whole=np.array(race)[o])
def check(name, table, files):
    w = dict(np.load(name)); rows = [['races', 'to go', 'boards', 'games', 'said', 'came', 'came_less_said', 'error', 'top_outs_said_pct', 'top_outs_came_pct']]
    for games, dump in zip(files[::2], files[1::2]):
        d, dead, came, game = load([games, dump]); a, b = said(w, d); r = whole(w, d['span']); p = a + b * r; y = came + dead * r; k = d['go']
        for lo, hi in [(j, j) for j in range(1, 11)] + [(11, 20), (21, 50), (51, 100)]:
            m = (k >= lo) & (k <= hi)
            if not m.any(): continue
            e = y[m] - p[m]; _, i = np.unique(game[m], return_inverse=True); by = np.bincount(i, e); n = np.bincount(i); mean = e.mean(); se = np.sqrt(((by - mean * n) ** 2).sum()) / m.sum()
            rows.append([games.split('/')[-1][:-4], f'{lo}' if lo == hi else f'{lo} to {hi}', int(m.sum()), len(n), f'{p[m].mean():.1f}', f'{y[m].mean():.1f}', f'{mean:+.2f}', f'{se:.2f}', f'{100 * b[m].mean():.2f}', f'{100 * dead[m].mean():.2f}'])
    csv.writer(open(table, 'w'), lineterminator='\n').writerows(rows)
    for r in rows: print(*r, sep=',')
if __name__ == '__main__': fit(sys.argv[2], sys.argv[3:]) if sys.argv[1] == 'fit' else check(sys.argv[2], sys.argv[3], sys.argv[4:])
