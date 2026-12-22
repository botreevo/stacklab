"""results/regions/estimates.csv against lifetimes from direct play: writes results/regions/against-direct.csv.
usage: python3 tools/regions_check.py   (needs scipy)"""
import csv, math
from scipy.stats import chi2
read = lambda f: list(csv.DictReader(open('results/' + f)))
direct = {'tetris-15000': ('tetris-only.csv', 'v15000-seed1'), 'tetris-50000': ('tetris-only.csv', 'v50000-seed1'), 'tetris-150000': ('tetris-only.csv', 'v150000-seed1'), 'survive-1': ('survival-long.csv', 'start0-d99-seed1'),
    'survive-long-1': ('survival-fresh.csv', 'long-seed1'), 'both-1e8': ('both.csv', 'both-1e8'), **{f'rc-{k}': ('both-rc.csv', f'rc-1-price-{k}') for k in ('1e7', '3e7', '1e8', '3e8')},
    **{f'{a}-s{s}': ('selfprice.csv', f'{b}-s{s}') for a, b in (('log', 'log-1e8-fixed150000'), ('log-bank', 'log-1e8-fixed150000-bank16'), ('mean', 'mean-1e8-fixed150000'), ('mean-bank', 'mean-1e8-fixed150000-bank16')) for s in (1, 2)}}
rows = []; found = {}
for x in read('regions/estimates.csv'):
    how = x['method'].split()[0]
    if x['player'] not in direct or how == 'weighted' or x['method'] == 'markov cells': continue
    if how == 'markov' and x['method'].split()[1] != x['levels']: continue
    f, name = direct[x['player']]; runs = [r for r in read(f) if r['player'] == name and r.get('ceiling', '15') == '15']; n, d = (sum(int(float(r[k])) for r in runs) for k in ('pieces', 'deaths'))
    e, se = float(x['pieces_per_life']), float(x['rel_se']); z = math.log(e * d / n) / math.hypot(se, d ** -.5); found.setdefault((x['levels'], how), []).append((e * d / n, z, se, int(x['pieces_played'])))
    rows.append(dict(player=x['player'], start_from=f"{'any board at' if how == 'any' else 'first boards at' if how == 'staged' else 'all boards pooled by'} {x['levels']}", estimate=round(e), low=round(float(x['low'])), high=round(float(x['high'])), pieces=x['pieces_played'],
        direct=round(n / d), direct_low=round(n / (chi2.ppf(.975, 2 * d + 2) / 2)), direct_high=round(n / (chi2.ppf(.025, 2 * d) / 2)), direct_deaths=d, direct_pieces=n, ratio=round(e * d / n, 3), errors_apart=round(z, 1)))
with open('results/regions/against-direct.csv', 'w', newline='') as f: w = csv.DictWriter(f, list(rows[0]), lineterminator='\n'); w.writeheader(); w.writerows(rows)
for k, v in found.items(): print(*k, len(v), 'players, estimate over direct', round(math.exp(sum(math.log(x[0]) for x in v) / len(v)), 3), 'misfit', round(sum(x[1] ** 2 for x in v), 1), 'typical error', sorted(x[2] for x in v)[len(v) // 2], 'pieces', round(sum(x[3] for x in v) / len(v)))
