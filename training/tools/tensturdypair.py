"""Pairs of networks on the same deals, luck counted the sturdy way (tensturdy.py), as means over the pair:   python3 tools/tensturdypair.py OUT FIRST GAMES A1,A2 [B1,B2 ...]
Prints each network, each pair's mean, and the first pair less every other one: seed by seed in the order given, then the mean. Every difference is taken deal by deal, so its error is the luck of the deals; what another seed would do isn't in it."""
import sys, os, runpy, io, contextlib, numpy as np
O, F, N, P = sys.argv[1], sys.argv[2], sys.argv[3], [p.split(',') for p in sys.argv[4:]]
sys.argv = ['tensturdy.py', O, F, N, P[0][0], P[0][1]]
with contextlib.redirect_stdout(io.StringIO()), np.errstate(all='ignore'): t = runpy.run_path(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'tensturdy.py'))
load, less = t['load'], t['less']; D = {n: load(n) for p in P for n in p}
def show(name, v): m, s = v.mean(), v.std(ddof=1) / len(v) ** .5; print(f'{name},{m:.4f},{s:.4f},{1.96 * s:.4f},{m / s:.2f}')
print('what,percent_points,se,ci95,errors')
if os.environ.get('STRETCHES'): # tensturdy.py's STRETCHES: the luck of everyone in the comparison, stretch by stretch
    every = lambda *names: np.concatenate([D[n][1] for n in dict.fromkeys(names)], 1)
    for n in D: show(n, less(D[n][0], every(*D)))
    for q in P[1:]:
        for a, b in zip(P[0], q): show(f'{a} less {b}', less(D[a][0] - D[b][0], every(a, b)))
        show(f'mean {"+".join(P[0])} less {"+".join(q)}', less(sum(D[a][0] - D[b][0] for a, b in zip(P[0], q)) / len(q), every(*P[0], *q)))
    sys.exit()
for n in D: show(n, less(*D[n]))
for p in P: show('mean ' + '+'.join(p), sum(less(*D[n]) for n in p) / len(p))
for q in P[1:]:
    d = [less(D[a][0] - D[b][0], D[a][1] - D[b][1]) for a, b in zip(P[0], q)]
    for a, b, v in zip(P[0], q, d): show(f'{a} less {b}', v)
    show(f'mean {"+".join(P[0])} less {"+".join(q)}', sum(d) / len(d))
