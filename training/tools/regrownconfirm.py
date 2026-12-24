"""Read the regrown dial's confirmation: python3 tools/regrownconfirm.py [races.csv] (from training/)"""
import csv, sys
import numpy as np
F = sys.argv[1] if len(sys.argv) > 1 else 'results/confirmation-10000-regrown.csv'
S = {}
for r in csv.DictReader(open(F)):
    t = float(r['tetrises'])
    S.setdefault(r['player'], {})[r['block'], int(r['race'])] = (
        t, t - float(r['luck']), float(r['nes']) / 12000, float(r['topped']))
P = list(S)
K = sorted(S[P[0]])
assert len(K) == 512 and all(sorted(S[p]) == K for p in P)
A = {p: np.array([S[p][k] for k in K]) for p in P}
se = lambda x: x.std(ddof=1) / len(x) ** .5
f = lambda x: f'{x.mean():.2f} +/- {se(x):.2f}'
for p in P:
    a = A[p]
    print(f'{p}: Tetrises {f(a[:, 0])}, less luck {f(a[:, 1])}, NES {f(a[:, 2])}%, '
          f'ended early {a[:, 3].sum():.0f}, no Tetris {(a[:, 0] == 0).sum()}')
for p in P[1:]:
    d = A[p] - A[P[0]]
    b = (A[p][:, 3] == 0) & (A[P[0]][:, 3] == 0)
    print(f'{p} less {P[0]}: less luck {f(d[:, 1])} ({d[:, 1].mean() / se(d[:, 1]):.1f} se), '
          f'plain {f(d[:, 0])}, NES {f(d[:, 2])}, ahead in {(d[:, 0] > 0).sum()}')
    for c in sorted({k[0] for k in K}):
        print('  block', c, f(d[[k[0] == c for k in K], 1]))
    print(f'  both finish {b.sum()}: plain {f(d[b, 0])}, less luck {f(d[b, 1])}')
    ok = d[:, 1].mean() / se(d[:, 1])
    print('  record rule' if p == 'candidate' else '  equal-time rule',
          (d[:, 1].mean() >= 3 and ok > 3) if p == 'candidate' else ok > 2)
