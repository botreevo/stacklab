"""Read a confirmation once: python3 tools/confirmgate.py RACES CHALLENGER.csv.. -- RECORD.csv..     (files of tools/deeprace.sh's join)
Paired by block and race, luck out. New record if the lead is over 2.5 standard errors, the larger of by race and by part of 64 races, and the lead as
played isn't negative by more than two of its own. Stops if a race is missing on either side. PLAN.md, "Confirming the deeper look on fresh blocks"."""
import csv, sys
import numpy as np
want = int(sys.argv[1]); cut = sys.argv.index('--')
def load(files):
    R = {}
    for f in files:
        for r in csv.DictReader(open(f)):
            k = int(r['block']), int(r['race']); assert k not in R, (f, k)
            R[k] = [float(r['tetrises']) - float(r['luck']), float(r['tetrises']), float(r['nes']), float(r['pieces']) < 10000, float(r['pieces'])]
    return R
new, old = load(sys.argv[2:cut]), load(sys.argv[cut + 1:]); assert set(new) == set(old) and len(new) == want, (len(new), len(old), want)
K = sorted(new); N, O = np.array([new[k] for k in K]), np.array([old[k] for k in K]); part = np.array([b * 4 + r // 64 for b, r in K])
def lead(x):
    by = np.array([x[part == p].mean() for p in np.unique(part)]); q = np.sort((x - x.mean()) ** 2)
    return x.mean(), max(x.std(ddof=1) / len(x) ** .5, by.std(ddof=1) / len(by) ** .5), 100 * q[-10:].sum() / q.sum()
for name, X in ('challenger', N), ('record player', O):
    print(f'{name}: {X[:, 0].mean():.1f} Tetrises luck out, {X[:, 1].mean():.1f} as played, NES {X[:, 2].mean():.0f}, {X[:, 3].sum():.0f} of {want} ended early')
D = N - O; m, s, big = lead(D[:, 0]); p, ps, _ = lead(D[:, 1]); q, qs, _ = lead(D[:, 2])
print(f'LEAD, luck out: {m:+.2f} +/- {s:.2f} ({m / s:.1f} errors), ten largest races hold {big:.0f}% of the variance\nas played: {p:+.2f} +/- {ps:.2f}; NES {q:+.0f} +/- {qs:.0f}')
print('by block:', ', '.join(f'{b} {D[[k[0] == b for k in K], 0].mean():+.1f}' for b in sorted({k[0] for k in K})))
both = (N[:, 3] + O[:, 3]) == 0; f, fs, _ = lead(np.where(both, D[:, 0], 0)); print(f'both finished in {both.sum()}, lead there {D[both, 0].mean():+.2f} +/- {D[both, 0].std(ddof=1) / both.sum() ** .5:.2f}')
print('NEW RECORD PLAYER' if m > 2.5 * s and p > -2 * ps else 'NOT A RECORD')
