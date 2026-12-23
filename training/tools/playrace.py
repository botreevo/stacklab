"""Players that play their close calls out, against the best player's ordinary races: python3 tools/playrace.py DIR K [K2]
DIR has kK-BLOCK-RACE.csv from tools/playrace.sh. The ordinary player's races come from results/playouts/races-leaffit-then-playouts.csv.gz (blocks 0-15).
Prints nothing until every file of the blocks asked for is there: BLOCKS=0-1. With K2 also K2 less K on the same races. Luck out as tools/luck.py: less its slope on luck from the other half."""
import csv, glob, gzip, os, sys
import luck
d, Ks = sys.argv[1], sys.argv[2:]; a, b = map(int, os.environ.get('BLOCKS', '0-1').split('-')); keys = [(j, i) for j in range(a, b + 1) for i in range(256)]
base = {(int(r['block']), int(r['race'])): r for r in csv.DictReader(gzip.open(os.path.dirname(__file__) + '/../results/playouts/races-leaffit-then-playouts.csv.gz', 'rt')) if r['player'] == 'leaffit-then-playouts-1'}
G = {'ordinary': base}
for K in Ks:
    G[K] = {(int(r['block']), int(r['race'])): r for f in glob.glob(f'{d}/k{K}-*-*.csv') for r in csv.DictReader(open(f))}
    if not set(keys) <= set(G[K]): sys.exit(f'K={K}: {len(set(keys) - set(G[K]))} races missing')
col = lambda g, c: [float(g[k][c]) for k in keys]; f = lambda v: '%.3f +/- %.3f' % luck.stat(v)
for n, g in G.items():
    t, l = col(g, 'tetrises'), col(g, 'luck'); print(f"{n:9} {len(keys)} races   Tetrises {f(t)}   less luck {f(luck.less(t, l)[0])}   NES % {luck.stat(col(g, 'nes'))[0] / 408:.2f}   topped {100 * luck.stat(col(g, 'topped'))[0]:.1f}%   luck {luck.stat(l)[0]:+.0f} +/- {luck.stat(l)[1]:.0f}", end='')
    print('' if n == 'ordinary' else '   a race: close %.1f, changed %.1f, playouts %.0f, core-seconds %.0f' % tuple(luck.stat(col(g, c))[0] for c in ('close', 'changed', 'playouts', 'seconds')))
P = [(k, 'ordinary') for k in Ks] + ([(Ks[1], Ks[0])] if len(Ks) > 1 else [])
for x, y in P:
    t, l = ([p - q for p, q in zip(col(G[x], c), col(G[y], c))] for c in ('tetrises', 'luck')); print(f'{x} less {y}: luck out {f(luck.less(t, l)[0])}   plain {f(t)}')
