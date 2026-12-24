"""Is what playouts know, and the network doesn't, the same for the next player and the next board? PLAN.md, "Is the rest learnable?"
  alike.py make BIG.txt N OUT     N held-out positions (lines as fitted/searchfit.c reads), and the same ones changed, as `changes label` reads them:
     OUT/same.pos, fewer.pos (4 fewer pieces left), one.pos (one surface cell more or less) and two.pos (one cell more in one column, one less in another).
     A changed cell is in a column that no landing touches, never the right one, makes no new hole or full row, and is changed on the board and in every landing alike.
     Positions where that isn't possible are left out, from all four.
  alike.py read DIR               DIR/orig.csv and DIR/NAME.csv, each valued by the best player's network; prints the shares
What's left over: a landing's playout gap to the player's choice, less the best line through the network's own gap. Shared: the covariance of the leftovers of
the same landing in two sets, over the root of the two sets' own variances. Those come from one half of the playouts times the other, so noise isn't in any of them."""
import csv, itertools, random, sys, numpy as np
FULL = 1023
rows = lambda s: [int(s[3 * y:3 * y + 3], 16) for y in range(20)]
text = lambda r: ''.join('%03x' % v for v in r)
def stands(b, d): # one piece, resting on something
    C = [(y, i) for y in range(20) for i in range(10) if d[y] >> i & 1]; got = {C[0]}
    for _ in range(3): got |= {c for c in C if any(abs(c[0] - g[0]) + abs(c[1] - g[1]) == 1 for g in got)}
    return len(got) == 4 and any(y == 19 or b[y + 1] >> i & 1 for y, i in C)
def placed(b, a): # the cells of the piece that turned board b into a, and the rows it cleared: every way that fits, as equal rows can't be told apart
    n = (sum(map(int.bit_count, b)) + 4 - sum(map(int.bit_count, a))) // 10; found = []
    near = [y for y in range(20) if 10 - b[y].bit_count() <= 4]
    for gone in itertools.combinations(near, n):
        if n and gone[-1] - gone[0] > 3: continue
        rest = iter(a[n:]); f = [FULL if y in gone else next(rest) for y in range(20)]
        if any(a[:n]) or any(x & ~y for x, y in zip(b, f)): continue
        d = [y & ~x for x, y in zip(b, f)]
        if sum(map(int.bit_count, d)) == 4 and stands(b, d): found.append((d, gone))
    return found
def after(b, d, gone):
    f = [x | y for x, y in zip(b, d)]
    if any(x & y for x, y in zip(b, d)) or [y for y in range(20) if f[y] == FULL] != list(gone): return None
    return [0] * len(gone) + [f[y] for y in range(20) if y not in gone]
def spots(b, P): # the cells that may change: +1 or -1, row, bit
    used = 0; S = []
    for d, _ in sum(P, []):
        for v in d: used |= v
    for bit in (1 << i for i in range(1, 10)):
        if used & bit: continue
        top = next((y for y in range(20) if b[y] & bit), 20)
        if 6 < top: S.append((1, top - 1, bit))
        if top < 20 and (top == 19 or b[top + 1] & bit): S.append((-1, top, bit))
    return S
def change(b, P, S):
    c = b[:]
    for _, y, bit in S: c[y] ^= bit
    if FULL in c: return None
    A = []
    for ways in P: # every way must give the same board
        z = [after(c, d, g) for d, g in ways]
        if None in z or any(x != z[0] for x in z): return None
        A.append(z[0])
    return None if len(set(map(tuple, A))) < len(A) else [c] + A
def make(big, n, out):
    G = {}
    for r in csv.reader(open(big)): G.setdefault((r[0], r[1], r[2]), []).append(r)
    rng = random.Random(24); keys = sorted(G); rng.shuffle(keys); F = {k: open(f'{out}/{k}.pos', 'w') for k in ('same', 'fewer', 'one', 'two')}; kept = seen = 0; O = open(out + '/orig.csv', 'w'); why = {}
    for k in keys:
        if kept == n: break
        g = G[k]; b = rows(g[0][7]); A = [rows(r[8]) for r in g]; left = int(g[0][3]); seen += 1
        if left < 20: why['near the end'] = why.get('near the end', 0) + 1; continue
        P = [placed(b, a) for a in A]
        if [] in P: why['piece unclear'] = why.get('piece unclear', 0) + 1; continue
        assert all(after(b, *p) == a for ways, a in zip(P, A) for p in ways)
        S = spots(b, P); one = [c for s in S if (c := change(b, P, [s]))]; two = [c for s, t in itertools.combinations(S, 2) if s[0] != t[0] and s[2] != t[2] and (c := change(b, P, [s, t]))]
        if not one or not two: why['no cell to change'] = why.get('no cell to change', 0) + 1; continue
        kept += 1
        for name, h, B in (('same', left, [b] + A), ('fewer', left - 4, [b] + A), ('one', left, rng.choice(one)), ('two', left, rng.choice(two))):
            print(g[0][0], g[0][1], h, kept, *map(text, B), sep=',', file=F[name])
        for r in g: print(*r, sep=',', file=O)
    print(f'{kept} positions of {seen} looked at; left out: {why}')
