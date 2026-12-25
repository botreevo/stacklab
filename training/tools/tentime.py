"""Perfect tens against time a move (PLAN.md): python3 tools/tentime.py OUT FIRST GAMES NAME...   from tools/tentime.sh's files. Prints nothing for a setting until its games are all in.
Per cent of games with ten Tetrises under the game's own ending (12.25 times the plain chance), luck taken out by the slope from the other half of the games, and the difference from the first NAME, game by game.
Pieces for each perfect ten: every game to 100, a new game once ten is impossible, and the restart rule (chance over a share of the first piece's: 1/2 with 90 to come, 1/4 with 80, 1/8 with 70, 1/20 with 30, straight in the log between)."""
import csv, os, sys, numpy as np
O, first, games = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]); G = {}
CUT = np.exp(np.interp(np.arange(101), [30, 70, 80, 90, 100], np.log([1 / 20, 1 / 8, 1 / 4, 1 / 2, 1 / 2])))
def load(n):
    out = []
    for f in range(first, first + games, 250):
        p = f'{O}/{n}-{f}'
        if not os.path.exists(p + '.csv'): return None
        R = list(csv.DictReader(open(p + '.csv'))); t = np.fromfile(p + '.trace', '<f4').reshape(-1, 4); ends = np.flatnonzero(t[:, 0] == 0); assert len(R) == len(ends) == 250; a = 0
        for r, e in zip(R, ends):
            m = t[a:e]; a = e + 1; c = float(r['chance']); h = m[:, 0].astype(int); left = int(r['left']); q = np.flatnonzero((m[:, 1] < CUT[h] * m[0, 1]) & (h < 100))
            alive = 100 if c else 100 - left; q = q[0] if len(q) else -1 # q: given up before this move
            out.append((c * 1225, float(r['luck']) * 1225, alive, q if q >= 0 else alive, 0 if q >= 0 else c * 1225, m[:q if q >= 0 else None, 2].sum() * 1225, m[:, 3].sum(), len(m)))
    return np.array(out)
def slope(l, c): return np.polyfit(l, c, 1)[0]
def less(c, l): e = np.arange(len(c)) % 2 == 0; return np.where(e, c - slope(l[~e], c[~e]) * l, c - slope(l[e], c[e]) * l)
s = lambda v: (v.mean(), v.std(ddof=1) / len(v) ** .5)
def ratio(p, c): r = p.mean() / c.mean() * 100; return r, r * np.std(p / p.mean() - c / c.mean()) / len(p) ** .5
base = None; print('setting,games,percent,se,plain_percent,plain_se,less_first,se,errors,pieces_all,se,pieces_dead,se,pieces_rule,se,given_up_percent,ms_in_the_games')
for n in sys.argv[4:]:
    g = load(n)
    if g is None: print(n, 'not all in', file=sys.stderr); continue
    c, l = g[:, 0], g[:, 1]; x = less(c, l); k = less(g[:, 4], g[:, 5]); row = [*s(x), *s(c)]
    if base is None: base = g; row += [0, 0, 0]
    else: d = s(less(c - base[:, 0], l - base[:, 1])); row += [*d, d[0] / d[1]]
    row += [*ratio(np.full(len(g), 100.), x), *ratio(g[:, 2], x), *ratio(g[:, 3], k), 100 * (g[:, 4] < c).mean() if 0 else 100 * (g[:, 3] < g[:, 2]).mean(), 1000 * g[:, 6].sum() / g[:, 7].sum()]
    print(n, len(g), *('%.4g' % v if abs(v) < 1000 else '%.0f' % v for v in row), sep=',', flush=True)
