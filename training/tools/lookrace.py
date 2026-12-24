"""The look four ahead at close calls against the record player: python3 tools/lookrace.py DIR FIRST LAST. Prints nothing until every race is there. Luck out as tools/luck.py: less its slope on luck from the other half."""
import csv, glob, sys, luck
d, a, b = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]); keys = [(j, i) for j in range(a, b + 1) for i in range(256)]; G = {}
for p in ('plain', 'look'):
    G[p] = {(int(r['block']), int(r['race'])): r for f in glob.glob(f'{d}/{p}-*.csv') for r in csv.DictReader(open(f))}
    if not set(keys) <= set(G[p]): sys.exit(f'{p}: {len(set(keys) - set(G[p]))} races missing')
col = lambda p, c: [float(G[p][k][c]) for k in keys]; f = lambda v: '%+.3f +/- %.3f' % luck.stat(v)
for p, name in (('plain', 'record player'), ('look', 'with the look')):
    t, l = col(p, 'tetrises'), col(p, 'luck'); n = sum(col(p, 'pieces')); print(f"{name}: {len(keys)} races, Tetrises luck out {f(luck.less(t, l)[0])}, plain {f(t)}, Tetris rate {400 * sum(t) / sum(col(p, 'lines')):.1f}%, NES {luck.stat(col(p, 'nes'))[0] / 408:.2f} +/- {luck.stat(col(p, 'nes'))[1] / 408:.2f}% of the most, topped out {100 * luck.stat(col(p, 'topped'))[0]:.1f}%, luck {f(col(p, 'luck'))} points, {1000 * sum(col(p, 'seconds')) / n:.2f} ms a move in the races")
print('close calls %.1f, changed %.1f, landings four ahead %.0f a race' % tuple(luck.stat(col('look', c))[0] for c in ('close', 'changed', 'looked')))
D = lambda c: [x - y for x, y in zip(col('look', c), col('plain', c))]; t, l = D('tetrises'), D('luck'); o = luck.less(t, l)[0]; m, s = luck.stat(o)
print(f'THE TEST, luck out: {f(o)}, {m / s:.1f} errors'); print('plain', f(t), '  NES points of the most', '%+.2f +/- %.2f' % tuple(x / 408 for x in luck.stat(D('nes'))), '  topped out', '%+.1f +/- %.1f points' % tuple(100 * x for x in luck.stat(D('topped'))))
for j in range(a, b + 1): v = o[(j - a) * 256:(j - a + 1) * 256]; print('block', j, f(v))
