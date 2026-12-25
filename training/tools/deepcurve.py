"""Read tools/deepcurve.sh's races. Tetrises less luck, paired race by race; an error is the larger of by race and by part of 8 races.
python3 tools/deepcurve.py OUTDIR pick              the candidates on block 24 against one another
python3 tools/deepcurve.py OUTDIR curve NAME.. > curve.csv    the curve on blocks 600-601, in the order given. Stored rows: ordinary, close40, ordinary6. Needs OUTDIR/times.csv. Refuses until every race is in
python3 tools/deepcurve.py OUTDIR join NAME..  > races.csv    every new race of the curve"""
import csv, glob, sys
import numpy as np
O, what, names = sys.argv[1], sys.argv[2], sys.argv[3:]
STORED = {'ordinary': ('new-pruner-97', 'grown97'), 'close40': ('deeper-40', 'deeper40'), 'ordinary6': ('more-time', 'more-time')}
COLS = 'tetrises luck nes pieces lines points'.split()
def row(r): return [float(r.get(c) or 'nan') for c in COLS]
def new(name, blocks):
    G = {}
    for b in blocks:
        for f in glob.glob(f'{O}/races/{name}-{b}-*.luck'):
            C = {r['race']: r for r in csv.DictReader(open(f[:-5] + '.csv'))}
            for r in csv.DictReader(open(f)): c = C[r['race']]; assert c['tetrises'] == r['tetrises']; G[int(b), int(r['race'])] = row({**c, 'luck': r['luck']})
    assert len(G) == 256 * len(blocks), f'{name}: {len(G)} of {256 * len(blocks)} races, not read'
    return G
def old(name, blocks):
    f, p = STORED[name]; G = {(int(r['block']), int(r['race'])): row(r) for r in csv.DictReader(open(f'results/grown-dial/{f}.csv')) if r['player'] == p and int(r['block']) in blocks}
    assert len(G) == 256 * len(blocks), name; return G
def stat(x):
    by = x.reshape(-1, 8).mean(1); q = np.sort((x - x.mean()) ** 2)
    return x.mean(), max(x.std(ddof=1) / len(x) ** .5, by.std(ddof=1) / len(by) ** .5), 100 * q[-10:].sum() / max(q.sum(), 1e-9)
def table(names, blocks):
    P = {}
    for n in names: G = (old if n in STORED else new)(n, blocks); P[n] = np.array([G[k] for k in sorted(G)])
    return P
out = lambda P, n: P[n][:, 0] - P[n][:, 1]
if what == 'pick':
    groups = [('0.1 ms', 'near100 one3less one2'), ('0.2 ms', 'one3 near100c13 near250c13 two50'), ('0.4 ms', 'near250c40 near250c80 two100less two100')]
    P = table(' '.join(g for _, g in groups).split(), [24])
    for t, g in groups:
        best = max(g.split(), key=lambda n: out(P, n).mean()); print('near', t)
        for n in sorted(g.split(), key=lambda n: -out(P, n).mean()):
            m, s, _ = stat(out(P, n)); d, e, big = stat(out(P, n) - out(P, best)); print(f'  {n:11} {m:6.1f} +/- {s:.1f}   less the best {d:+5.1f} +/- {e:.1f}   ended early {(P[n][:, 3] < 10000).sum():3} of 256')
elif what == 'join':
    w = csv.writer(sys.stdout, lineterminator='\n'); w.writerow(['player', 'block', 'race'] + COLS)
    for n in names:
        if n not in STORED: G = new(n, [600, 601]); [w.writerow([n, *k] + ['%g' % x if x == int(x) else '%.4f' % x for x in G[k]]) for k in sorted(G)]
else:
    P = table(names, [600, 601]); T = {}
    for n, i, ms in csv.reader(open(O + '/times.csv')): T.setdefault(n, []).append(float(ms))
    print('name,ms_a_move,tetrises,error,plain,plain_error,less_record,its_error,plain_less_record,its_error,ten_largest_percent,tetris_rate,nes_percent,ended_early,average_luck,its_error')
    # two stored rows have no lines: .4 a piece, less what's left on the board, taken from the other rows' races that finished, and that ended early
    L = np.vstack([P[n] for n in names if not np.isnan(P[n][:, 4]).any()]); L = {e: (.4 * L[:, 3] - L[:, 4])[(L[:, 3] < 10000) == e].mean() for e in (False, True)}
    lines = lambda n: np.where(np.isnan(P[n][:, 4]), .4 * P[n][:, 3] - np.where(P[n][:, 3] < 10000, L[True], L[False]), P[n][:, 4]).sum()
    for n in names:
        a, b, l = stat(out(P, n)), stat(P[n][:, 0]), stat(P[n][:, 1]); d, e = stat(out(P, n) - out(P, 'record')), stat(P[n][:, 0] - P['record'][:, 0]); r = 400 * P[n][:, 0].sum() / lines(n)
        print(n, f'{np.median(T[n]):.3f}', *('%.2f' % x for x in (*a[:2], *b[:2], *d[:2], *e[:2], d[2])), '%.1f' % r, '%.2f' % (P[n][:, 2].mean() / 1.2e4), (P[n][:, 3] < 10000).sum(), *('%.2f' % x for x in l[:2]), sep=',')
    for a, b in (('close160', 'record'), ('close40', 'record'), ('close160', 'close40'), ('close40', 'ordinary4'), ('close160', 'ordinary6'), ('ordinary6', 'ordinary4'), ('ordinary4', 'ordinary'), ('record', 'ordinary')):
        if a in P and b in P: d, e, big = stat(out(P, a) - out(P, b)); q = stat(P[a][:, 0] - P[b][:, 0]); print(f'{a} less {b}: luck out {d:+.2f} +/- {e:.2f}, {d / e:+.1f} errors; as played {q[0]:+.2f} +/- {q[1]:.2f}; ten largest races hold {big:.0f}%', file=sys.stderr)
