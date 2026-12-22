"""Greedy 340-piece races by the student, with a fitted network for each of the last n pieces.
usage: ends.py FIRST_BLOCK LAST_BLOCK RUN [N ...]     n=0 is the student throughout, as race plays it"""
import csv, json, sys
from play import *

def ends(S, first, last, most, length=340):
    """Student races up to the last `most` pieces, keeping the board before each of those."""
    seeds = [47319980 + b * 256 + i for b in range(first, last + 1) for i in range(256)]
    p = np.empty((len(seeds), length), np.uint8)
    for i, s in enumerate(seeds): S.lib.pieces(s, length, ptr(p[i:i + 1]))
    b = np.zeros((len(seeds), 15), np.uint16); total = np.zeros(len(seeds)); dead = np.zeros(len(seeds), bool); kept = {}
    for t in range(length + 1):
        if length - t <= most: kept[length - t] = (b.copy(), total.copy(), dead.copy())
        if t == length: break
        step(S, b, total, dead, p[:, t], length - t)
    return p, kept

if __name__ == '__main__':
    torch.set_num_threads(int(os.environ.get('THREADS', 4))); first, last, run = int(sys.argv[1]), int(sys.argv[2]), sys.argv[3]
    nets = chain(run, 400); S = student(); ns = [int(x) for x in sys.argv[4:]] or [len(nets) - 1]
    p, kept = ends(S, first, last, max(ns)); base, _, bd = kept[0][1], 0, kept[0][2]
    print(json.dumps(dict(n=0, races=len(base), points=round(base.mean(), 1), se=round(base.std() / len(base)**.5, 1), topped=round(float(bd.mean()), 4))), flush=True)
    for n in ns:
        b, total, dead = (x.copy() for x in kept[n]); before = dead.copy()
        for t in range(340 - n, 340): step(lambda c, k: predict(nets[k], c), b, total, dead, p[:, t], 340 - t)
        d = total - base
        print(json.dumps(dict(run=run, n=n, points=round(total.mean(), 1), change=round(d.mean(), 1), se=round(d.std() / len(d)**.5, 1), topped=round(float(dead.mean()), 4), dead_already=round(float(before.mean()), 4))), flush=True)
