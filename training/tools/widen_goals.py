"""Makes a src/goals.c training state wider without changing how it plays.
usage: python3 tools/widen_goals.py STATE OUT ROWF COLF HID [SEED] [MODEL]     from 24, 16, 64; build src/goals.c with -DROWF= -DCOLF= -DHID= to match
New units get random weights coming in, at the spread of the old ones, and zeros going out to old units and to the outputs. So every output
is the same at first (up to rounding), and the new units start learning at once. MODEL is the playing network alone, for goals play."""
import sys, numpy as np
H, IN, K = 16, 16, 10
def parts(R, C, D): return [('kernel', (13, H)), ('rows', (10*H+1, R)), ('cols', (18*H+1, C)), ('dense', (18*R+10*C+IN, D)), ('residual', (D+1, D)), ('out', (D+1,)), ('win', (D+1,)), ('head', (D+1, K))]
def size(*s): return sum(int(np.prod(x)) for _, x in parts(*s))
def cut(a, *s):
    o = {}; i = 0
    for n, x in parts(*s): k = int(np.prod(x)); o[n] = a[i:i+k].reshape(x); i += k
    assert i == len(a); return o
def widen(o, old, new, rng): # rng None: new entries are 0, for the optimizer's averages
    (r, c, d), (R, C, D) = old, new; w = {n: np.zeros(x, '<f4') for n, x in parts(*new)}; draw = lambda like, shape: rng.normal(0, like.std(), shape).astype('<f4') if rng is not None else np.zeros(shape, '<f4')
    w['kernel'][:] = o['kernel']; w['rows'][:, :r] = o['rows']; w['rows'][:-1, r:] = draw(o['rows'][:-1], (10*H, R-r)); w['cols'][:, :c] = o['cols']; w['cols'][:-1, c:] = draw(o['cols'][:-1], (18*H, C-c))
    w['dense'][:, d:] = draw(o['dense'], (len(w['dense']), D-d)) # all features into the new hidden units; the new features into old ones stay 0
    for y in range(18): w['dense'][y*R:y*R+r, :d] = o['dense'][y*r:y*r+r]
    for x in range(10): w['dense'][18*R+x*C:18*R+x*C+c, :d] = o['dense'][18*r+x*c:18*r+x*c+c]
    w['dense'][-IN:, :d] = o['dense'][-IN:]
    w['residual'][:d, :d] = o['residual'][:d]; w['residual'][D, :d] = o['residual'][d]; w['residual'][:D, d:] = draw(o['residual'][:d], (D, D-d))
    for n in ('out', 'win', 'head'): w[n][:d] = o[n][:d]; w[n][D] = o[n][d]
    return np.concatenate([w[n].ravel() for n, _ in parts(*new)])
if __name__ == '__main__':
    raw = open(sys.argv[1], 'rb').read(); new = tuple(map(int, sys.argv[3:6])); old = (24, 16, 64); n = size(*old); head = (old[2]+1)*K; net = n-head; f = np.frombuffer(raw[:4*4*n], '<f4')
    # in the file: learner, playing network (each with its head), then both averages of the network and both of the head
    a, b = f[:n], f[n:2*n]; m = np.concatenate([f[2*n:2*n+net], f[2*n+2*net:2*n+2*net+head]]); v = np.concatenate([f[2*n+net:2*n+2*net], f[2*n+2*net+head:]])
    seed = int(sys.argv[6]) if len(sys.argv) > 6 else 1; W = [widen(cut(x, *old), old, new, np.random.default_rng(seed) if i < 2 else None) for i, x in enumerate((a, b, m, v))]; t = size(*new)-(new[2]+1)*K
    with open(sys.argv[2], 'wb') as o:
        for x in (W[0], W[1], W[2][:t], W[3][:t], W[2][t:], W[3][t:]): o.write(x.tobytes())
        o.write(raw[16*n:])
    if len(sys.argv) > 7: W[1].tofile(sys.argv[7])
    print(f'{n:,} weights to {size(*new):,}')
