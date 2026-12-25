"""Is a taught network's look nearer the truth than the one it came from? python3 tools/tenleafgate.py BEFORE.csv TAUGHT.csv...   (src/tenteachers.c's values, K=2 is enough)     PLAN.md, "Teaching the perfect-ten network the boards where the search ends"
Squared error, in squared % of the chance, among good landings of Turbo8's judged positions, by tools/tenteachers.py's own measure; the mean over the taught ones less before, positions resampled together 2,000 times."""
import sys, os, numpy as np
code = open(os.path.dirname(os.path.abspath(__file__)) + '/tenteachers.py').read(); code = code[:code.index('def main')]
def errors(name):
    sys.argv = ['x', name]; g = {}; exec(code, g); return {k: np.array(v) for k, v in g['rows']('SF').items() if k[0] in g['names']}, g['w'], g['d']
files = sys.argv[1:]; (old, w, d), new = errors(files[0]), [errors(f) for f in files[1:]]; assert all((x[1] == w).all() and (x[2] == d).all() for x in new)
rng = np.random.default_rng(5); B = [rng.integers(0, len(w), len(w)) for _ in range(2000)]; m = lambda r, i=slice(None): 1e4 * (w[i] @ r[i]) / (w[i] @ d[i]); print(len(w), 'positions')
for t, judge in (('S', 'short judge'), ('F', 'full judge')):
    for n in ('value', 'one piece on', 'two on', 'three on'):
        o = old[n, t]; print(f'{judge}, {n}: before {m(o):.2f} squared % (typical {abs(m(o)) ** .5:.2f}%)', end='')
        for r in [x[0][n, t] for x in new] + ([np.mean([x[0][n, t] for x in new], 0)] if len(new) > 1 else []):
            f = m(r - o); s = np.std([m(r - o, b) for b in B]); print(f' | {f:+.2f} +- {s:.2f} ({f / s:+.1f})', end='')
        print()
