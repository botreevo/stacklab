# Simple dealing rules in hunts, compared on paper by tools/bestdeal.py's model: python3 tools/simpledeal.py WORK KIND A NAME...     prints KIND,A,K,tens,push,deals for a range of K. q: the chance of a ten a piece leaves
# power: x = A ln(1 + K q). bend: x = A q / (q + 1/K). lean: the xs that make most of (sum of odds x V) - (mean square of x) / A, V = (1 + K) q / (1 + K q), what q is worth when hunts are dealt by 1 + K q
import os, sys
kind, A = sys.argv[2], float(sys.argv[3]); sys.argv = [sys.argv[0], sys.argv[1], *sys.argv[4:]]
import numpy as np, bestdeal as b
def rule(K):
    if kind == 'power': f = lambda q: A * np.log1p(K * q)
    elif kind == 'bend': f = lambda q: A * q / (q + 1 / K)
    elif kind[:4] == 'hill': m = float(kind[4:]); f = lambda q: A * q ** m / (q ** m + K ** -m)
    else:
        V = lambda q: (1 + K) * q / (1 + K * q); return lambda q, W3, h: b.climb(V(q), 1 / A), b.bestrule(1 / A, 0)[1]
    return lambda q, W3, h: b.centre(f(q)), lambda w: np.full(len(w), f(1.))
for K in np.geomspace(float(os.environ.get("LOW", 3)), float(os.environ.get("HIGH", 1e5)), 14):
    r = b.run(*rule(K)); print(f'{kind},{A:g},{K:.5g},{100 * r[0]:.3f},{r[1]:.5f},{r[2]:.2f}', flush=True)
    if r[1] > .95: break
