"""Restarts from saved boards against harder pieces, as ways to score someone's endurance from a few thousand pieces.

usage: python3 tools/restarts.py choose|score DIR BIN GAMES known.json OUT [WORKERS]     REPS=repeats (40)

choose tries every set of levels on the CHOOSE players with 3,500 pieces; score plays the best of them (OUT-choice.txt,
written by hand or by choose) on the SCORE players with 2,000, 3,500 and 5,000 pieces, beside the adversary
(tools/modedesigns.py's games in GAMES, resampled to the same budget) and beside ordinary play for the whole budget.
Error is the factor an estimate of ordinary Tetrises a life is within 9 times in 10, each player counting the same.
The adversary's flat multiplier, its best single one, and the restarts' prior chances come from the CHOOSE players."""
import json, math, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import numpy as np
mode, out, binary, games, known, name = sys.argv[1], Path(sys.argv[2]), Path(sys.argv[3]), Path(sys.argv[4]), json.load(open(sys.argv[5])), sys.argv[6]
WORKERS = int(sys.argv[7]) if len(sys.argv) > 7 else 3; REPS = int(os.environ.get('REPS', 40)); M = Path('models')
z = lambda e, how='random': ('re-zen100', M / 'zen-countdown-100.bin', {'LAPSE': e, 'MISTAKE': how})
rc = lambda p, e='0', how='random': ('re-bothrc', M / f'both-rc-{p}.bin', {'PRICE': p, 'LAPSE': e, 'MISTAKE': how})
tet = lambda v, p: ('re-tetrisband', M / f'tetris-{v}-1.bin', {'PRICE': p})
CHOOSE = {'points 100, 1% slips': z('.01'), 'points 100, 3% near misses': z('.03', 'near'), 'price 1e7, 10% lesser choices': rc('1e7', '.1', 'lesser'),
  'price 1e7, 1% slips': rc('1e7', '.01'), 'price 1e7, 0.1% slips': rc('1e7', '.001'), 'Tetrises 50000': tet(50000, '6e7')}
SCORE = {'points 100, 3% slips': z('.03'), 'points 100': z('0'), 'points 500': ('re-zen500', M / 'zen-countdown-500.bin', {}), 'price 1e7, 4% slips': rc('1e7', '.04'),
  'price 1e7, 3% slips': rc('1e7', '.03'), 'price 1e7, 3% near misses': rc('1e7', '.03', 'near'), 'price 1e7, 0.05% slips': rc('1e7', '.0005'), 'price 1e7, 0.02% slips': rc('1e7', '.0002'),
  'Tetrises 15000': tet(15000, '1.8e7'), 'Tetrises 150000': tet(150000, '1.8e8'), 'price 3e7': rc('3e7'), 'price 1e8': rc('1e8')}
SETS = [('height', l, s) for l, s in [('4,7,10', .4), ('5,8,11', .4), ('6,9,12', .4), ('5,8,10,12', .4), ('6,9,11,13', .4), ('6,8,10,12,14', .4), ('7,10,13', .4)]] + \
       [('risk', l, s) for l, s in [('-12,-10,-6', .4), ('-11,-8,-4', .4), ('-11,-9,-6,-3', .4), ('-10,-7,-4,-2', .4), ('-12,-10,-8,-6,-4,-2', .4)]]
load = lambda f: np.array([[float(x) for x in l.split(',')] for l in open(f)]) if f.exists() else np.zeros((0, 6))
def normal(p):
    g = load(games / 'normal' / f'{p}.csv')
    if len(g) and g[:, 5].sum() >= 10: return g[:, 4].sum() / g[:, 5].sum(), g[:, 3].sum() / g[:, 5].sum()
    return tuple(known[p])
def play(who, player, kind, levels, share, pieces, seed):
    f = out / f'{kind} {levels} {share} {pieces}' / f'{player}.csv'; f.parent.mkdir(parents=True, exist_ok=True)
    if len(load(f)) < REPS:
        tool, model, env = who[player]
        r = subprocess.run([binary / tool, binary / 'judge.so', M / 'survive-long-1.bin', model, str(seed), str(pieces), str(REPS)], text=True, capture_output=True, check=True, env={**os.environ, **env, 'LEVEL': kind, 'LEVELS': levels, 'SHARE': str(share)}).stdout
        f.write_text(r)
    return load(f)
def chances(d, prior, weight=1.): # deaths a piece and Tetrises a life, a repeat to a row
    rate = np.maximum(d[:, 4], .5) / d[:, 1]
    for i, p in enumerate(prior): rate = rate * (d[:, 6 + 2 * i] + weight * p) / (d[:, 5 + 2 * i] + weight)
    return rate, d[:, 2] / d[:, 1] / rate
