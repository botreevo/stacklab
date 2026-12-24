"""The deeper look at the record player's own time (PLAN.md, "The deeper look at the record's own time"): what each setting should gain, before any playouts.
usage: python3 tools/closeonly.py SHARES_DIR LOOK_DIR odd|even|all     SHARES_DIR/SEED.csv from `diallabels shares`, LOOK_DIR/race-SEED.values from `look`, for the boards' risk
A setting is SHARE of the replies kept, DEEP the share three ahead, FIRST (landings further behind by the network alone aren't searched, except on boards that stand to lose .8 of a Tetris or more) and LIMIT (rivals this close two ahead are looked at three
ahead). Its gain here is what the look three ahead at .97 gives its choice over the record player's, or two ahead where nothing was looked at. Only a forecast."""
import glob, os, sys
import numpy as np
INF = 1e9; SHARES = ('.97', '.9', '.8', '.7'); FIRSTS = (INF, 300, 200, 150, 100); LIMITS = (0, 10, 20, 40, 80)
def load(d, values, which):
    files = [f for f in sorted(glob.glob(d + '/*.csv'), key=lambda f: int(os.path.basename(f)[:-4])) if which == 'all' or int(os.path.basename(f)[:-4]) % 2 == (which == 'odd')]
    A = [np.genfromtxt(f, delimiter=',', names=True, deletechars='') for f in files]
    risky = np.concatenate([np.genfromtxt(f'{values}/race-{os.path.basename(f)}'.replace('.csv', '.values'), delimiter=',', names=True)['band'] >= 3 for f in files])
    return files, risky, np.concatenate(A), np.concatenate([np.full(len(a), i) for i, a in enumerate(A)])
def three(a, name, n):  # the three landings' numbers, those that don't exist far below
    x = np.stack([a[f'{name[0]}{j}{name[1]}'] for j in (1, 2, 3)], 1); return np.where(np.arange(3) < n[:, None], x, -INF)
def choice(a, n, risky, share, first, limit, deep=None):
    """which landing is played, how many are searched two ahead, and how many three"""
    own, two, far = three(a, ('own', ''), n), three(a, ('two', '_' + share), n), three(a, ('far', '_' + (deep or share)), n); row = np.arange(len(a))
    on = (own >= own[:, :1] - first) | risky[:, None]; on[:, 0] = True; two = np.where(on, two, -INF); best = two.argmax(1); gap = two[row, best][:, None] - two
    near = gap < limit; near[row, best] = True; ask = near.sum(1) > 1
    far = np.where((far[:, 0] == 0)[:, None], two, far)  # another share found no rival within the table's limit there
    pick = np.where(ask, np.where(near, far, -INF).argmax(1), best)
    k = on.sum(1); return pick, np.where(k > 1, k, 0), np.where(ask, near.sum(1), 0)
if __name__ == '__main__':
    files, risky, a, part = load(*sys.argv[1:4]); n = a['landings'].astype(int); row = np.arange(len(a)); old = choice(a, n, risky, '.97', INF, 0)[0]
    two, far = three(a, ('two', '_.97'), n), three(a, ('far', '_.97'), n)
    judge = np.where((far[:, 0] != 0)[:, None], far, two); print(len(files), 'files,', len(a), 'positions; share deep first limit | forecast gain in 10,000 moves | changed | landings a move two ahead, three ahead')
    for s, d, f, l in ((s, d, f, l) for s in SHARES for d in SHARES for f in FIRSTS for l in LIMITS if float(d) <= float(s) and (l or d == s)):
        pick, k2, k3 = choice(a, n, risky, s, f, l, d); g = np.where(n > 0, (judge[row, pick] - judge[row, old]) / 1200, 0); by = np.array([g[part == p].mean() for p in np.unique(part)])
        print(f'{s} {d} {"all" if f == INF else f} {l} | {1e4 * g.mean():+.2f} +/- {1e4 * max(by.std(ddof=1) / len(by) ** .5, g.std() / len(g) ** .5):.2f} | {100 * (pick != old).mean():.1f}% | {k2.mean():.2f} {k3.mean():.2f}')
