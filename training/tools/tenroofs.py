"""The slide under a roof (PLAN.md).
  python3 tools/tenroofs.py share OUT.csv BASE.csv NAME.csv ...     from src/tenroofs.c: the share of the summed chance that games with a roofed board hold, less BASE's, deals resampled
  python3 tools/tenroofs.py draw OUT N SPOTS...                    N roofed boards in proportion to the chance there, and N without a gap, each with the same pieces to come as one of those and the nearest chance: OUT (for FROM) and OUT.csv
  python3 tools/tenroofs.py play OUT.csv BOARDS DIR FIRST NAME...  DIR/NAME-BOARD.csv from src/tentime.c with FROM: NAME's chance over FIRST's on roofed boards over that on ordinary ones, luck out, each board counted alike, boards resampled"""
import csv, os, sys, numpy as np
rng = np.random.default_rng(7); how, out = sys.argv[1:3]; name = lambda p: os.path.basename(p).removesuffix('.csv').removeprefix('count-')
if how == 'share':
    G = {name(p): np.genfromtxt(p, delimiter=',', skip_header=1) for p in sys.argv[3:]}; rows = [['network', 'games', 'games_with_roof_percent', 'share_of_tens_percent', 'se', 'less_first', 'se', 'chance_percent_in_roof_games', 'chance_percent_in_others']]; first = None
    n = len(next(iter(G.values()))); B = np.vstack([np.ones(n)] + [np.bincount(rng.integers(0, n, n), minlength=n) for _ in range(1000)]); S = {}
    def add(k, g, s):
        global first
        first = s if first is None else first; d = s - first; r = [k, n, '%.2f' % (100 * g[0]), '%.2f' % s[0], '%.2f' % s[1:].std(), '%.2f' % d[0], '%.2f' % d[1:].std(), *('%.4f' % v for v in g[1:])]; rows.append(r); print(*r, sep=',')
    print(*rows[0], sep=',')
    for k, g in G.items(): assert (g[:, 0] == next(iter(G.values()))[:, 0]).all(); c, r = g[:, 1], (g[:, 4] > 0) & (g[:, 6] > 1e-6); S[k] = (r.mean(), 1225 * (c * r).mean(), 1225 * (c * ~r).mean()), 100 * (B @ (c * r)) / (B @ c); add(k, *S[k])
    if len(G) > 2: k = list(G)[1:]; add('mean of ' + ' '.join(k), np.mean([S[x][0] for x in k], 0), np.mean([S[x][1] for x in k], 0))
    csv.writer(open(out, 'w'), lineterminator='\n').writerows(rows)
if how == 'draw':
    N = int(sys.argv[3]); R = []
    for p in sys.argv[4:]:
        b = open(p, 'rb').read(); c = list(csv.DictReader(open(p + '.csv'))); z = len(b) // len(c); assert z * len(c) == len(b); R += [(int(x['landing']), int(x['left']), float(x['chance']), os.path.basename(p), x['game'], b[i * z:i * z + z]) for i, x in enumerate(c)]
    roof = [r for r in R if r[0]]; w = np.array([r[2] for r in roof]); take = [roof[i] for i in rng.choice(len(roof), N, replace=False, p=w / w.sum())]; plain = [r for r in R if not r[0]]; used = set(); L = list(take)
    for r in take: i = min((i for i, q in enumerate(plain) if q[1] == r[1] and i not in used), key=lambda i: abs(np.log(plain[i][2] / r[2]))); used.add(i); L.append(plain[i])
    open(out, 'wb').write(b''.join(r[5] for r in L)); f = csv.writer(open(out + '.csv', 'w'), lineterminator='\n'); f.writerow(['board', 'roofed', 'left', 'chance', 'from', 'game']); f.writerows([i, r[0], r[1], r[2], r[3], r[4]] for i, r in enumerate(L)); print(len(roof), 'roofed to draw from;', N, 'and', N)
if how == 'play':
    B = list(csv.DictReader(open(sys.argv[3]))); names = sys.argv[5:]; V = {}
    for n in names:
        D = [np.genfromtxt(f'{sys.argv[4]}/{n}-{i}.csv', delimiter=',', skip_header=1)[:, 3:5] for i in range(len(B))]; c, l = np.stack([d[:, 0] for d in D]), np.stack([d[:, 1] for d in D]); s = np.array([float(b['chance']) for b in B])[:, None]; x, u = c / s, l / s
        o = np.empty_like(x)
        for z in (0, 1): h = np.arange(x.shape[1]) % 2 == z; a = u[:, ~h].ravel(); y = (x[:, ~h] - x[:, ~h].mean(1, keepdims=True)).ravel(); o[:, h] = x[:, h] - (a @ y) / (a @ a) * u[:, h]
        V[n] = o.mean(1)
    roofed = np.array([b['roofed'] != '0' for b in B]); rows = [['network', 'less_than_two_errors_of_1', 'boards', 'chance_over_firsts', 'se']]; rows = [['network', 'boards', 'number', 'chance_over_firsts', 'se']]
    for n in names[1:]:
        q = {}
        for k, m in (('roofed', roofed), ('ordinary', ~roofed)): a, b = V[n][m], V[names[0]][m]; I = rng.integers(0, len(a), (4000, len(a))); q[k] = np.concatenate([[a.sum() / b.sum()], a[I].sum(1) / b[I].sum(1)]); rows.append([n, k, m.sum(), '%.3f' % q[k][0], '%.3f' % q[k][1:].std()])
        r = q['roofed'] / q['ordinary']; rows.append([n, 'roofed over ordinary', '', '%.3f' % r[0], '%.3f' % r[1:].std()])
    for r in rows: print(*r, sep=',')
    csv.writer(open(out, 'w'), lineterminator='\n').writerows(rows); f = csv.writer(open(out.replace('.csv', '-boards.csv'), 'w'), lineterminator='\n'); f.writerow(['board', 'roofed', 'left', *names]); f.writerows([b['board'], b['roofed'], b['left'], *('%.5g' % (V[n][i] * float(b['chance'])) for n in names)] for i, b in enumerate(B))
