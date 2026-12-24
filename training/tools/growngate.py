"""New dials' races without search less the first regrown dial's stored ones, blocks 20-23, luck out (PLAN.md, the dial grown from the parent
trained twice as long).  python3 tools/growngate.py A.csv [B.csv ...]     joined dialluck output. The gate is on their mean, race by race."""
import csv, sys
import numpy as np
def load(f, player=None):
    return {(int(r['block']), int(r['race'])): (float(r['tetrises']) - float(r['made']) - float(r['lost']), float(r['tetrises']), float(r['topped'])) for r in csv.DictReader(open(f)) if not player or r['player'] == player}
old = load('results/grown-dial/gate.csv', 'grown'); K = sorted(old); assert len(K) == 1024
new = [load(f) for f in sys.argv[1:]]; assert all(sorted(n) == K for n in new)
O = np.array([old[k] for k in K]); N = np.array([[n[k] for k in K] for n in new]); part = np.array([k[0] * 4 + k[1] // 64 for k in K])
def show(name, d):
    by = np.array([d[part == p].mean() for p in np.unique(part)]); s = d.std(ddof=1) / len(d) ** .5, by.std(ddof=1) / len(by) ** .5; q = (d - d.mean()) ** 2
    print(f'{name}: {d.mean():+.2f} +/- {max(s):.2f} (by race {s[0]:.2f}, by part {s[1]:.2f}; ten largest hold {100 * np.sort(q)[-10:].sum() / q.sum():.0f}% of the variance)'); return d.mean(), max(s)
print(f'first regrown dial: {O[:, 0].mean():.1f} luck out, {O[:, 1].mean():.1f} as played, {O[:, 2].sum():.0f} ended early')
for f, n in zip(sys.argv[1:], N): print(f'{f}: {n[:, 0].mean():.1f} luck out, {n[:, 1].mean():.1f} as played, {n[:, 2].sum():.0f} ended early'); show('  lead, luck out', n[:, 0] - O[:, 0])
m, s = show('GATE, mean of them', N[:, :, 0].mean(0) - O[:, 0]); show('  as played', N[:, :, 1].mean(0) - O[:, 1]); print('passes' if m >= 2 and m > 2 * s else 'fails')
