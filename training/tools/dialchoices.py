"""Positions of src/diallabels.c.  pair OLD.pos NEW.pos: the two choices beside each other, for `diallabels value`.
read WORK [OTHER]: what the new network's choices are worth against the old one's, 5 pieces ahead, in Tetrises a move and a race of 10,000.
With OTHER, less what the network there gains on the same positions. The error is the larger of by file and by position, and the share of the
variance in the ten largest positions is shown, as a few dangerous boards can hold most of it."""
import glob, os, re, sys
import numpy as np
T = np.dtype([('rows', '<u2', 20), ('landing', '<u2', 20), ('setting', '<i2'), ('piece', '<i2'), ('points', '<i2'), ('left', '<i2'), ('value', '<f4')])
if sys.argv[1] == 'pair':
    a, b = (np.fromfile(f, T) for f in sys.argv[2:4])
    assert len(a) == len(b) and (a['rows'] == b['rows']).all() and (a['piece'] == b['piece']).all()
    out = np.empty(2 * len(a), T); out[0::2] = a; out[1::2] = b; out.tofile(sys.stdout.buffer)
else:
    def gains(work, kind):
        out, differ = [], 0
        for f in sorted(glob.glob(f'{sys.argv[2]}/chosen/{kind}-*.csv')):
            m = os.path.getsize(f.replace('/chosen/', '/pos/').replace('.csv', '.pos')) // T.itemsize; g = np.zeros(m)
            a = np.genfromtxt(f.replace(sys.argv[2], work), delimiter=',', names=True, ndmin=1)
            g[a['position'].astype(int)] = (a['second'] - a['first']) / 1200; differ += len(a); out.append(g)
        return out, differ
    for kind in ('race', 'danger'):
        g, differ = gains(sys.argv[2], kind)
        if len(sys.argv) > 3: g = [x - y for x, y in zip(g, gains(sys.argv[3], kind)[0])]
        files = np.array([x.mean() for x in g]); x = np.concatenate(g); q = (x - x.mean()) ** 2
        s = files.std(ddof=1) / len(files) ** .5, x.std(ddof=1) / len(x) ** .5
        print(f'{kind}: {len(x)} positions, {100 * differ / len(x):.1f}% chosen otherwise; new less {"other" if len(sys.argv) > 3 else "old"} {1e4 * x.mean():.2f} +/- {1e4 * max(s):.2f} Tetrises in 10,000 moves (by file {1e4 * s[0]:.2f}, by position {1e4 * s[1]:.2f}); ten largest hold {100 * np.sort(q)[-10:].sum() / q.sum():.0f}% of the variance')
