#!/usr/bin/env python3
"""As tools/playfit.py, for many networks at once on the same landings, with the differences between them.

  python3 tools/playfits.py OLD.csv NAME=NEW.csv ... [-- KIND=NAME,NAME ...]    the same landings valued by src/revalue.c with each network

For each network, how much its search's error variance is below OLD's, and what its changed choices are worth. Then every kind less every other: the
difference between the mean falls of its networks. Errors are from resampling races, 4,000 times, the same resamples for all."""
import csv, sys, itertools, numpy as np
def load(f):
    P = {}
    for r in csv.reader(open(f)): P.setdefault((int(r[0]), int(r[1]), int(r[2])), []).append([float(r[6]), float(r[11]), float(r[12])])
    return P
args = sys.argv[1:]; cut = args.index('--') if '--' in args else len(args); names = ['old'] + [a.split('=')[0] for a in args[1:cut]]
S = [load(args[0])] + [load(a.split('=')[1]) for a in args[1:cut]]; K = sorted(S[0]); assert all(s.keys() == S[0].keys() for s in S)
races = {r: i for i, r in enumerate(dict.fromkeys(k[:2] for k in K))}; n = len(races); Z = np.zeros((n, len(S), 7)); C = np.zeros((n, len(S), 3))
for k in K:
    A = [np.array(s[k]) for s in S]; i = races[k[:2]]; y = A[0][:, 1:].mean(1); p = A[0][:, 0].argmax()
    for j, v in enumerate(A):
        assert (v[:, 1:] == A[0][:, 1:]).all(); g, a, b = (v[1:] - v[0]).T; z = (a + b) / 2; q = v[:, 0].argmax()
        Z[i, j] += [len(g), g.sum(), z.sum(), (g * g).sum(), (g * z).sum(), (z * z).sum(), (a * b).sum()]; C[i, j] += [1, y[q] - y[p], p != q]
def missed(t): # as in playfit.py
    m, g, z, gg, gz, zz, xy = np.moveaxis(t, -1, 0); s = (gz - g * z / m) / (gg - g * g / m); c = (z - s * g) / m
    return (xy - 2 * (s * gz + c * z) + s * s * gg + 2 * s * c * g + m * c * c) / m
rng = np.random.default_rng(1); w = rng.multinomial(n, [1 / n] * n, 4000)
e = missed(Z.sum(0)); B = missed(np.einsum('br,rjk->bjk', w, Z)); f = 100 * (1 - e / e[0]); F = 100 * (1 - B / B[:, :1])
c = C.sum(0); worth = c[:, 1] / c[:, 0]; W = np.einsum('br,rj->bj', w, C[..., 1]) / np.einsum('br,rj->bj', w, C[..., 0])
print(f'{len(K)} positions with a rival, {n} races, error variance {e[0]:.0f} points squared'); at = {x: i for i, x in enumerate(names)}
for j, x in enumerate(names[1:], 1): print(f'{x:24} {e[j]:5.0f}  falls by {f[j]:5.1f} +/- {F[:, j].std():.1f}%  choice changed in {100 * c[j, 2] / c[j, 0]:.1f}%, worth {worth[j]:+.2f} +/- {W[:, j].std():.2f} points a position')
kinds = {a.split('=')[0]: [at[x] for x in a.split('=')[1].split(',')] for a in args[cut + 1:]}
for a, b in itertools.combinations(kinds, 2):
    x, y = kinds[a], kinds[b]; d = F[:, x].mean(1) - F[:, y].mean(1); v = W[:, x].mean(1) - W[:, y].mean(1)
    print(f'{a} less {b}: falls {f[x].mean() - f[y].mean():+.1f} +/- {d.std():.1f} points further, choices worth {worth[x].mean() - worth[y].mean():+.2f} +/- {v.std():.2f} more')