def priors(data): return [math.exp(np.mean([math.log((d[:, 6 + 2 * i].sum() + .5) / (d[:, 5 + 2 * i].sum() + 1)) for d in data])) for i in range((next(iter(data)).shape[1] - 5) // 2)]
q90 = lambda x: 2 ** np.quantile(np.abs(np.concatenate(x)), .9)
if mode == 'choose':
    jobs = [(CHOOSE, p, *s, 3500, 11) for s in SETS for p in CHOOSE]
    with ThreadPoolExecutor(WORKERS) as pool: list(pool.map(lambda j: play(*j), jobs))
    rows = []
    for s in SETS:
        data = {p: play(CHOOSE, p, *s, 3500, 11) for p in CHOOSE}; err = {}
        for p, d in data.items(): err[p] = np.log2(np.maximum(chances(d, priors([e for q, e in data.items() if q != p]))[1], 1e-9) / normal(p)[0])
        rows.append((q90(list(err.values())), s, {p: (2 ** np.median(e), 2 ** np.quantile(abs(e), .9)) for p, e in err.items()}))
    rows.sort(key=lambda r: r[0]); lines = ['level,levels,share,pieces,error,' + ','.join(f'{p.replace(",", "")} middle,{p.replace(",", "")} error' for p in CHOOSE)]
    lines += [f'{s[0]},{s[1].replace(",", " ")},{s[2]},3500,{e:.2f},' + ','.join(f'{a:.2f},{b:.2f}' for a, b in w.values()) for e, s, w in rows]
    open(f'{name}-choose.csv', 'w').write('\n'.join(lines) + '\n'); print('\n'.join(lines)); s = rows[0][1]; open(f'{name}-choice.txt', 'w').write(f'{s[0]} {s[1]} {s[2]}\n'); sys.exit()
choice = open(f'{name}-choice.txt').read().split(); choice[2] = float(choice[2]); rng = np.random.default_rng(1); BUDGETS = (2000, 3500, 5000)
with ThreadPoolExecutor(WORKERS) as pool: list(pool.map(lambda j: play(*j), [(w, p, *choice, b, 21) for w in (CHOOSE, SCORE) for p in w for b in BUDGETS]))
def budgeted(g, budget, n=1000): # Tetrises and pieces over deaths from games drawn until the pieces run out; the last is cut short
    r, life = np.empty(n), np.empty(n)
    for k in range(n):
        left, t, d = budget, 0., 0
        while left > 0:
            x = g[rng.integers(len(g))]; part = min(1, left / x[3]); t += x[4] * part; d += part == 1 and x[5]; left -= x[3]
        r[k] = max(t, .5) / max(d, .5); life[k] = budget / max(d, .5)
    return r, life
rows = []
def add(method, budget, est): rows.append((method, budget, {p: np.log2(e / normal(p)[0]) for p, e in est.items()}))
for b in BUDGETS:
    prior = priors([play(CHOOSE, p, *choice, b, 21) for p in CHOOSE])
    add('restarts', b, {p: np.maximum(chances(play(SCORE, p, *choice, b, 21), prior)[1], 1e-9) for p in SCORE})
    for s in (.14, .29, .41, .58):
        g = {p: load(games / 'rank' / f'{p}.csv') for p in (*CHOOSE, *SCORE)}; g = {p: x[x[:, 0] == s] for p, x in g.items() if len(x)}; r = {p: budgeted(x, b) for p, x in g.items() if len(x) >= 25}
        life = {p: x[1] for p, x in r.items()}; r = {p: x[0] for p, x in r.items()}; whole = {p: (math.log((g[p][:, 4].sum() + .5) / g[p][:, 5].sum()), math.log(g[p][:, 3].sum() / g[p][:, 5].sum())) for p in r}
        logs = [np.median(np.log(normal(p)[0] / r[p])) for p in CHOOSE if p in r]; person = [np.median(np.log(normal(p)[0] / r[p])) for p in CHOOSE if p in r and normal(p)[0] < 1000]
        add(f'adversary {s:g}', b, {p: e * math.exp(np.mean(logs)) for p, e in r.items() if p in SCORE})
        add(f'adversary {s:g}; multiplier from short-lived players', b, {p: e * math.exp(np.mean(person)) for p, e in r.items() if p in SCORE})
        def both(p): # Tetrises and lifetime in the hard games together, fitted on every other player
            q = [o for o in whole if o != p]; c = np.linalg.lstsq(np.array([[1, *whole[o]] for o in q]), np.log([normal(o)[0] for o in q]), rcond=None)[0]; return np.exp(c[0] + c[1] * np.log(r[p]) + c[2] * np.log(life[p]))
        add(f'adversary {s:g}; from Tetrises and lifetime', b, {p: both(p) for p in r if p in SCORE})
    n = {p: normal(p) for p in SCORE}; add('ordinary play', b, {p: (lambda d: b * t / l / np.maximum(d, .5))(rng.poisson(b / l, 1000)) for p, (t, l) in n.items()})
short = [p for p in SCORE if normal(p)[0] < 1000]; long = [p for p in SCORE if p not in short]
lines = ['method,pieces,error_short_lived,error_long_lived,' + ','.join(f'{p.replace(",", "")} middle,{p.replace(",", "")} error' for p in SCORE)]
for m, b, e in rows:
    s, l = [e[p] for p in short if p in e], [e[p] for p in long if p in e]
    lines.append(f'{m},{b},{q90(s):.2f},{q90(l) if len(l) == len(long) else float("nan"):.2f},' + ','.join(f'{2 ** np.median(e[p]):.2f},{2 ** np.quantile(abs(e[p]), .9):.2f}' if p in e else ',' for p in SCORE))
open(f'{name}-score.csv', 'w').write('\n'.join(lines) + '\n'); print('\n'.join(','.join(x.split(',')[:4]) for x in lines)); print('\n'.join(x for x in lines if 'restarts' in x or 'method' in x))