if __name__ == '__main__' and sys.argv[1] == 'make': make(sys.argv[2], int(sys.argv[3]), sys.argv[4])

def read(d):
    names = ['same', 'other', 'fewer', 'one', 'two']; label = dict(same='e. same board, new deals', other='a. another player', fewer='b. 4 fewer pieces left', one='c. one cell changed', two='d. two cells changed')
    O = list(csv.reader(open(d + '/orig.csv'))); first = np.array([r[4] == '0' for r in O]); at = np.cumsum(first) - 1; start = np.flatnonzero(first)[at]
    races = {}; race = np.array([races.setdefault((r[0], r[1]), len(races)) for r in O]); n = len(races); W = np.random.default_rng(1).multinomial(n, [1 / n] * n, 2000); rival = ~first
    def gaps(f): v = np.array([[float(r[6]), float(r[11]), float(r[12])] for r in csv.reader(open(f))]); assert len(v) == len(O); return (v - v[start])[rival]
    G = {k: gaps(f'{d}/{k}.csv') for k in ['orig'] + names}; T = {k: gaps(f'{d}/start-{k}.csv')[:, 0] for k in ['orig'] + names}; race = race[rival]
    def over(g, m): s, c = np.polyfit(g[m, 0], g[m, 1:].mean(1), 1); return g[:, 1:] - (s * g[:, :1] + c)
    def share(x, y, m): # noise-free correlation of the leftovers of two sets, and its bootstrap over races
        L, R = over(G[x], m), over(G[y], m); q = [L.mean(1) * R.mean(1), L[:, 0] * L[:, 1], R[:, 0] * R[:, 1]]; S = [np.bincount(race[m], v[m], n) for v in q]
        f = lambda t: t[0] / np.sqrt(np.maximum(t[1], 1) * np.maximum(t[2], 1)); return f([v.sum() for v in S]), f([W @ v for v in S]), [v[m].mean() for v in q]
    def plain(x, y, m): # the same for numbers without noise: about their own means
        x, y = x[m] - x[m].mean(), y[m] - y[m].mean(); S = [np.bincount(race[m], v, n) for v in (x * y, x * x, y * y)]; f = lambda t: t[0] / np.sqrt(t[1] * t[2]); return f([v.sum() for v in S]), f([W @ v for v in S]).std()
    print(f'{first.sum()} positions, {rival.sum()} rival landings, {n} races')
    everyone = np.ones(rival.sum(), bool); B = {}
    for title, near in (('all rival landings', None), ('only where the search moves the gap by less than 10 points', 10)):
        print(title + '\n' + ' ' * 28 + 'leftover shared   the search\'s gap shared   what the fit taught shared   landings   leftover variance, original and this set')
        for k in names:
            m = everyone if near is None else abs(G[k][:, 0] - G['orig'][:, 0]) < near; a, e, q = share('orig', k, m); b, eb = plain(G['orig'][:, 0], G[k][:, 0], m); t, et = plain(G['orig'][:, 0] - T['orig'], G[k][:, 0] - T[k], m)
            print(f'{label[k]:27} {a:5.2f} +/- {e.std():.2f}   {b:5.2f} +/- {eb:.2f}            {t:5.2f} +/- {et:.2f}               {m.sum():5}      {q[1]:.0f} {q[2]:.0f}'); B[k, near] = a, e
    for near in (None, 10):
        a = np.mean([B[k, near][0] for k in ('one', 'two')]); e = np.mean([B[k, near][1] for k in ('one', 'two')], 0); print(f"mean of c and d, {'all' if near is None else 'where the search moves by less than 10'}: {a:.2f} +/- {e.std():.2f}, below e by {B['same', near][0] - a:.2f} +/- {(B['same', near][1] - e).std():.2f}")
    for k in ('same', 'one', 'two'): # the playouts' whole gap, nothing taken off
        x, y = [G[z][:, 1:] - G[z][:, 1:].mean(0) for z in ('orig', k)]; print(f"{label[k]}: playouts' own gap shared {(x.mean(1) * y.mean(1)).sum() / np.sqrt((x[:, 0] * x[:, 1]).sum() * (y[:, 0] * y[:, 1]).sum()):.2f}, the search moves its gap by {np.median(abs(G[k][:, 0] - G['orig'][:, 0])):.0f} points (median)")

if __name__ == '__main__' and sys.argv[1] == 'read': read(sys.argv[2])
