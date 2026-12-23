"""Positions where networks choose differently, for `changes label` (src/changes.c).
usage: python3 tools/disagree.py MOVES CHOICES ... > POSITIONS     MOVES from `changes races`, CHOICES from `changes choose` on them, one file a network
A line a position: seed,race,left,piece,board before, the player's choice, then every other landing chosen, the most chosen first, at most three.
Landings that top out are left out. On stderr: positions, and how often each network differs."""
import collections, sys
D = {}
for f in sys.argv[2:]:
    n = 0
    for l in open(f):
        w = l.rstrip().split(','); n += 1
        if w[6] == '0' and w[8] == '0': D.setdefault(tuple(w[:6]), collections.Counter())[w[7]] += 1
    print(f, n, 'moves differ', file=sys.stderr)
n = 0
for l in open(sys.argv[1]):
    w = tuple(l.split(',')[:6])
    if w in D: n += 1; print(*w, *(b for b, _ in D[w].most_common(3)), sep=',')
print(n, 'positions', file=sys.stderr)
