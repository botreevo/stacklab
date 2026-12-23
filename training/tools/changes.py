"""What one network gains over another, move by move: PLAN.md, "Why doesn't less error make more Tetrises?".
usage: python3 tools/changes.py DIR RACES OUT.csv     DIR has PAIR-FIRST.csv from src/changes.c: play, then values by the old network and by the new one
In each pair the first letter is the new network, whose races these are, and the second the old: F first fit, N four times the labels (seed 1),
B those and the search's opinion (play15), O Tetris-only 1.
Tetrises a race. Errors are over races."""
import csv, glob, sys
import numpy as np
D, RACES, OUT = sys.argv[1], int(sys.argv[2]), sys.argv[3]; NAMES = dict(FO='first fit over Tetris-only 1', NO='four times over Tetris-only 1', NF='four times over first fit', BO='both kinds over Tetris-only 1', BN='both kinds over four times')
def holes(s): # empty cells with a filled one above
    r = [int(s[3 * y:3 * y + 3], 16) for y in range(20)]; top = n = 0
    for w in r: n += bin(top & ~w).count('1'); top |= w
    return n
rows = []
for pair, title in NAMES.items():
    if not glob.glob(f'{D}/{pair}-*.csv'): continue
    R = [r for f in sorted(glob.glob(f'{D}/{pair}-*.csv')) for r in csv.reader(open(f)) if int(r[1]) < RACES]; race = np.array([int(r[1]) for r in R]); left = np.array([int(r[2]) for r in R]); over = np.array([int(r[6]) or int(r[8]) for r in R])
    seen = np.unique(np.concatenate([np.arange(int(f.split('-')[-1][:-4]), int(f.split('-')[-1][:-4]) + 25) for f in glob.glob(f'{D}/{pair}-*.csv')])); seen = seen[seen < RACES]; n = len(seen); at = np.searchsorted(seen, race)
    P = np.array([[float(v) for v in r[9:17]] for r in R]).reshape(-1, 4, 2) / 1200; topped = np.array([[int(r[17]), int(r[18])] for r in R]); V = np.array([[float(v) for v in r[19:23]] for r in R]); old = np.abs(V[:, 0] - V[:, 1]); both = (V[:, 0] - V[:, 1] + V[:, 2] - V[:, 3]) / 2; m = P.mean(2)
    H = np.array([[holes(r[i]) for i in (4, 5, 7)] for r in R]); risky = (H[:, 0] >= 2) | (H[:, 1:] > H[:, :1]).any(1)
    def add(split, k):
        r = dict(pair=title, moves=split, races=n, changes_a_race=f'{k.sum() / n:.2f}')
        for j, w in ((1, 3), (2, 10), (3, 30)):
            s = np.bincount(at[k], m[k, j], n); r[f'gain_{w}'] = f'{s.mean():+.4f}'; r[f'error_{w}'] = f'{s.std() / n ** .5:.4f}'
        r['points_a_change_30'] = f'{1200 * m[k, 3].mean():+.1f}' if k.any() else ''; r['topped_new_less_old_pct'] = f'{100 * (topped[k, 0] - topped[k, 1]).mean() / 16:+.2f}' if k.any() else ''
        for j, w in ((2, 10), (3, 30)): # what following only the changes that are for the better would add: chosen by one half, scored by the other (too low), or by all (too high)
            a, b = P[k, j, 0], P[k, j, 1]; r[f'only_good_least_{w}'] = f'{((a > 0) * b + (b > 0) * a).sum() / 2 / n:+.4f}'; r[f'only_good_most_{w}'] = f'{np.maximum(m[k, j], 0).sum() / n:+.4f}'
            c = np.mean((a - a.mean()) * (b - b.mean())) if k.sum() > 1 else 0; r[f'true_spread_{w}'] = f'{1200 * max(c, 0) ** .5:.0f}'
        rows.append(r); print(*[f'{x}={y}' for x, y in r.items() if x not in ('pair', 'races')][:8], *[f'{x}={y}' for x, y in r.items()][13:], sep='  ')
    print(f'\n{title}: {n} races'); every = np.ones(len(R), bool); add('all', every)
    for s, k in {'over 200 to come': left > 200, '60 to 200 to come': (left >= 60) & (left <= 200), 'under 60 to come': left < 60, 'holes rule': risky, 'no holes': ~risky, 'old search under 10 points apart': old < 10, 'old search 10 to 30 apart': (old >= 10) & (old < 30), 'old search 30 or more apart': old >= 30,
                 'the average of both values agrees': both > 0, 'the average of both values disagrees': both <= 0}.items(): add(s, k)
w = csv.DictWriter(open(OUT, 'w', newline=''), list(rows[0]), lineterminator='\n'); w.writeheader(); w.writerows(rows)
