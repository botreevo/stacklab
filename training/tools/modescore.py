"""What do short games of fixed difficulty say about ordinary endless play? From tools/modegames.py's games.

usage: python3 tools/modescore.py DIR OUT_PREFIX [known.json]

known.json gives Tetrises a life in ordinary play for players whose own games at strength 0 are too few.
Writes OUT_PREFIX-strengths.csv   every player and strength: games, pieces and Tetrises a life, the multiplier that
                                  strength is really worth to them, and how lucky one total is (sd / mean; 1 if exponential)
       OUT_PREFIX-flat.csv        one strength for each multiplier, fitted to human-level players, and how far off each is
       OUT_PREFIX-average.csv     averages of n consecutive games: 90% are within what factor of the truth?
       OUT_PREFIX-estimate.csv    strength from the top K totals at each difficulty, with play measured two ways"""
import csv, json, math, sys
from pathlib import Path
import numpy as np
src, out = Path(sys.argv[1]), sys.argv[2]; known = json.load(open(sys.argv[3])) if len(sys.argv) > 3 else {}
rng = np.random.default_rng(1); LEVELS = [1, 3, 10, 30, 100, 300, 1000]
pool, life, tet = {}, {}, {}
for f in sorted(src.glob('*.csv')):
    rows = list(csv.DictReader(open(f)))
    for s in sorted({float(r['strength']) for r in rows}):
        g = [r for r in rows if float(r['strength']) == s]; dead = [r for r in g if r['died'] == '1']
        if len(dead) < 25: continue
        k = f.stem, s; pool[k] = np.array([int(r['tetrises']) for r in dead], float) # total / deaths is fair to unfinished games
        life[k] = sum(int(r['pieces']) for r in g) / len(dead); tet[k] = sum(int(r['tetrises']) for r in g) / len(dead)
players = sorted({p for p, _ in pool}, key=lambda p: known.get(p) or tet.get((p, 0.), 0)); truth = {p: known.get(p) or tet.get((p, 0.)) for p in players}
players = [p for p in players if truth[p]]; S = {p: sorted(s for q, s in pool if q == p) for p in players}
def save(name, head, rows):
    with open(f'{out}-{name}.csv', 'w') as h: w = csv.writer(h, lineterminator='\n'); w.writerow(head); w.writerows(rows)
    print(f'\n{name}'); [print('  '.join(str(x) for x in r)) for r in [head, *rows]]
R = lambda x: float(f'{x:.3g}')
save('strengths', ['player', 'strength', 'games', 'pieces_per_life', 'tetrises_per_life', 'multiplier', 'sd_over_mean', 'best_of_10_over_mean'],
  [[p, s, len(pool[p, s]), R(life[p, s]), R(tet[p, s]), R(truth[p] / tet[p, s]) if tet[p, s] else '', R(pool[p, s].std() / max(tet[p, s], 1e-9)),
    R(rng.choice(pool[p, s], (20000, 10)).max(1).mean() / max(tet[p, s], 1e-9))] for p in players for s in S[p]])
def worth(p, s): # the real multiplier at any strength: a line in log Tetrises between those played
    xs = [x for x in S[p] if tet[p, x] > 0]; ys = [math.log(truth[p] / tet[p, x]) for x in xs]
    if 0. not in xs: xs, ys = [0., *xs], [0., *ys]
    return math.exp(np.interp(s, xs, ys)) if s <= max(xs) else float('nan')
HUMAN = [p for p in players if (p, 0.) in life and 200 <= life[p, 0.] <= 30000]
flat, rows = {1: 0.}, []
for m in LEVELS[1:]:
    # only players who would still make a Tetris in most games there have a score to multiply
    fit = [p for p in HUMAN if truth[p] / m >= .3]; grid = np.arange(.01, .991, .01)
    err = [np.nanmean([math.log(worth(p, s) / m) ** 2 for p in fit]) if fit else np.nan for s in grid]
    if not fit or np.isnan(err).all(): continue
    flat[m] = float(grid[int(np.nanargmin(err))])
    for p in players:
        w = worth(p, flat[m]); own = [s for s in grid if worth(p, s) >= m]
        rows.append([m, round(flat[m], 2), p, int(p in fit), R(truth[p]), R(w), R(m / w), round(float(own[0]), 2) if own else '', R(truth[p] / w)])
save('flat', ['multiplier', 'strength', 'player', 'in_fit', 'tetrises_per_life', 'really_worth', 'score_over_truth', 'own_strength', 'tetrises_per_hard_game'], rows)
def near(p, s): return min(S[p], key=lambda x: abs(x - s)) # games come from the nearest strength played, with its own real multiplier
within = lambda a: float(np.exp(np.quantile(np.abs(np.log(np.maximum(a, 1e-3))), .9)))
rows = []
for m, s in flat.items():
    for p in HUMAN:
        q = near(p, s)
        if tet[p, q] < .3: continue
        n2 = {}
        for n in (1, 2, 3, 5, 7, 10, 15, 20, 30, 50, 100):
            n2[n] = within(rng.choice(pool[p, q], (4000, n)).mean(1) / tet[p, q])
        need = lambda f: next((n for n in n2 if n2[n] <= f), '>100')
        rows.append([m, q, p, R(tet[p, q]), R(life[p, q]), need(3), need(2), need(1.5), *(R(n2[n]) for n in (1, 5, 20, 100))])
