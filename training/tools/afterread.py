"""Groups of networks on the same races, luck out: python3 tools/afterread.py NAME=A.csv,B.csv ... [-- NAME/NAME ...]     files from tools/netrace.sh
Tetrises a race with the luck of the pieces taken out as in tools/luck.py, each network by itself and each group as the mean of its networks, race by race."""
import sys, numpy as np
from luck import less, load, stat
args = sys.argv[1:]; cut = args.index('--') if '--' in args else len(args); G = {}
for a in args[:cut]: n, f = a.split('='); G[n] = [load(x) for x in f.split(',')]
keys = sorted(set.intersection(*(set(s) for g in G.values() for s in g))); col = lambda s, c: np.array([float(s[k][c]) for k in keys]); print(len(keys), 'races each')
for n, g in G.items():
    for i, s in enumerate(g):
        u, e = stat(less(list(col(s, 'tetrises')), list(col(s, 'luck')))[0]); t = stat(list(col(s, 'tetrises'))); l = stat(list(col(s, 'luck')))
        print(f"{n} {i + 1}: luck out {u:.3f} +/- {e:.3f}, plain {t[0]:.2f} +/- {t[1]:.2f}, topped out {100 * col(s, 'topped').mean():.1f}%, Tetris rate {400 * col(s, 'tetrises').sum() / col(s, 'lines').sum():.1f}%, NES {col(s, 'nes').mean():.0f}, average luck {l[0]:+.0f} +/- {l[1]:.0f}")
M = {n: {c: np.mean([col(s, c) for s in g], 0) for c in ('tetrises', 'luck', 'nes', 'topped')} for n, g in G.items()}
def diff(title, a, b):
    d = {c: a[c] - b[c] for c in a}; u = stat(less(list(d['tetrises']), list(d['luck']))[0]); p = stat(list(d['tetrises'])); q = stat(list(d['nes'])); r = stat(list(100 * d['topped']))
    print(f"{title}: luck out {u[0]:+.3f} +/- {u[1]:.3f} ({u[0] / u[1]:+.1f} errors), plain {p[0]:+.3f} +/- {p[1]:.3f}, NES {q[0]:+.0f} +/- {q[1]:.0f}, topped out {r[0]:+.1f} +/- {r[1]:.1f} points")
one = lambda s: {c: col(s, c) for c in ('tetrises', 'luck', 'nes', 'topped')}
for p in args[cut + 1:]:
    a, b = p.split('/'); diff(f'{a} less {b}', M[a], M[b])
    if len(G[a]) > 1:
        for i, s in enumerate(G[a]): diff(f'  {a} {i + 1} less {b}' + (f' {i + 1}' if len(G[b]) > 1 else ''), one(s), one(G[b][i]) if len(G[b]) > 1 else M[b])
