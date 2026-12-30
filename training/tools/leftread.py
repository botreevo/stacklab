"""Left and right wells side by side: python3 tools/leftread.py OUT NAME... (folders of tools/leftwells.sh).
First, by stack height: what the third output says of a board, and the Tetrises that came in 100 pieces, by the model as it is and by it kept on the left ("better" is the higher of the two averages). Boards whose lower edge is on the side that the player kept to.
Then what a strong player's moves are charged for each 100, with its well on each side, and what they really cost, from the moves charged .02 or more. Errors are standard ones, by episode or by 50 moves."""
import glob, sys
import numpy as np
O, names = sys.argv[1], sys.argv[2:]
def load(pat): return np.concatenate([np.c_[np.loadtxt(f, delimiter=','), np.full(sum(1 for _ in open(f)), i * 1e6)] for i, f in enumerate(sorted(glob.glob(pat)))])
def se(d, g): _, i = np.unique(g, return_inverse=True); return np.sqrt((np.bincount(i, d - d.mean()) ** 2).sum()) / len(d)
for n in names:
    print(n)
    for left in (1, 0):
        a = load(f'{O}/{n}/test-{left}-*.csv'); a = a[a[:, 3] == left]; g = a[:, 0] + a[:, -1]
        print(' well on the', 'left' if left else 'right', '\n  height boards    says   came as is  kept left   says less better')
        for lo, hi in ((0, 20), (0, 3), (4, 6), (7, 9), (10, 11), (12, 12), (13, 13), (14, 15)):
            k = (a[:, 2] >= lo) & (a[:, 2] <= hi)
            if k.sum() < 30: continue
            own, kept = a[k, 6], a[k, 8]; best = own if own.mean() >= kept.mean() else kept; d = a[k, 5] - best
            print(f'  {lo:>2}-{hi:<3} {k.sum():6} {a[k, 5].mean():8.3f} {own.mean():8.3f} {kept.mean():10.3f} {d.mean():+10.3f} +- {se(d, g[k]):.3f}   died {100 * a[k, 7].mean():.1f}%, {100 * a[k, 9].mean():.1f}%')
    for left in (1, 0):
        a = load(f'{O}/{n}/dear-{left}-*.csv'); b = np.arange(len(a)) // 50
        print(f' well on the {"left" if left else "right"}, {len(a)} strong moves, for each 100: charged {100 * a[:, 1].mean():.2f} as it stands, {100 * a[:, 2].mean():.2f} the better way round; really cost {100 * a[:, 3].mean():.2f} +- {100 * se(a[:, 3], b):.2f}; {100 * a[:, 4].mean():.1f}% charged .02 or more')