save('average', ['multiplier', 'strength', 'player', 'tetrises_per_game', 'pieces_per_game', 'games_for_3x', 'games_for_2x', 'games_for_1.5x', 'within_1', 'within_5', 'within_20', 'within_100'], rows)
GRID = np.exp(np.arange(math.log(.05), math.log(3e6), .02))
def loglik(x, n, E, k, how, s): # x: totals, best first. s: average total at this difficulty
    top = x[:k]; j = len(top); full = j >= n; cut = 0 if full else top[-1]
    if how == 'games': return -j * np.log(s) - top.sum() / s + (0 if full else (n - j) * np.log(-np.expm1(-np.maximum(cut, .5) / s)))
    if how == 'other Tetrises': # E less the top games'. With no other play it's the plain average, as it should be
        # the rest are games shorter than CUT, so there are about REST over the average of those of them
        rest, c = E - top.sum(), max(cut, .5) / s; others = rest / (s * (1 - c / np.expm1(np.minimum(c, 500))))
        return -j * np.log(s) - top.sum() / s + sum(np.log1p(others / i) for i in range(1, j + 1)) + (0 if full else others * np.log(-np.expm1(-c)))
    E = max(E, .5); return j * np.log(E / s**2) - top.sum() / s - E / s * np.exp(-cut / s)
def strength(sets, k, how): # sets: (multiplier, totals) for each difficulty played
    L = np.zeros(len(GRID))
    for m, x in sets:
        if len(x): L += loglik(np.sort(x)[::-1], len(x), x.sum(), k, how, GRID / m)
    return GRID[int(np.argmax(L))]
def deal(p, plan, careless, flatly): # careless: this player's games for 2 in 3
    sets = []
    for m, n in plan:
        q = near(p, flat[m]); x = rng.choice(pool[p, q], n)
        if careless:
            c = rng.choice(pool[careless, near(careless, flat[m])], n); x[max(1, round(n / 3)):] = c[max(1, round(n / 3)):] # exactly 1 in 3 is serious
        real = truth[p] / tet[p, q]; sets.append((m * real / worth(p, flat[m]) if flatly else real, x)) # as if played at exactly that strength
    return sets
have = [m for m in flat]; rows = []; WEAKEST = next((p for p in HUMAN if '10%' in p), HUMAN[0])
MIXES = {'x1 only': [1], 'x10 only': [10], 'x100 only': [100], 'x1 and x10': [1, 10], 'x1 to x10': [1, 3, 10], 'x1 to x30': [1, 3, 10, 30], 'x3 to x30': [3, 10, 30], 'x1, x10, x100': [1, 10, 100], 'x10, x100, x1000': [10, 100, 1000]}
for mix, ms in MIXES.items():
    if any(m not in flat for m in ms): continue
    for n in (5, 20, 100):
        plan = [(m, n // len(ms) + (i < n % len(ms))) for i, m in enumerate(ms)]
        for flatly in (0, 1):
            for careless in (None, WEAKEST):
                est = {}
                for p in HUMAN:
                    if any((p, near(p, flat[m])) not in tet or tet[p, near(p, flat[m])] < 1 for m in ms) or careless and truth[p] < 5 * truth[careless]: continue
                    for _ in range(60):
                        sets = deal(p, plan, careless, flatly)
                        for how in ('games', 'tetrises', 'other Tetrises'):
                            for k in (1, 3, 5, 10): est.setdefault((how, k), []).append(strength(sets, k, how) / truth[p])
                        total = sum(m * x.sum() for m, x in sets); est.setdefault(('every game', ''), []).append(max(total, .5) / n / truth[p])
                for (how, k), v in est.items():
                    v = np.array(v); rows.append([mix, n, 'flat' if flatly else 'own', 'careless 2 in 3' if careless else 'steady', how, k, R(np.exp(np.median(np.log(v)))), R(np.exp(np.sqrt(np.mean(np.log(np.maximum(v, 1e-3))**2)))), R(within(v))])
save('estimate', ['difficulties', 'games', 'multipliers', 'player', 'play_measured_by', 'top', 'typical_ratio', 'typical_error_factor', 'within_90pct'], rows)
# Can a new game that makes the top K lower the estimate? And how far do ordinary bad games pull it down?
rows = []
for how in ('games', 'tetrises', 'other Tetrises'):
    for k in (1, 3, 5, 10):
        moves = {'new best': [], 'enters top': [], 'misses top': []}
        for t in range(240):
            p = HUMAN[t % len(HUMAN)]; x = rng.choice(pool[p, 0.], 40); a = strength([(1, x[:10])], k, how)
            for n in range(11, 41): # from 11 games on, so that every K has games outside it
                b = strength([(1, x[:n])], k, how); old = np.sort(x[:n - 1])[::-1]; new = x[n - 1]
                moves['new best' if new > old[0] else 'enters top' if new > old[k - 1] else 'misses top'].append(b / a); a = b
        for kind, v in moves.items():
            if v: v = np.array(v); rows.append([how, k, kind, len(v), R(np.mean(v < .95)), R(np.quantile(v, .05)), R(v.min()), R(np.median(v))])
save('new-game', ['play_measured_by', 'top', 'new_game', 'cases', 'share_lowering_over_5pct', 'ratio_5th_pct', 'worst_ratio', 'median_ratio'], rows)
