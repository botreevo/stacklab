"""Networks' choices judged by the other networks (PLAN.md, "What predicts a network's perfect tens with search?").
   python3 tools/tenjudged.py list DIR NAME... > LIST     from DIR/NAME.picks (src/tenjudged.c picks): the landings any of them chose, a line a board
   python3 tools/tenjudged.py score DIR FAMILY=NAME,NAME... FAMILY=...     with DIR/NAME.worth too: per cent of the chance lost by each network's choice alone, one piece on and with today's search. The judge is the mean ln of the chance three pieces ahead
     by all other networks (all), or by those of other families only (outside). Errors by batches of 100 boards in a row"""
import sys, numpy as np
what, D, names = sys.argv[1], sys.argv[2], sys.argv[3:]
picks = lambda n: np.loadtxt(f'{D}/{n}.picks', delimiter=',')
if what == 'list':
    P = [picks(n)[:, 3:].astype(int) for n in names]
    for k in range(len(P[0])): print(k, *sorted({int(j) for p in P for j in p[k] if j >= 0}))
    sys.exit()
fam = {n: f for a in names for f, l in [a.split('=')] for n in l.split(',')}; names = list(fam); P = {n: picks(n) for n in names}; W = {n: np.loadtxt(f'{D}/{n}.worth', delimiter=',') for n in names}
key = W[names[0]][:, :2].astype(int); assert all((W[n][:, :2] == key).all() for n in names); at = {tuple(k): i for i, k in enumerate(key)}; first = np.r_[np.flatnonzero(np.diff(key[:, 0], prepend=-1)), len(key)]
V = np.array([W[n][:, 4] for n in names]); weight = P[names[0]][:, 2]; boards = key[first[:-1], 0]
print('network,family,judges,alone,se,one_piece_on,se,todays_search,se,boards')
for i, n in enumerate(names):
    for kind in ('all', 'outside'):
        J = [j for j, o in enumerate(names) if j != i and (kind == 'all' or fam[o] != fam[n])]; v = V[J].mean(0); v = np.where(np.isfinite(v), v, -99); out = []
        top = np.maximum.reduceat(v, first[:-1]); w = weight[boards]
        for c in (3, 4, 5):
            pick = P[n][boards, c].astype(int); got = np.array([v[at[b, p]] if p >= 0 else -99 for b, p in zip(boards, pick)]); loss = 100 * (1 - np.exp(got - top)); m = np.average(loss, weights=w)
            B = [(w[k] * (loss[k] - m)).sum() for k in np.array_split(np.arange(len(w)), len(w) // 100)]; out += [m, np.sqrt(np.sum(np.square(B))) / w.sum()]
        print(n, fam[n], kind, *('%.4f' % x for x in out), len(boards), sep=',')
