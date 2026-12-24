"""Tetrises against time a move on one set of races: python3 tools/timecurve.py CURVE_DIR LOOK_DIR [TIMES.csv] > curve.csv
A setting is left out until all 1,024 races are in. Luck out as tools/luck.py. Less the usual setting, and the look less plain search at its time, pair the same races. TIMES.csv: name,ms."""
import csv, glob, sys, luck
C, L = sys.argv[1:3]; T = {r[0]: [] for r in csv.reader(open(sys.argv[3]))} if len(sys.argv) > 3 else {}
for r in csv.reader(open(sys.argv[3])) if T else []: T[r[0]].append(float(r[1]))
keys = [(j, i) for j in range(896, 900) for i in range(256)]; G = {}
for name, d, p in [(n, C, n) for n in ('t0.2', 't0.4')] + [('usual', L, 'plain')] + [(n, C, n) for n in ('t2.4', 't6', 't20', 'tlook')] + [('look', L, 'look')]:
    g = {(int(r['block']), int(r['race'])): r for f in glob.glob(f'{d}/{p}-*.csv') for r in csv.DictReader(open(f))}
    if set(keys) <= set(g): G[name] = g
    else: print(f'{name}: {len(g)} of 1024 races, not read', file=sys.stderr)
col = lambda p, c: [float(G[p][k][c]) for k in keys]
def less(a, b): return luck.stat(luck.less([x - y for x, y in zip(col(a, 'tetrises'), col(b, 'tetrises'))], [x - y for x, y in zip(col(a, 'luck'), col(b, 'luck'))])[0])
print('name,ms_a_move,ms_in_the_races,tetrises,error,plain,plain_error,less_usual,its_error,tetris_rate,nes_percent,topped_out_percent')
for p in G:
    t = col(p, 'tetrises'); a = luck.stat(luck.less(t, col(p, 'luck'))[0]); b = luck.stat(t); d = less(p, 'usual') if p != 'usual' else (0, 0)
    print(p, f'{sum(T[p]) / len(T[p]):.3f}' if p in T else '', '%.3f' % (1000 * sum(col(p, 'seconds')) / sum(col(p, 'pieces'))), *('%.3f' % x for x in (*a, *b, *d)), '%.1f' % (400 * sum(t) / sum(col(p, 'lines'))), '%.2f' % (luck.stat(col(p, 'nes'))[0] / 408), '%.1f' % (100 * luck.stat(col(p, 'topped'))[0]), sep=',')
if 'tlook' in G: m, s = less('look', 'tlook'); print(f'THE TEST, the look less plain search at its time, luck out: {m:+.3f} +/- {s:.3f}, {m / s:.1f} errors', file=sys.stderr)
