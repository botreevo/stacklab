"""Luck a piece against the dealer's power, from tools/luckcurve.sh, and the power for a level that deals a set average. usage: python3 tools/luckcurve.py WORK OUTDIR
Luck a piece: the mean over all pieces of sum p ln(7p), and beside it the mean ln(7p) of the piece dealt, as a check. Errors are over games.
Between powers played, the logarithm of luck is on a straight line in the logarithm of the power, each side of 0 by itself."""
import csv, math, sys
from pathlib import Path
import numpy as np
W, O = Path(sys.argv[1]), Path(sys.argv[2]); A = {}
for p in W.glob('*_*_*.csv'):
    k, pull, _ = p.stem.split('_')
    for r in csv.reader(open(p)): A.setdefault((k, float(pull)), []).append([float(r[4]), float(r[6]), float(r[7])] if k in ('app', 'app100') else [float(v) for v in (r[-4:-1] if k.startswith('hunt') else r[-8:-5])])
A = {k: np.array(v) for k, v in A.items()}
def luck(k, x):
    a = A[k, x]; n, got, due = a.T; m = len(a); r, s = due.sum() / n.sum(), got.sum() / n.sum(); e = lambda y, q: (y - q * n).std() / m ** .5 / n.mean()
    return dict(games=m, pieces=n.mean(), luck=r, error=e(due, r), dealt=s, dealt_error=e(got, s), median=np.median(due / n), game=due.mean(), median_game=np.median(due))
def pull(l): return 2.4 + 1.5 * (l - 2) if l >= 2 else -2.3 + 1.6 * (l + 2) if l <= -2 else l
def level(p): return 2 + (p - 2.4) / 1.5 if p >= 2.4 else -2 + (p + 2.3) / 1.6 if p <= -2.3 else (1 + (p - 1) / 1.4 if p > 1 else -1 + (p + 1) / 1.3 if p < -1 else p)
def curve(k, sign): return sorted((abs(x), luck(k, x)['luck']) for q, x in A if q == k and x * sign > 0)
def solve(k, target, sign): # the power that deals the target, and None if it's past what was played
    c = curve(k, sign); x = [math.log(v[0]) for v in c]; y = np.maximum.accumulate([math.log(v[1]) for v in c]); t = math.log(target)
    if t > y[-1]: return None
    if t < y[0]: return sign * math.exp(x[0] + (t - y[0]) / 2) # luck goes with the square of a small power
    return sign * math.exp(np.interp(t, y, x))
def at(k, x): c = curve(k, 1 if x > 0 else -1); return math.exp(np.interp(math.log(abs(x)), [math.log(v[0]) for v in c], [math.log(v[1]) for v in c]))
def save(name, rows):
    with open(O / name, 'w', newline='') as f: w = csv.DictWriter(f, rows[0].keys(), lineterminator='\n'); w.writeheader(); w.writerows(rows)
    print('\n' + name); print(*rows[0].keys(), sep=' | ')
    for r in rows: print(*r.values(), sep=' | ')
f = lambda v, d=4: '' if v is None else f'{v:.{d}f}'
rows = []
for l in range(-10, 21):
    if l == 0: continue
    x = next((q for k, q in A if k == 'app' and abs(q - pull(l)) < 1e-6), None)
    if x is None: continue
    r = dict(level=l, pull=f'{x:g}')
    for k in ('app', 'app100', 'myth'):
        if (k, x) not in A: r |= {f'{k}_{c}': '' for c in ('games', 'pieces', 'per_100', 'error', 'dealt_per_100', 'dealt_error', 'median_game_per_100')}; continue
        v = luck(k, x); r |= {f'{k}_games': v['games'], f'{k}_pieces': f(v['pieces'], 1), f'{k}_per_100': f(100 * v['luck'], 3), f'{k}_error': f(100 * v['error'], 3), f'{k}_dealt_per_100': f(100 * v['dealt'], 3), f'{k}_dealt_error': f(100 * v['dealt_error'], 3), f'{k}_median_game_per_100': f(100 * v['median'], 3)}
    rows.append(r)
save('today.csv', rows)
if any(k == 'hunt' for k, _ in A):
    save('hunt.csv', [dict(player='points' if k == 'huntpoints' else 'myth', power=f'{x:g}', games=v['games'], pieces=f(v['pieces'], 1), per_100=f(100 * v['luck'], 3), error=f(100 * v['error'], 3), dealt_per_100=f(100 * v['dealt'], 3), dealt_error=f(100 * v['dealt_error'], 3), median_game_per_100=f(100 * v['median'], 3)) for k, x in sorted(A) if k.startswith('hunt') for v in [luck(k, x)]])
UNITS = [('ln2', math.log(2))] + [(u, float(u)) for u in sys.argv[3:]] # luck per 100 pieces a level
for name, u in UNITS:
    rows = []
    for l in range(-10, 21):
        if l == 0: continue
        s = 1 if l > 0 else -1; t = abs(l) * u / 100; r = dict(level=l, luck_per_100=f(100 * t, 3)); p = solve('app', t, s); r |= dict(points_pull=f(p, 2), todays_level='' if p is None else f(level(p), 2))
        for k in ('app100', 'myth'): r[f'{k}_at_that_pull'] = '' if p is None else f(100 * at(k, p), 3)
        r['myth_players_own_pull'] = f(solve('myth', t, s), 2)
        if any(k == 'hunt' for k, _ in A): h = solve('hunt', t, s); r |= dict(hunt_power=f(h, 3), points_player_at_that_power='' if h is None else f(100 * at('huntpoints', h), 3), points_players_own_power=f(solve('huntpoints', t, s), 3))
        rows.append(r)
    save(f'levels-{name}.csv', rows)
