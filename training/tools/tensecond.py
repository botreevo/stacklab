"""Two blocks of deals for perfect tens with search, a player at a time (PLAN.md, "A second development block"): python3 tools/tensecond.py FIRSTDIR SECONDDIR   from tools/tentime.sh's files d1, rows7, rows8, cols7, cols8, 20,000 from 50,000,000 and 20,000 from 50,020,000.
Luck out as in tools/tentime.py, or, if one game's luck is over .05 anywhere, by the sturdier rule of tools/tensturdy.py for all. FREAKS=1 prints only the largest luck of each."""
import csv, os, sys, numpy as np
N = ['d1', 'rows7', 'rows8', 'cols7', 'cols8']; PLACE = [(sys.argv[1], 50000000), (sys.argv[2], 50020000)]
def load(d, n, first):
    C, L, K = [], [], []
    for f in range(first, first + 20000, 250):
        t = np.fromfile(f'{d}/{n}-{f}.trace', '<f4').reshape(-1, 4); a = 0; R = list(csv.DictReader(open(f'{d}/{n}-{f}.csv'))); ends = np.flatnonzero(t[:, 0] == 0); assert len(R) == len(ends) == 250
        for r, e in zip(R, ends):
            m = t[a:e]; a = e + 1; q = np.flatnonzero((m[:, 0] > 12) & ((m[:, 1] < 1e-5) | (m[:, 1] > .02)))
            C.append(float(r['chance']) * 1225); L.append(float(r['luck']) * 1225); K.append(m[:q[0] if len(q) else None, 2].sum(dtype=float) * 1225)
    return np.array(C), np.array(L), np.array(K)
G = [{n: load(d, n, f) for n in N} for d, f in PLACE]
big = {(b, n): np.abs(G[b][n][1]).max() / 1225 for b in (0, 1) for n in N}
print('largest luck:', *('%s %d %.3f' % (n, b + 1, v) for (b, n), v in big.items()), file=sys.stderr)
if os.environ.get('FREAKS'): sys.exit()
use = 2 if max(big.values()) > .05 else 1; print('luck', 'sturdy' if use == 2 else 'all', file=sys.stderr)
slope = lambda l, c: np.polyfit(l, c, 1)[0]
def less(c, l): e = np.arange(len(c)) % 2 == 0; return np.where(e, c - slope(l[~e], c[~e]) * l, c - slope(l[e], c[e]) * l)
s = lambda v: (v.mean(), v.std(ddof=1) / len(v) ** .5)
def mix(b, w): return sum(k * G[b][n][0] for n, k in w.items()), sum(k * G[b][n][use] for n, k in w.items())
four = N[1:]; W = {n: {n: 1} for n in N}; W |= {f'{n} less d1': {n: 1, 'd1': -1} for n in four}
W |= {'mean of the four less d1': {'d1': -1, **{n: .25 for n in four}}, 'columns less rows': dict(rows7=-.5, rows8=-.5, cols7=.5, cols8=.5), 'columns 7 less the other three': dict(cols7=1, rows7=-1 / 3, rows8=-1 / 3, cols8=-1 / 3)}
print('what,first,se,second,se,first_less_second,se,both,se')
for k, w in W.items():
    (a, i), (b, j) = (s(less(*mix(x, w))) for x in (0, 1)); print(k, *('%.4f' % v for v in (a, i, b, j, a - b, np.hypot(i, j), (a + b) / 2, np.hypot(i, j) / 2)), sep=',')
