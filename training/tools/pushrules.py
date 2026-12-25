"""Tetrises, NES points and top-outs against measured push, for each way of dealing: python tools/pushrules.py OUT [LEVELS]. Each rule's figure at a level is read from a smooth curve through its strengths, on ln push. Errors from drawing the games again, all rules together."""
import csv, glob, os, sys
import numpy as np
from collections import defaultdict
d = defaultdict(dict)
for f in glob.glob(sys.argv[1] + "/*.csv"):
    k, s = os.path.basename(f)[:-4].rsplit(".", 1)[0].split(".", 1)
    for r in csv.reader(open(f)):
        d[k, float(s)][int(r[0])] = [float(x) for x in r]
games = sorted(set.intersection(*(set(v) for v in d.values())))
A = {k: np.array([v[g] for g in games]) for k, v in d.items()}  # game,points,Tetrises,lines,pieces,end,deals,ms,got,due,var
assert len(games) == max(len(v) for v in d.values()), "games missing"
levels = [int(x) for x in sys.argv[2].split(",")] if len(sys.argv) > 2 else [-10, -5, -2, 2, 5, 10]
rules = [k for k in ("points", "points-cost", "tetris", "tetris-cost", "points-each", "tetris-each") if any(q[0] == k and q[1] for q in A)]
def cells(i):
    out = {}
    for k, v in A.items():
        v = v[i]
        n = v[:, 6].sum()
        out[k] = np.array([(v[:, 7].sum() / n) ** .5, v[:, 2].mean(), v[:, 1].mean() / 1000, 100 * (v[:, 5] > 0).mean(), v[:, 8].mean(), v[:, 4].mean(), v[:, 7].mean()])
    return out
def read(c, rule, level):
    s = sorted(q[1] for q in c if q[0] == rule and q[1] * level > 0)
    v = np.array([c[rule, x] for x in s]); v = v[np.argsort(v[:, 0])]
    x, X = np.log(v[:, 0]), np.log(.0425 * abs(level))
    if not x[0] - .1 <= X <= x[-1] + .1: return np.full(6, np.nan)
    return np.array([np.polyval(np.polyfit(x, v[:, j], min(3, len(x) - 1)), X) for j in range(1, 7)])
i = np.arange(len(games)); c = cells(i)
print(len(games), "games; level 0:", np.round(c["points", 0.], 2))
for k in sorted(c): print(k[0], k[1], "push %.4f Tetrises %.2f points %.1fk ended early %.1f%% luck %.2f pieces %.0f spent %.2f" % tuple(c[k]))
rng = np.random.default_rng(1); boots = []
for _ in range(200):
    b = cells(rng.integers(0, len(games), len(games))); boots.append({(r, l): read(b, r, l) for r in rules for l in levels})
for l in levels:
    print("level", l)
    base = read(c, "points", l)
    for r in rules:
        v = read(c, r, l); q = np.array([b[r, l] for b in boots]); e = q.std(0); w = (q - np.array([b["points", l] for b in boots])).std(0)
        print("  %-12s Tetrises %6.2f ± %.2f (against today's %+.2f ± %.2f) points %6.1fk ± %.1f early %5.1f%% luck %.2f pieces %.0f spent %.2f" % (r, v[0], e[0], v[0] - base[0], w[0], v[1], e[1], v[2], v[3], v[4], v[5]))
