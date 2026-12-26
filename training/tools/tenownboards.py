"""Are a network's values nearer the truth on boards from its own line's games? (PLAN.md, "on boards from their own games")
  python3 tools/tenownboards.py join OUT.bin SPOTS...                       the landings of several lists (src/tenspots.c) in one, each once
  python3 tools/tenownboards.py good OUT BANK JOINED.bin A.csv B.csv        OUT.bin and OUT.csv: of the positions with 2 or more, the landings that keep 90% of the best, by the mean of A's and B's values two pieces on (tenteachers values), so neither line picks alone
  python3 tools/tenownboards.py read OUT.csv LIST... -- FIRST NAME...       LIST: a name whose LIST.csv is from good, with LIST-JUDGE.csv for both judges (d1, rows8: tenteachers full) and LIST-NAME.csv for each network's values
The first LIST and FIRST network are compared with. Errors as in tools/tenfulljudge.py: squared % of the chance among good landings, half the playouts against the other half, the luck out, positions weighed by the chance at stake."""
import sys, struct, csv, numpy as np
N, T = 112, struct.Struct('2i2f100s'); how = sys.argv[1]; key = lambda b, i: struct.unpack_from('3i', b, i)
def values(f): return {(int(x[0]), int(x[1])): [float(v) for v in x[3:7]] for x in (l.split(',', 8) for l in open(f))}
if how == 'join':
    d = {}
    for f in sys.argv[3:]:
        b = open(f, 'rb').read(); d.update({key(b, i)[:2]: b[i:i + N] for i in range(0, len(b), N)})
    open(sys.argv[2], 'wb').write(b''.join(d[k] for k in sorted(d))); print(len(d), 'landings')
if how == 'good':
    out, bank, joined = sys.argv[2:5]; V = [values(f) for f in sys.argv[5:7]]; b = open(joined, 'rb').read(); pos = {}; B = open(bank, 'rb').read()
    for i in range(0, len(b), N): p, j, n = key(b, i); pos.setdefault(p, []).append((j, n, b[i:i + N]))
    o = open(out + '.bin', 'wb'); c = open(out + '.csv', 'w'); k = m = 0
    for p, L in sorted(pos.items()):
        v = np.array([[x[p, j][2] for j, _, _ in L] for x in V]); top = v.max(1)
        if min(top) <= 0: continue
        s = (v / top[:, None]).mean(0); g = np.flatnonzero(s >= .9 * s.max())
        if len(g) < 2: continue
        take = T.unpack_from(B, p * T.size)[3]; print(p, L[0][1], '%.6g' % take, '%.6g' % v[:, g].mean(), *(L[i][0] for i in g), sep=',', file=c); o.write(b''.join(L[i][2] for i in g)); k += 1; m += len(g)
    print(k, 'positions with', m, 'good landings, of', len(pos))
if how == 'read':
    rng = np.random.default_rng(4); at = sys.argv.index('--'); lists, names = sys.argv[3:at], sys.argv[at + 1:]; judges = ('d1', 'rows8'); rows = [['boards', 'judge', 'values', 'network', 'squared_error', 'se', 'less_first', 'se', 'change_from_first_boards', 'se']]; E = {}
    cen = lambda h: h - h.mean(0)
    for L in lists:
        J = []
        for q in judges:
            d = {}
            for l in open(f'{L}-judge-{q}.csv'): x = np.array(l.split(','), float); d[int(x[0]), int(x[1])] = (x[3::2], x[4::2])
            J.append(d)
        V = [values(f'{L}-{n}.csv') for n in names]; P = []
        for l in open(L + '.csv'):
            x = l.split(','); p = int(x[0]); g = [int(j) for j in x[4:]]; n = int(x[1]); P.append(dict(a=sum(n >= c for c in (15, 30, 50, 75)), s=float(x[3]), w=float(x[3]) / float(x[2]), x=[np.stack([j[p, i][0] for i in g]) for j in J], l=[np.stack([j[p, i][1] for i in g]) for j in J], v=np.array([[v[p, i] for i in g] for v in V])))
        for q in range(2): # the luck out: one slope for each stretch and judge
            for a in {p['a'] for p in P}:
                I = [p for p in P if p['a'] == a]; X = np.concatenate([cen(p['x'][q] / p['s']).ravel() for p in I]); U = np.concatenate([cen(p['l'][q] / p['s']).ravel() for p in I]); b = X @ U / (U @ U)
                for p in I: p.setdefault('t', []).append((p['x'][q] - b * p['l'][q]) / p['s'])
        w = np.array([p['w'] for p in P]); d = np.array([p['v'].shape[1] - 1 for p in P]); B = [slice(None)] + [rng.integers(0, len(P), len(P)) for _ in range(2000)]; print(L, len(P), 'positions,', d.sum() + len(P), 'landings')
        for t, qs in (('both', (0, 1)), ('d1', (0,)), ('rows8', (1,))):
            for h, what in enumerate(('own value', 'one piece on', 'two on', 'three on')):
                for n, name in enumerate(names):
                    o = np.zeros(len(P))
                    for k, p in enumerate(P):
                        g = p['v'][n, :, h]; g = cen(g / g.mean()); e = [g - cen(np.mean([p['t'][q][:, z::2].mean(1) / p['t'][q].mean() for q in qs], 0)) for z in (0, 1)]; o[k] = e[0] @ e[1]
                    E[L, t, what, name] = np.array([1e4 * (w[i] @ o[i]) / (w[i] @ d[i]) for i in B])
                    e = E[L, t, what, name]; f = e - E[L, t, what, names[0]]; f0 = E[lists[0], t, what, name] - E[lists[0], t, what, names[0]]; c = f - f0
                    rows.append([L.split('/')[-1], t, what, name] + ['%.2f' % z for y in (e, f, c) for z in (y[0], y[1:].std())]); print(*rows[-1], sep=' | ')
    csv.writer(open(sys.argv[2], 'w'), lineterminator='\n').writerows(rows)
