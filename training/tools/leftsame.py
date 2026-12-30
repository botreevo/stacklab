"""Two endless networks played on from the same boards with the same pieces (src/endlessapp.c, `from`): python3 tools/leftsame.py FOLDER A B   p-BOARDS-A.csv against p-BOARDS-B.csv. Tetrises in 100 pieces and deaths, each network in the better of its two ways to play. Errors are standard ones, over 20 runs of boards together."""
import sys, numpy as np
O, A, B = sys.argv[1:]
load = lambda b, w: np.loadtxt(f'{O}/p-{b}-{w}.csv', delimiter=',')
def se(d): g = [x.mean() for x in np.array_split(d, 40)]; return np.std(g, ddof=1) / 40 ** .5
T = []
for l, side in ((1, 'left'), (0, 'right')):
    for who in (A, B):
        x, y = load(f'{who}-{l}', A), load(f'{who}-{l}', B); k = [1 if v[:, 3].mean() > v[:, 1].mean() else 0 for v in (x, y)]
        a, b = x[:, [1 + 2 * k[0], 2 + 2 * k[0]]], y[:, [1 + 2 * k[1], 2 + 2 * k[1]]]; T.append((x[:, 0], a, b)); print(f'boards by {who}, well on the {side}: {len(a)}, {A} {a[:,0].mean():.3f} (died {100*a[:,1].mean():.1f}%), {B} {b[:,0].mean():.3f} (died {100*b[:,1].mean():.1f}%), {A} less {B} {(a-b)[:,0].mean():+.3f} +- {se((a-b)[:,0]):.3f}, deaths {100*(a-b)[:,1].mean():+.2f} +- {100*se((a-b)[:,1]):.2f} points')
h = np.concatenate([t[0] for t in T]); a = np.concatenate([t[1] for t in T]); b = np.concatenate([t[2] for t in T])
for lo, hi in ((0, 20), (0, 9), (10, 13), (14, 20)):
    k = (h >= lo) & (h <= hi); d = (a - b)[k]; print(f'all, {lo} to {hi} high: {k.sum()}, {A} {a[k,0].mean():.3f}, {B} {b[k,0].mean():.3f}, {d[:,0].mean():+.3f} +- {se(d[:,0]):.3f}; died {100*a[k,1].mean():.1f}, {100*b[k,1].mean():.1f}%, {100*d[:,1].mean():+.2f} +- {100*se(d[:,1]):.2f}')
