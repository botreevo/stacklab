"""How good are the forecasts of src/predict.c, against a table of (share, pieces left, count, aim)?
  python3 tools/predict_check.py TRAIN_GLOB TEST_GLOB OUT.csv NAME=CHANCES...     CHANCES: `predict say` for the test files in order, one after the other
Log loss in nats a board, lower is better, with errors from resampling games. Gain: how much less than the table's, paired.
Calibration: for each stage and share, the mean chance of the goal's count or more against how often it came, in ten bins; `off` is the mean gap less noise."""
import numpy as np, glob, sys, csv
T = np.dtype([('rows','<u2',20),('left','u1'),('made','u1'),('final','u1'),('topped','u1'),('goal','u1'),('aim','u1'),('none','u1',2),('dropped','<f4'),('game','<u4')])
num = lambda f: int(f.split('/')[-1].split('.')[0])
def load(g): return np.concatenate([np.fromfile(f, T) for f in sorted(glob.glob(g), key=num)])
tr, te = load(sys.argv[1]), load(sys.argv[2]); reach = max(tr['dropped'].max(), te['dropped'].max()) * 1.0001
def cap(z): return np.minimum(10, np.minimum(z['left'], (np.unpackbits(z['rows'].view('u1').reshape(len(z), -1), axis=1).sum(1) + 4 * z['left'].astype(int)) // 40))
more = lambda z: (z['final'].astype(int) - z['made'])
def cells(z, S, L): return (z['dropped'] / reach * S).astype(int), np.minimum((z['left'].astype(int) - 1) // L, 99 // L), z['made'].astype(int), z['aim'].astype(int)
def table(S, L, k1, k2):
    a, b = cells(tr, S, L), cells(te, S, L); m = more(tr); shape = (S, 99 // L + 1, 11, 13)
    fine = np.zeros(shape + (11,)); np.add.at(fine, a + (m,), 1); mid = fine.sum(2, keepdims=True); low = mid.sum((0, 3), keepdims=True)
    p0 = (low + .1) / (low + .1).sum(-1, keepdims=True); p1 = (mid + k1 * p0) / (mid + k1 * p0).sum(-1, keepdims=True); p = (fine + k2 * p1) / (fine + k2 * p1).sum(-1, keepdims=True)
    q = p[b]; q = q * (np.arange(11) <= cap(te)[:, None]); return q / q.sum(1, keepdims=True)
m = more(te); game = np.unique(te['game'], return_inverse=True)[1]; G = game.max() + 1; at = np.arange(len(te))
loss = lambda p: -np.log(np.maximum(p[at, m], 1e-9))
best = min(((loss(table(*o)).mean(), o) for o in [(S, L, a, b) for S in (10, 20, 40) for L in (5, 10) for a in (3, 10, 30) for b in (10, 40)]))
P = {'table': table(*best[1])}; print('table: bins of share, pieces a bin, smoothing', best[1])
for a in sys.argv[4:]: n, f = a.split('='); P[n] = np.fromfile(f, '<f4').reshape(-1, 11); assert len(P[n]) == len(te)
rng = np.random.default_rng(1); W = rng.multinomial(G, [1 / G] * G, 1000)
def by(x, k): n, s = np.bincount(game[k], minlength=G), np.bincount(game[k], x[k], minlength=G); return s.sum() / n.sum(), ((W @ s) / (W @ n)).std()
stage = [('all', at >= 0), ('first piece', te['left'] == 100)] + [(f'{h}-{h+9} left', (te['left'] >= h) & (te['left'] < h + 10)) for h in range(90, 0, -10)] + [('1-9 left', te['left'] < 10)]
shares = [(f'share {i*reach/5:.2f}-{(i+1)*reach/5:.2f}', (te['dropped'] / reach * 5).astype(int) == i) for i in range(5)]
aims = [('wants 1-3', te['aim'] <= 3), ('wants 4-6', (te['aim'] > 3) & (te['aim'] < 7)), ('wants 7-10', (te['aim'] > 6) & (te['aim'] < 11)), ('made', te['aim'] == 11), ('lost', te['aim'] == 12)]
w = csv.writer(open(sys.argv[3], 'w'), lineterminator='\n'); w.writerow('forecast,boards,which,loss,error,gain on the table,error,off'.split(','))
def off(p, k): # chances of the mark or more: the aim, or one more when it's made or lost
    want = np.where(te['aim'] < 11, te['aim'], 1)[k]; c = p[k][:, ::-1].cumsum(1)[:, ::-1]; q = c[np.arange(len(want)), want]; y = m[k] >= want; o = np.argsort(q); t = 0
    for b in np.array_split(o, 10): t += (q[b].mean() - y[b].mean()) ** 2 - (q[b] * (1 - q[b])).mean() / len(b)
    return np.sign(t) * abs(t / 10) ** .5
base = loss(P['table'])
for n, p in P.items():
    l = loss(p)
    for name, k in stage + shares + aims:
        if k.sum() < 50: continue
        a, b = by(l, k), by(base - l, k); r = [n, int(k.sum()), name] + [f'{x:.4f}' for x in (*a, *b, off(p, k))]; w.writerow(r); print(*r, sep='\t')
