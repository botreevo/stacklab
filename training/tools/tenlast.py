#!/usr/bin/env python3
"""Reads src/tenlast.c's games: how many more perfect tens each player makes than the first, from the same boards with the same pieces.
     tenlast.py [spread] NAME,NAME,... FILE...
   A game counts as its exact chance over its board's, as boards were drawn by that. The luck of all players' pieces, before and after 12 to come, is taken out with slopes fitted on the other half of the boards. Errors are by board, 95%, from the ratio to the first player's mean.
   spread: only the errors and times, not who's ahead."""
import sys
import numpy as np
hide = sys.argv[1] == "spread"
names, files = sys.argv[1 + hide].split(","), sys.argv[2 + hide:]
rows = {}
for f in files:
    for l in open(f):
        r = l.strip().split(",")
        if len(r) == 4 + 4 * len(names): rows[int(r[0])] = [float(x) for x in r]
d = np.array([rows[k] for k in sorted(rows)]); board, v = d[:, 1].astype(int), d[:, 3]
c = d[:, 4::4] / v[:, None]; luck = np.concatenate([d[:, 5::4], d[:, 6::4]], 1) / v[:, None]; sec = d[:, 7::4]
_, at = np.unique(board, return_inverse=True); half = at % 2
def clean(y, x):
    out = np.empty_like(y)
    for h in (0, 1):
        a, b = half != h, half == h; m = x[a].mean(0)
        s = np.linalg.lstsq(x[a] - m, y[a] - y[a].mean(), rcond=None)[0]; out[b] = y[b] - x[b] @ s
    return out
def mean(y):
    e = np.bincount(at, y - y.mean()); return y.mean(), 1.96 * np.sqrt((e ** 2).sum()) / len(y)
print(f"{len(d)} games from {at.max() + 1} boards; chance over the board's, {names[0]}: {'hidden' if hide else '%.4f' % c[:, 0].mean()}")
print("player,seconds a game,times the first's,games that end otherwise,more tens %,95% +-,luck left in: more tens %,95% +-")
base = c[:, 0].mean()
for k, n in enumerate(names):
    if not k: print(f"{n},{sec[:, 0].mean():.3f},1,,,,,"); continue
    y = c[:, k] - c[:, 0]; x = luck[:, [0, k, len(names), len(names) + k]]; x = np.stack([x[:, 0], x[:, 1] - x[:, 0], x[:, 2], x[:, 3] - x[:, 2]], 1)
    raw = mean(y - y.mean() * (c[:, 0] / base - 1)); m = mean(clean(y, x))
    show = lambda q: "hidden" if hide else f"{100 * q / base:+.2f}"
    print(f"{n},{sec[:, k].mean():.3f},{sec[:, k].mean() / sec[:, 0].mean():.2f},{(abs(y) > 1e-9).mean():.3f},{show(m[0])},{100 * m[1] / base:.2f},{show(raw[0])},{100 * raw[1] / base:.2f}")
