#!/usr/bin/env python3
"""Reads `tenlast stretch` games: how many more perfect tens the other search makes when it's used over one stretch only.
     tenstretch.py [spread] FILE...
   Games whose boards are the same after the stretch count as no difference. A game counts as its exact chance over its board's. Luck, of the stretch and after with over and under 12 to come, is taken out with slopes fitted on the other half of the boards. Errors by board, 95%.
   spread: only the errors, times and how many part, not who's ahead."""
import sys
import numpy as np
hide = sys.argv[1] == "spread"
d = np.array([[float(x) for x in l.split(",")] for f in sys.argv[1 + hide:] for l in open(f) if l.count(",") == 15])
v = d[:, 3]; apart = d[:, 4] > 0; a, b = d[:, 5:9] / v[:, None], d[:, 9:13] / v[:, None]
_, at = np.unique(d[:, 1], return_inverse=True); n = len(d); half = at % 2
some = d[:, 0] % 4 == 0; base = a[some, 0].mean()
y = np.where(apart, b[:, 0] - a[:, 0], 0); x = np.where(apart[:, None], b[:, 1:] - a[:, 1:], 0)
def error(e): return 1.96 * np.sqrt((np.bincount(at, e - e.mean()) ** 2).sum()) / n / base * 100
fit = np.empty(n)
for h in (0, 1):
    o, m = half != h, half == h; fit[m] = y[m] - x[m] @ np.linalg.lstsq(x[o] - x[o].mean(0), y[o] - y[o].mean(), rcond=None)[0]
if not hide: print("chance over the board's, by the first player:", round(base, 4))
print(f"{n} games from {at.max() + 1} boards, {100 * apart.mean():.1f}% part. Seconds: {d[:, 13].mean():.3f} the stretch, {d[:, 14].mean():.3f} by the other ({d[:, 14].mean() / d[:, 13].mean():.2f} times), {d[:, 15].mean():.3f} after")
for name, e in (("luck out", fit), ("luck out, slopes 1", y - x.sum(1)), ("luck left in", y)): print(f"{name}: {'hidden' if hide else '%+.2f' % (100 * e.mean() / base)} +- {error(e):.2f}% of tens")
