"""Gives a race network of the row-and-column shape (24, 16, 64) another way to read the board, without changing how it plays: python3 tools/sees.py NET OUT KIND [SEED]
KIND: holes or cells, src/sees.h's SEES=1 or 2; patterns, DEEP=1, a 3x3 filter over the 4x3 filters' outputs. New weights start random going in and 0 going out;
the 3x3 filters are all 0, and learn from there."""
import sys, numpy as np
net = np.fromfile(sys.argv[1], '<f4'); assert len(net) == 51898; kind = sys.argv[3]; g = np.random.default_rng(int(sys.argv[4]) if len(sys.argv) > 4 else 1)
if kind == 'patterns': w = np.concatenate([net[:208], np.zeros(145 * 16, '<f4'), net[208:]])
else:
    n = dict(holes=88, cells=201)[kind]; w = np.concatenate([net, (np.sqrt(6 / n) * (g.random((n, 64)) - .5)).ravel(), np.zeros(64 + 64 * 64)])
w.astype('<f4').tofile(sys.argv[2]); print(f'{len(net):,} weights to {len(w):,}')
