"""The gate with search for 46,800 more updates of the 10,000-piece dial (PLAN.md): new networks' races on blocks 600-603 less the record player's
stored ones, luck out.  python3 tools/moregate.py A.csv B.csv C.csv     joined dialluck output, 1,024 races each. The gate is on their mean."""
import csv, sys
import numpy as np
V = lambda r: (float(r['tetrises']) - float(r['made']) - float(r['lost']), float(r['tetrises']), float(r['topped']))
old = {(int(r['block']), int(r['race'])): V(r) for r in csv.DictReader(open('results/grown-dial/new-pruner-97.csv')) if r['player'] == 'grown97' and 600 <= int(r['block']) <= 603}
K = sorted(old); assert len(K) == 1024; new = []
for f in sys.argv[1:]:
    rows = list(csv.DictReader(open(f))); d = {(int(r['block']), int(r['race'])): V(r) for r in rows}; assert len(rows) == 1024 and sorted(d) == K, f; new.append(d)
O = np.array([old[k] for k in K]); N = np.array([[d[k] for k in K] for d in new]); part = np.array([k[0] * 4 + k[1] // 64 for k in K])
def lead(name, d):
    by = np.array([d[part == p].mean() for p in np.unique(part)]); s = max(d.std(ddof=1) / len(d) ** .5, by.std(ddof=1) / len(by) ** .5); q = np.sort((d - d.mean()) ** 2)
    print(f'{name}: {d.mean():+.2f} +/- {s:.2f}, ten largest races hold {100 * q[-10:].sum() / q.sum():.0f}% of the variance'); return d.mean(), s
print(f'record player: {O[:, 0].mean():.1f} luck out, {O[:, 1].mean():.1f} as played, {O[:, 2].sum():.0f} ended early')
for f, n in zip(sys.argv[1:], N): print(f'{f}: {n[:, 0].mean():.1f} luck out, {n[:, 1].mean():.1f} as played, {n[:, 2].sum():.0f} ended early'); lead('  lead', n[:, 0] - O[:, 0])
m, s = lead('GATE, mean of all', N[:, :, 0].mean(0) - O[:, 0]); lead('  as played', N[:, :, 1].mean(0) - O[:, 1])
if len(N) > 1: print(f'seeds differ by {N[:, :, 0].mean(1).std(ddof=1):.2f} (standard deviation)')
print('passes' if m >= 2 and m > 2.5 * s else 'fails')
