"""What teaching adds at one size (PLAN.md): python3 tools/size_step.py WORK [EVERY.csv]     WORK as tools/size_step.sh fills it. Prints nothing until every race is there. a, b: the two starts."""
import csv, gzip, os, sys
import numpy as np
d = sys.argv[1]; K = [(n, t) for t in ('40', '1000') for n in ('a', 'b', 'a1e-3', 'b1e-3', 'a3e-4', 'b3e-4') if t == '40' or '3e-4' not in n]; Z, rows = {}, []
if any(not os.path.exists(f'{d}/race/{n}-{t}-{b}.luck.csv') for n, t in K for b in range(16)): sys.exit('not complete')
def less(t, l): # Tetrises less luck, at a slope from the other half, as tools/luck.py
    z = np.empty(len(t)); s = [np.polyfit(l[i::2], t[i::2], 1)[0] for i in (0, 1)]
    for i in (0, 1): z[i::2] = t[i::2] - s[1 - i] * l[i::2]
    return z
e = lambda v: '%+.3f +/- %.3f' % (v.mean(), v.std(ddof=1) / len(v) ** .5); price = {tuple(l.split()[:2]): l.split()[2] for l in open(d + '/prices')}; us = {}
if os.path.exists(d + '/times'):
    for l in open(d + '/times'): n, t, u = l.split(); us.setdefault((n, t), []).append(float(u))
T = {}
for n, t in K:
    a, l = [], []
    for b in range(16): a += csv.DictReader(open(f'{d}/race/{n}-{t}-{b}.csv')); l += csv.DictReader(open(f'{d}/race/{n}-{t}-{b}.luck.csv'))
    assert len(a) == len(l) == 4096 and all((x['block'], x['race'], x['tetrises']) == (y['block'], y['race'], y['tetrises']) for x, y in zip(a, l))
    q, nes, x, c = (np.array([float(r[k]) for r in a]) for k in ('tetrises', 'nes', 'topped', 'lines')); k = np.array([float(r['luck']) for r in l]); Z[n, t] = less(q, k); T[n, t] = q
    rows += [(n, t, price[n, t], r['block'], r['race'], r['nes'], r['topped'], r['tetrises'], r['lines'], y['luck']) for r, y in zip(a, l)]
    print(f'{n:6} {t:>4} us, price {price[n, t]:9} {np.median(us.get((n, t), [np.nan])):7.1f} us   luck out {e(Z[n, t])[1:]}   plain {e(q)[1:]}   Tetris rate {400 * q.sum() / c.sum():.1f}%   NES {nes.mean():.0f}   topped {100 * x.mean():.1f}%   luck {k.mean():.0f}')
rec = {}
for r in csv.DictReader(gzip.open('results/speed-curve/races.csv.gz', 'rt')):
    if r['who'] == 'rec' and r['kept'] == '.8' and r['price'] in ('1', '.001') and int(r['block']) < 16: rec.setdefault('40' if r['price'] == '1' else '1000', {})[int(r['block']), int(r['race'])] = float(r['tetrises']), float(r['luck'])
for t in rec: v = np.array([rec[t][k] for k in sorted(rec[t])]); assert len(v) == 4096; Z['rec', t], T['rec', t] = less(*v.T), v[:, 0]; print(f'record {t:>4} us   luck out {e(Z["rec", t])[1:]}   plain {e(v[:, 0])[1:]}')
for r in ('1e-3', '3e-4'):
    for t in ('40', '1000'):
        if ('a' + r, t) not in Z: continue
        for D, w in ((Z, 'luck out'), (T, 'plain')):
            g = [D[n + r, t] - D[n, t] for n in 'ab']; print(f'{r} {t:>4} us {w:8}   taught less start: a {e(g[0])}   b {e(g[1])}   both {e((g[0] + g[1]) / 2)}   taught less record: a {e(D["a" + r, t] - D["rec", t])}   b {e(D["b" + r, t] - D["rec", t])}   both {e((D["a" + r, t] + D["b" + r, t]) / 2 - D["rec", t])}')
if len(sys.argv) > 2: f = gzip.open(sys.argv[2], 'wt', newline=''); w = csv.writer(f); w.writerow('player,us,price,block,race,nes_points,topped,tetrises,lines,luck_points'.split(',')); w.writerows(rows); f.close()
