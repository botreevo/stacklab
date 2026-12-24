"""Do bigger networks trained by self-play hold more of what playouts know? PLAN.md. python3 tools/yardstick.py DIR
DIR/KIND-NUMBER.csv are the held-out landings valued by src/revalue.c with each network of a kind; DIR/record-1.csv is the best player's network.
Error left: the variance of what a network's search misses of the playouts' gaps, without their noise (left in tools/learnable.py), points squared.
Worth: what its choices make over the best player's, by the playouts, Tetrises a race. Errors join resampled races (the same for all) with the spread
between networks of a kind, pooled over kinds."""
import glob, os, sys, numpy as np
from learnable import RATE, left, load, table
d = sys.argv[1]; F = {os.path.basename(f)[:-4]: load(f) for f in sorted(glob.glob(d + '/*-[0-9]*.csv'))}; keys = sorted(F['record-1'])
race = {r: i for i, r in enumerate(dict.fromkeys(k[:2] for k in keys))}; at = np.array([race[k[:2]] for k in keys]); n = len(race); W = np.random.default_rng(1).multinomial(n, [1 / n] * n, 4000)
T = {x: table(f, keys) for x, f in F.items()}; y = T['record-1'][..., 1:].mean(2); I = np.arange(len(keys)); pick = {x: np.nanargmax(t[..., 0], 1) for x, t in T.items()}; base = y[I, pick['record-1']]; E = {}; V = {}
for x, t in T.items():
    assert np.array_equal(t[..., 1:], T['record-1'][..., 1:], equal_nan=True); e, m = left(t); v = (y[I, pick[x]] - base) * RATE
    E[x] = e.sum() / m.sum(), (W @ np.bincount(at, e, n)) / (W @ np.bincount(at, m, n)); V[x] = v.mean(), (W @ np.bincount(at, v, n)) / (W @ np.bincount(at, minlength=n))
kinds = {}
for x in T: kinds.setdefault(x.rsplit('-', 1)[0], []).append(x)
mean = lambda Q, k: (np.mean([Q[x][0] for x in kinds[k]]), np.mean([Q[x][1] for x in kinds[k]], 0))
pool = lambda Q: (lambda z: np.sum([((np.array(v) - np.mean(v)) ** 2).sum() for v in z]) / sum(len(v) - 1 for v in z))([[Q[x][0] for x in k] for k in kinds.values() if len(k) > 1])
pe, pv = pool(E), pool(V); print(f'{len(keys)} positions, {n} races. Spread between networks of a kind: error left {pe ** .5:.0f}, worth {pv ** .5:.3f}')
print(f"{'kind':22} networks   error left       worth over the record network   choices that differ from it")
for k in sorted(kinds, key=lambda k: mean(E, k)[0]):
    a, b = mean(E, k); c, e = mean(V, k); q = len(kinds[k]); print(f"{k:22} {q:4}      {a:5.0f} +/- {b.std():3.0f}   {c:+.3f} +/- {(e.var() + (pv / q if k != 'record' else 0)) ** .5:.3f}   {100 * np.mean([(pick[x] != pick['record-1']).mean() for x in kinds[k]]):.1f}%   each: {', '.join(f'{E[x][0]:.0f}' for x in kinds[k])}; {', '.join(f'{V[x][0]:+.3f}' for x in kinds[k])}")
def less(a, b, why):
    s = 1 / len(kinds[a]) + 1 / len(kinds[b]); (e, f), (g, h) = mean(E, a), mean(E, b); (u, v), (w, x) = mean(V, a), mean(V, b); se, sv = ((f - h).var() + pe * s) ** .5, ((v - x).var() + pv * s) ** .5
    print(f'{why:58} {a} less {b}: error left {e - g:+.0f} +/- {se:.0f} ({(e - g) / se:+.1f} errors), worth {u - w:+.3f} +/- {sv:.3f}')
less('five-tetris', 'normal-51800', 'A. 5.5 times the weights'); less('rowsbig-27800', 'rows-27800', 'B. 2.8 times the weights, same recipe and updates')
print('Shown, deciding nothing:'); less('five-tetris', 'normal-27800', '5.5 times, against less training'); less('rowsbig-27800', 'rows-79200', '2.8 times, about equal core-hours'); less('rows-105600', 'rows-27800', '3.8 times the training')
less('normal-51800', 'normal-27800', 'more training, normal size'); less('record', 'fitted', "the record's playouts step"); less('fitted', 'taught', "the step before, the search's opinion"); less('taught', 'normal-51800', 'taught by 5 times networks, then as much self-play')
