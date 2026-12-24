"""Positions of src/diallabels.c.  pair OLD.pos NEW.pos: the two choices beside each other, for `diallabels value`.
read WORK: what the new network's choices are worth against the old one's, 5 pieces ahead, in Tetrises a move and a race of 10,000."""
import glob, os, re, sys
import numpy as np
T = np.dtype([('rows', '<u2', 20), ('landing', '<u2', 20), ('setting', '<i2'), ('piece', '<i2'), ('points', '<i2'), ('left', '<i2'), ('value', '<f4')])
if sys.argv[1] == 'pair':
    a, b = (np.fromfile(f, T) for f in sys.argv[2:4])
    assert len(a) == len(b) and (a['rows'] == b['rows']).all() and (a['piece'] == b['piece']).all()
    out = np.empty(2 * len(a), T); out[0::2] = a; out[1::2] = b; out.tofile(sys.stdout.buffer)
else:
    for kind in ('race', 'danger'):
        gain, differ, n = [], 0, 0  # by file, as positions in one game go together
        for f in sorted(glob.glob(f'{sys.argv[2]}/chosen/{kind}-*.csv')):
            a = np.genfromtxt(f, delimiter=',', names=True, ndmin=1); m = os.path.getsize(f.replace('/chosen/', '/pos/').replace('.csv', '.pos')) // T.itemsize
            gain.append((a['second'] - a['first']).sum() / 1200 / m); differ += len(a); n += m
        g = np.array(gain); s = g.std(ddof=1) / len(g) ** .5
        print(f'{kind}: {n} positions, {100 * differ / n:.1f}% chosen otherwise; new less old {g.mean():.6f} +/- {s:.6f} Tetrises a move, {1e4 * g.mean():.2f} +/- {1e4 * s:.2f} in 10,000')
