"""Write a depth-by-depth pair of networks for src/ending.h.   usage: export.py RUN DEPTH OUT"""
import sys
from score import *
run, depth, out = sys.argv[1], int(sys.argv[2]), sys.argv[3]
a, b = (chain(f'{run}-{k}', depth) for k in 'ab'); assert len(a) == len(b) == depth + 1
with open(out, 'wb') as f:
    f.write(np.int32(depth).tobytes())
    for pair in zip(a[1:], b[1:]):
        for net in pair:
            for x in [net.table()] + [w.T if w.dim() == 2 else w for w in net.mats()]: f.write(x.detach().numpy().astype(np.float32).tobytes())
