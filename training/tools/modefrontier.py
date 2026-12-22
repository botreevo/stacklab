"""How much does each way of dealing harder pieces shorten the game, and how fairly? One command to refit everything.

usage: python3 tools/modefrontier.py DIR OUT_PREFIX known.json [ORDINARY_DIR]

DIR is from tools/modedesigns.py. known.json gives [Tetrises, pieces] a life in ordinary play for players who live too long to
measure here. ORDINARY_DIR, from tools/modegames.py, adds its games at strength 0 to the others' truth. New judges,
designs and players are picked up from the files. HELD names players kept out of every fit.
Writes OUT_PREFIX-cells.csv     each design, strength and player: Tetrises and pieces a life, what the setting is worth
                                to them, pieces of play until an average is within 2 times (90% of the time, by luck
                                alone), the same from the exact odds, and how unlike ordinary ones their deaths are
       OUT_PREFIX-explains.csv  does a player's ordinary Tetrises or lifetime explain what a setting is worth to them?
       OUT_PREFIX-both.csv      ordinary Tetrises a life estimated from a player's Tetrises AND pieces in the hard games,
                                against Tetrises x one multiplier: fitted on the others, tried on players it never saw
       OUT_PREFIX-frontier.csv  each design and strength: the multiplier, pieces of play, and spread of score over
                                truth between players after the best single multiplier, sampling noise taken out"""
import csv, json, math, os, sys
from pathlib import Path
import numpy as np
src, out, known = Path(sys.argv[1]), sys.argv[2], json.load(open(sys.argv[3])); rng = np.random.default_rng(1)
HELD = os.environ.get('HELD', 'points 100, 3% slips|price 1e7, 3% slips|Tetrises 15000|price 1e8').split('|')
HUMAN = 1000 # below this many Tetrises a life a player counts as human-like
games = {}
for f in src.glob('*/*.csv'):
    for l in open(f): q = [float(x) for x in l.split(',')]; games.setdefault((f.parent.name, q[0], f.stem), []).append(q)
games = {k: np.array(v) for k, v in games.items()}; truth = {p: v[0] for p, v in known.items()}; ordinary = {p: v[1] for p, v in known.items()}
for p in {k[2] for k in games}:
    if p in truth: continue
    g = games.get(('normal', 0., p)); t, n, d = (g[:, 4].sum(), g[:, 3].sum(), g[:, 5].sum()) if g is not None else (0, 0, 0)
    if len(sys.argv) > 4 and (Path(sys.argv[4]) / f'{p}.csv').exists():
        o = [r for r in csv.DictReader(open(Path(sys.argv[4]) / f'{p}.csv')) if float(r['strength']) == 0]; t += sum(int(r['tetrises']) for r in o); n += sum(int(r['pieces']) for r in o); d += sum(int(r['died']) for r in o)
    if d >= 25: truth[p], ordinary[p] = t / d, n / d
R = lambda x: float(f'{x:.3g}') if np.isfinite(x) else ''
STEPS = [1, 2, 3, 4, 5, 7, 10, 14, 20, 28, 40, 56, 80, 113, 160, 226, 320, 453, 640]
def plays(estimate, n_games): # fewest games for estimate(sample) to be within 2 times, 90% of the time
    for n in STEPS:
        e = estimate(rng.integers(0, n_games, (1500, n)))
        if np.quantile(np.abs(np.log2(np.maximum(e, 1e-6))), .9) <= 1: return n
    return float('inf')
END = slice(24, 29); K = 15 # exact odds over the last 100 pieces
cells = {}
for (design, s, p), g in sorted(games.items()):
    dead = g[g[:, 5] == 1]
    if p not in truth or len(dead) < 25: continue
    life, tet = g[:, 3].sum() / len(dead), (g[:, 4].sum() + .5) / len(dead); T = dead[:, 4]; n = plays(lambda i: T[i].mean(1) / tet, len(T))
    wt, wd = dead[:, K + 1], dead[:, K + 2]
    exact = wt.sum() / wd.sum(); n_exact = plays(lambda i: wt[i].sum(1) / wd[i].sum(1) / truth[p], len(T))
    o = games.get(('normal', 0., p)); o = o[o[:, 5] == 1] if o is not None else None; unlike = float('nan')
    if o is not None and len(o) >= 25:
        gap = (dead[:, END].mean(0) - o[:, END].mean(0)) / o[:, END].std(0); noise = 1 / len(o) + dead[:, END].var(0) / o[:, END].var(0) / len(dead)
        unlike = math.sqrt(max(0, np.mean(gap**2 - noise)))
    cells[design, s, p] = dict(games=len(dead), life=life, tet=tet, worth=truth[p] / tet, noise=(T.std() / tet)**2 / len(T), pieces=n * life, exact=exact / truth[p], exact_pieces=n_exact * life, unlike=unlike, ends=dead[:, END].mean(0))
def save(name, head, rows):
    with open(f'{out}-{name}.csv', 'w') as h: w = csv.writer(h, lineterminator='\n'); w.writerow(head); w.writerows(rows)
    print(f'\n{name}'); [print('  '.join(str(x) for x in r)) for r in [head, *rows]]
