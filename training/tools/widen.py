"""Makes a race network of the row-and-column shape wider without changing how it plays: python3 tools/widen.py NET OUT ROWF COLF HID [SEED]
From 24, 16, 64. Build with -DROWF= -DCOLF= -DHID= to match. New units start as in tools/widen_goals.py: random weights coming in, zeros going out."""
import sys, os, numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from widen_goals import parts, size, cut, widen, K
old = (24, 16, 64); new = tuple(map(int, sys.argv[3:6])); seed = int(sys.argv[6]) if len(sys.argv) > 6 else 1
net = np.fromfile(sys.argv[1], '<f4'); head = lambda s: (s[2] + 1) * K; assert len(net) == size(*old) - head(old)
w = widen(cut(np.concatenate([net, np.zeros(head(old), '<f4')]), *old), old, new, np.random.default_rng(seed)); w = w[:len(w) - head(new)]
w.tofile(sys.argv[2]); print(f'{len(net):,} weights to {len(w):,}')
