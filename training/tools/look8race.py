"""The cheap look at about 8 ms a move against ordinary search in the same time and the record player: python3 tools/look8race.py DIR. Prints nothing until every race is there. Luck out as tools/luck.py."""
import csv, glob, sys, luck
d = sys.argv[1]; a, b = 964, 979; keys = [(j, i) for j in range(a, b + 1) for i in range(256)]; G = {}; N = {'look': 'cheap look', 'plain': 'ordinary search, same time', 'usual': 'record player'}
for p in N:
    G[p] = {(int(r['block']), int(r['race'])): r for f in glob.glob(f'{d}/{p}-*.csv') for r in csv.DictReader(open(f))}
    if set(keys) != set(G[p]): sys.exit(f'{p}: {len(set(keys) - set(G[p]))} races missing')
col = lambda p, c: [float(G[p][k][c]) for k in keys]; f = lambda v: '%+.3f +/- %.3f' % luck.stat(v)
for p in N:
    t, l = col(p, 'tetrises'), col(p, 'luck'); n = sum(col(p, 'pieces')); s = luck.stat(col(p, 'nes')); print(f"{N[p]}: {len(keys)} races, Tetrises luck out {f(luck.less(t, l)[0])}, plain {f(t)}, Tetris rate {400 * sum(t) / sum(col(p, 'lines')):.1f}%, NES {s[0] / 408:.2f} +/- {s[1] / 408:.2f}% of the most, topped out {100 * luck.stat(col(p, 'topped'))[0]:.1f}%, {1000 * sum(col(p, 'seconds')) / n:.2f} ms a move in the races")
print('the look, a race: close calls %.1f, changed %.1f, landings four ahead %.0f' % tuple(luck.stat(col('look', c))[0] for c in ('close', 'changed', 'looked')))
for x, y in (('look', 'plain'), ('look', 'usual'), ('plain', 'usual')):
    D = lambda c: [u - v for u, v in zip(col(x, c), col(y, c))]; t, l = D('tetrises'), D('luck'); o = luck.less(t, l)[0]; m, s = luck.stat(o)
    print(f"{'THE TEST, ' if y == 'plain' else ''}{N[x]} less {N[y]}: luck out {f(o)}, {m / s:.2f} errors; plain {f(t)}; NES", '%+.2f +/- %.2f of the most;' % tuple(v / 408 for v in luck.stat(D('nes'))), 'topped out %+.1f +/- %.1f points' % tuple(100 * v for v in luck.stat(D('topped'))))
    print('   blocks', ' '.join('%+.2f' % luck.stat(o[i * 256:i * 256 + 256])[0] for i in range(b - a + 1)))
