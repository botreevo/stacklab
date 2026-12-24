"""Small networks against the record network at equal time: python3 tools/small_curve.py WORK [OUT.csv]     WORK as tools/speed_curve.sh fills it, and times.txt: "WHO PRICE US us/move" a round.
Tetrises less luck a race (as tools/luck.py), blocks 0-15. Between prices, straight lines in the logarithm of the time; the errors are paired over races.
With CLOCK=swift or ordinary the times are those of results/speed-curve/points.csv for that build, and more's are said's times its evaluations over said's."""
import csv, glob, os, re, sys
import numpy as np
d = sys.argv[1]; W = ('rec', 'said', 'more'); P = ('1', '.3', '.1', '.03', '.003'); Z, U, out = {}, {}, []
for w in W:
    for p in P:
        R = {}
        for f in glob.glob(f'{d}/{w}-.8-{p}-*.csv'):
            for r in csv.reader(open(f)):
                if r[0] != 'block': R[int(r[0]), int(r[1])] = [float(r[k]) for k in (4, 8, 7, 3, 5)] # Tetrises, luck, NES score, topped, lines
        if len(R) != 4096: sys.exit('not complete')
        t, l, nes, x, c = np.array([R[k] for k in sorted(R)]).T; z = np.empty(4096); s = [np.polyfit(l[i::2], t[i::2], 1)[0] for i in (0, 1)]
        for i in (0, 1): z[i::2] = t[i::2] - s[1 - i] * l[i::2]
        us = sorted(float(a[2]) for a in map(str.split, open(d + '/times.txt')) if a[:2] == [w, p]); U[w, p] = us[(len(us) - 1) // 4]; Z[w, p] = z
        out.append((w, p, f'{U[w, p]:.1f}', f'{z.mean():.3f}', f'{z.std(ddof=1) / 64:.3f}', f'{t.mean():.3f}', f'{400 * t.sum() / c.sum():.1f}', f'{nes.mean():.0f}', f'{100 * x.mean():.1f}', f'{l.mean():.0f}'))
if os.getenv('CLOCK'):
    q = {(r['who'], r['price']): float(r[os.environ['CLOCK']] or 'nan') for r in csv.DictReader(open('results/speed-curve/points.csv')) if r['kept'] == '.8'}
    calls = lambda w, p: np.mean([float(re.search(r'([0-9.]+) networks', open(f).read())[1]) for f in glob.glob(f'{d}/{w}-.8-{p}-*.err')])
    for p in P: U['rec', p], U['said', p] = q['rec', p], q['said', p]; U['more', p] = q['said', p] * calls('more', p) / calls('said', p)
    for i, r in enumerate(out): out[i] = r[:2] + (f'{U[r[:2]]:.1f}',) + r[3:]
head = 'player,price,us_per_move,tetrises_less_luck,se,tetrises,tetris_rate,nes_points,topped_pct,luck_points'.split(','); print(*head)
for r in out: print(*r)
def at(w, u):
    x = [np.log(U[w, p]) for p in P]; v = np.log(u); i = min(max(np.searchsorted(x, v), 1), len(P) - 1); k = (v - x[i - 1]) / (x[i] - x[i - 1])
    return (1 - k) * Z[w, P[i - 1]] + k * Z[w, P[i]] if x[0] - 1e-9 <= v <= x[-1] + 1e-9 else None
show = lambda q: '-' if q is None else f'{q.mean():+.3f} +/- {q.std(ddof=1) / 64:.3f}'; less = lambda a, b: None if a is None or b is None else a - b
print('us, more less rec, more less said, said less rec')
for u in (22, 24, 26, 28, 30, 32, 34, 36, 40, 45, 50, 55, 65, 80, 120, 140, 200): a = {w: at(w, u) for w in W}; print(u, *(show(less(a[p], a[q])) for p, q in (('more', 'rec'), ('more', 'said'), ('said', 'rec'))), sep='   ')
print('same price: more less said', *(f'{p}: {show(Z["more", p] - Z["said", p])}' for p in P), sep='   ')
if len(sys.argv) > 2: w = csv.writer(open(sys.argv[2], 'w')); w.writerow(head); w.writerows(out)
