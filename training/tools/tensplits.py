"""Search time split by pieces to come (PLAN.md, "Perfect tens: the free time spent by pieces to come").   python3 tools/tensplits.py OUT.csv FOLDER
FOLDER holds picks-N (`tentime scores` without REF: today fourth12 fourth40 n28), and own-N and far-N (`tentime judge` on them), a file for every 250 games."""
import csv, glob, sys
import numpy as np
F = sys.argv[2]; S = ['today', 'fourth12', 'fourth40', 'n28']; Moves = 89
Splits = {'late60': [(60, 1), (100, 0)], 'late25': [(25, 2), (100, 0)], 'late20': [(20, 2), (45, 1), (100, 0)], 'n28': [(100, 3)], 'fourth12': [(100, 1)], 'fourth40': [(100, 2)]}
left, count, game, val, differ = [], [], [], {'far': [], 'own': []}, 0; g = 0
for f in sorted(glob.glob(F + '/picks-*')):
    if f.endswith('.t'): continue
    n = f.split('-')[-1]; J = {k: {int(r['board']): [float(r[s]) for s in S] for r in csv.DictReader(open(f'{F}/{k}-{n}'))} for k in val}; last = 0; g += 1
    for r in csv.DictReader(open(f)):
        h = int(r['left']); g += h >= last; last = h; b = int(r['board']); left.append(h); count.append(float(r['count'])); game.append(g)
        same = len({r[s] for s in S}) == 1; assert same == (b not in J['far']); differ += not same
        for k in val: v = J[k].get(b, [1, 1, 1, 1]); t = max(v); val[k].append([x / t for x in v] if t > 0 else [1] * 4)
left, count, game = map(np.array, (left, count, game)); G = game.max() + 1; bands = np.digitize(left, [21, 31, 46, 61, 81]); W = np.bincount(game, count, G)
print(len(left), 'boards,', differ, 'where the searches differ,', len(set(game)), 'games'); rng = np.random.default_rng(1); D = rng.poisson(1, (2000, G)).astype(np.float32); out = []
for k in ('far', 'own'):
    v = np.array(val[k]); per = {}
    for name, sp in Splits.items():
        pick = np.array([next(s for m, s in sp if h <= m) for h in range(101)])[left]; per[name] = 100 * Moves * count * (v[np.arange(len(left)), pick] - v[:, 0])
    yard = np.bincount(game, per['fourth40'], G); print('judge ending in', 'three other networks' if k == 'far' else 'ten-ending-3', '| fourth40 gains %.2f on paper, so 1 there is %.2f in games' % (yard.sum() / W.sum(), 6.4 * W.sum() / yard.sum()))
    for name, d in per.items():
        x = np.bincount(game, d, G); p = x.sum() / W.sum(); e = (D @ x / (D @ W)).std(); q = 6.4 * x.sum() / yard.sum(); eq = (6.4 * (D @ x) / (D @ yard)).std()
        print('  %-9s paper %+.3f ± %.3f  games %+.2f%% ± %.2f  errors %.1f   by to come (12-20 21-30 31-45 46-60 61-80 81-100): %s' % (name, p, e, q, eq, p / e, ' '.join('%+.2f' % (d[bands == b].sum() / count.sum()) for b in range(6))))
        out.append((k, name, round(p, 4), round(e, 4), round(q, 3), round(eq, 3)))
with open(sys.argv[1], 'w', newline='') as f: c = csv.writer(f, lineterminator='\n'); c.writerow('judge,split,gain_paper_pct,se,gain_games_pct,se_games'.split(',')); c.writerows(out)