save('cells', ['design', 'strength', 'player', 'held_out', 'true_tetrises', 'true_life', 'games', 'pieces_per_life', 'tetrises_per_life', 'worth', 'pieces_for_2x', 'exact_over_truth', 'exact_pieces_for_2x', 'deaths_unlike_ordinary', 'end_height', 'end_holes', 'end_I', 'end_SZ', 'since_I'],
  [[d, s, p, int(p in HELD), R(truth[p]), R(ordinary[p]), c['games'], R(c['life']), R(c['tet']), R(c['worth']), R(c['pieces']), R(c['exact']), R(c['exact_pieces']), R(c['unlike']), *(R(x) for x in c['ends'])] for (d, s, p), c in cells.items()])
gm = lambda v: math.exp(np.mean(np.log(v))) if len(v) else float('nan')
rows = []
for d, s in sorted({k[:2] for k in cells}):
    if d == 'normal': continue
    for group, keep in (('human-like', lambda p: truth[p] <= HUMAN), ('all', lambda p: True)):
        fit = {p: c for (a, b, p), c in cells.items() if (a, b) == (d, s) and p not in HELD and keep(p)}
        held = {p: c for (a, b, p), c in cells.items() if (a, b) == (d, s) and p in HELD and keep(p)}
        if len(fit) < 2: continue
        m = gm([c['worth'] for c in fit.values()])
        def spread(v, lost): # typical factor off, less what chance alone would give
            e = np.mean([math.log(m / c['worth'])**2 - c['noise'] for c in v.values()]) if v else float('nan'); return math.exp(math.sqrt(max(e * len(v) / max(1, len(v) - lost), 0))) if v else float('nan')
        x = [c['exact'] for c in fit.values()]
        rows.append([d, s, group, len(fit), len(held), R(m), R(gm([c['life'] for c in fit.values()])), R(gm([c['pieces'] for c in fit.values()])), R(gm([c['pieces'] for c in fit.values()]) / 60), R(spread(fit, 1)), R(spread(held, 0)),
          R(gm([c['exact_pieces'] for c in fit.values()])), R(math.exp(math.sqrt(np.mean(np.log(np.maximum(x, 1e-6))**2)))), R(np.nanmean([c['unlike'] for c in fit.values()]))])
save('frontier', ['design', 'strength', 'players', 'fitted', 'held', 'multiplier', 'pieces_per_life', 'pieces_for_2x', 'minutes_at_1_a_second', 'spread', 'spread_held_out', 'exact_pieces_for_2x', 'exact_typical_error', 'deaths_unlike_ordinary'], rows)
rows = [] # what is left unexplained, as a typical factor, after a line in the log of each
for d, s in sorted({k[:2] for k in cells}):
    got = [(p, c) for (a, b, p), c in cells.items() if (a, b) == (d, s)]
    if d == 'normal' or len(got) < 6: continue
    y = np.log([c['worth'] for _, c in got]); t = np.log([truth[p] for p, _ in got]); l = np.log([ordinary[p] for p, _ in got])
    def left(*x):
        X = np.column_stack([np.ones(len(y)), *x]); e = y - X @ np.linalg.lstsq(X, y, rcond=None)[0]; return R(math.exp(math.sqrt(e @ e / (len(y) - X.shape[1]))))
    rows.append([d, s, len(got), left(), left(t), left(l), left(t, l), R(np.exp(np.sqrt(np.mean([c['noise'] for _, c in got]))))])
save('explains', ['design', 'strength', 'players', 'spread', 'left_by_tetrises', 'left_by_lifetime', 'left_by_both', 'chance_alone'], rows)
rows = []
for d, s in sorted({k[:2] for k in cells}):
    got = {p: c for (a, b, p), c in cells.items() if (a, b) == (d, s)}; fit = [p for p in got if p not in HELD]
    if d == 'normal' or len(fit) < 5: continue
    def features(p, how, n=0): # n games drawn at random, or all of them
        g = games[d, s, p]; g = g[g[:, 5] == 1]; g = g[rng.integers(0, len(g), (300, n))] if n else g[None]
        t, l = np.log(g[:, :, 4].mean(1) + .5 / g.shape[1]), np.log(g[:, :, 3].mean(1)); one = np.ones(len(t))
        return np.column_stack({'flat': [one], 'Tetrises': [one, t], 'both': [one, t, l]}[how]), (t if how == 'flat' else 0 * t)
    def error(how, train, test, n=0):
        pairs = [features(p, how) for p in train]; X = np.concatenate([a for a, _ in pairs]); y = np.array([math.log(truth[p]) for p in train]) - np.concatenate([b for _, b in pairs])
        w = np.linalg.lstsq(X, y, rcond=None)[0]; x, plus = features(test, how, n); return np.mean((x @ w + plus - math.log(truth[test]))**2)
    typical = lambda v: R(math.exp(math.sqrt(np.mean(v)))) if v else ''
    for how in ('flat', 'Tetrises', 'both'):
        rows.append([d, s, how, len(fit), sum(p in got for p in HELD), typical([error(how, [q for q in got if q != p], p) for p in got]), typical([error(how, fit, p) for p in got if p in HELD]), typical([error(how, fit, p, 10) for p in got if p in HELD])])
save('both', ['design', 'strength', 'estimate_from', 'fitted', 'held', 'error_leaving_each_out', 'error_held_out', 'error_held_out_10_games'], rows)
