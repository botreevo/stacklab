#!/usr/bin/env python3
"""Does a network taught by playouts make its search miss less? The rule is in PLAN.md, 23 December, 04:30 UTC.

  python3 tools/playfit.py OLD.csv NEW.csv    the same landings valued by src/revalue.c with each network

For each rival, its gap to the player's choice. Error variance: what is left of the playouts' gap after the best straight line
through the search's gap, halves of the playouts multiplied so their noise drops out. Errors are from resampling races, 4,000 times."""
import csv, sys, numpy as np
def load(f):
    P = {}
    for r in csv.reader(open(f)): P.setdefault((int(r[0]), int(r[1]), int(r[2])), []).append([float(r[6]), (float(r[11]) + 0), float(r[12])])
    return P
old, new = load(sys.argv[1]), load(sys.argv[2]); assert old.keys() == new.keys(); K = sorted(old)
races = {r: i for i, r in enumerate(dict.fromkeys(k[:2] for k in K))}; n = len(races); Z = np.zeros((n, 2, 9)); C = np.zeros((n, 4))
for k in K:
    a, b = np.array(old[k]), np.array(new[k]); i = races[k[:2]]; assert (a[:, 1:] == b[:, 1:]).all()
    for j, v in enumerate((a, b)):
        g, x, y = (v[1:] - v[0]).T; z = (x + y) / 2
        Z[i, j] += [len(g), g.sum(), z.sum(), (g * g).sum(), (g * z).sum(), (z * z).sum(), (x * y).sum(), 0, 0]
    y = a[:, 1:].mean(1); p, q = a[:, 0].argmax(), b[:, 0].argmax(); C[i] += [1, y[q] - y[p], p != q, 0]
def missed(t): # E[(A-l)(B-l)] with l = s g + c by least squares; the line passes through the means, so cross terms are sums of z
    m, g, z, gg, gz, zz, xy = t[..., :7].T; s = (gz - g * z / m) / (gg - g * g / m); c = (z - s * g) / m
    return ((xy - 2 * (s * gz + c * z) + s * s * gg + 2 * s * c * g + m * c * c) / m).T
rng = np.random.default_rng(1); w = rng.multinomial(n, [1 / n] * n, 4000)
e = missed(Z.sum(0)); B = missed(np.einsum('br,rjk->bjk', w, Z)); f = 1 - e[1] / e[0]; F = 1 - B[:, 1] / B[:, 0]
c = C.sum(0); G = (w @ C[:, 1]) / (w @ C[:, 0])
print(f'{len(K)} positions with a rival, {n} races, {int(Z[:, 0, 0].sum())} rivals')
print(f'error variance {e[0]:.0f} -> {e[1]:.0f} points squared ({e[0] ** .5:.1f} -> {max(e[1], 0) ** .5:.1f} points): falls by {100 * f:.1f}% +/- {100 * F.std():.1f}')
print(f'choice changed in {100 * c[2] / c[0]:.1f}%, worth {c[1] / c[0]:+.2f} +/- {G.std():.2f} points a position')
