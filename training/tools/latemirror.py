"""The late boards that tools/tenending.sh teaches from, left for right, for a network with its well on the left: python3 tools/latemirror.py build/late build/late-left
Then LATE=build/late-left tools/tenending.sh NET OUT. A record is a key of eight bytes (four rows of ten cells in the low 40 bits, the rest as it was) and the chance."""
import glob, os, sys, numpy as np
T = np.dtype([('k', '<u8'), ('v', '<f4')]); u = np.uint64
def turned(k):
    o = k >> u(40) << u(40)
    for y in range(4):
        for x in range(10): o |= (k >> u(10 * y + x) & u(1)) << u(10 * y + 9 - x)
    return o
a, b = sys.argv[1:]; os.makedirs(b, exist_ok=True)
for f in sorted(glob.glob(a + '/*.bin')):
    d = np.fromfile(f, T); k = d['k'].copy(); d['k'] = turned(k); assert (turned(d['k']) == k).all(); d.tofile(f'{b}/{os.path.basename(f)}'); print(os.path.basename(f), len(d), 'boards')
