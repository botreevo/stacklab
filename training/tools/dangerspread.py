"""After the fact: what could a perfect learner have saved, given how noisy tools/dangerroom.py's playouts are?

usage: python3 tools/dangerspread.py WORK LIVES.csv...    needs PRICE, as dangerroom.py read does. DRAWS (100) starts drawn again

First, careful choosing: switch only to a rival clearly better on seven batches, scored on the eighth. Then an estimate: fit, for
each stage, how rivals' true savings are spread (a share of the move's chance of dying), with the noise between batches taken out,
and add up the best each move is likely to hold. Last, a check on made-up rivals whose true savings are known."""
import collections, contextlib, io, math, os, statistics as st, sys
import numpy as np
from dangerroom import chance, read
with contextlib.redirect_stdout(io.StringIO()): moves, die, total, price = read(sys.argv[1], os.devnull, sys.argv[2:])
rivals = lambda m: range(1, len(m['plays']))
def gain(m, j, batches=range(8)): return [(m['plays'][j][b][0] - m['plays'][0][b][0]) / price for b in batches]
def show(name, f):
    parts = [m['weight'] * f(m) / die[m['stage']] for m in moves]; g, e, _, _, lo, hi = total(parts); big = sorted((x * x for x in parts), reverse=True)
    print(f'{name}: G {g:.3f} +- {e:.3f}, e^G {math.exp(g):.2f} ({math.exp(lo):.2f} to {math.exp(hi):.2f}), moves switched {sum(x != 0 for x in parts)}, ten largest {100 * sum(big[:10]) / sum(big):.0f}% of variance')
def careful(z):
    def f(m):
        t = 0
        for h in range(8):
            best, who = 0, None
            for j in rivals(m):
                x = gain(m, j, [b for b in range(8) if b != h]); a = st.mean(x)
                if a > z * st.stdev(x) / 7 ** .5 and a > best: best, who = a, j
            if who: t += gain(m, who, [h])[0] / 8
        return t
    return f
show('best on all 384, scored on the same (flatters)', lambda m: max([0] + [st.mean(gain(m, j)) for j in rivals(m)]))
for z in range(5): show(f'chosen on 336 if {z} errors clear, scored on the other 48', careful(z))
w = [st.mean(x) / max(1e-30, st.stdev(x) / 8 ** .5) for m in moves for j in rivals(m) for x in [gain(m, j)]]
print(len(w), 'rivals: better by 2 errors', sum(x > 2 for x in w), 'by 3', sum(x > 3 for x in w), '| worse by 2', sum(x < -2 for x in w), 'by 3', sum(x < -3 for x in w))
rng = np.random.default_rng(1); grid = np.concatenate([-np.geomspace(60, .01, 60), [0], np.linspace(.01, 1.2, 60)])
def likely(m, j):  # of each true saving, as a share of the move's forecast chance: Student's t, 7 degrees
    x = np.array(gain(m, j)) / chance(m['v']); e = max(1e-3, x.std(ddof=1) / 8 ** .5); return (1 + ((x.mean() - grid) / e) ** 2 / 7) ** -4 / e
def best(moves):
    g = 0
    for k in range(4):
        here = [(m, [likely(m, j) for j in rivals(m)]) for m in moves if m['stage'] == k and len(m['plays']) > 1]; L = np.array([l for _, x in here for l in x]); p = np.ones(len(grid)) / len(grid)
        for _ in range(3000): q = L * p; q /= q.sum(1, keepdims=True); p = q.mean(0)
        for m, x in here:
            top = np.zeros(400)
            for l in x: top = np.maximum(top, rng.choice(grid, 400, p=l * p / (l * p).sum()))
            g += m['weight'] * chance(m['v']) * top.mean() / die[k]
    return g
def made_up(share, size):  # as measured, better rivals set level, then a share given a known saving, with noise drawn from the batches
    out, true = [], 0
    for m in moves:
        n = dict(m); out.append(n)
        if len(m['plays']) < 2: continue
        own, top = m['plays'][0], 0; n['plays'] = [own]
        for j in rivals(m):
            x = gain(m, j); a = np.mean(x); t = min(a, 0)
            if rng.random() < share: t = top = size * chance(m['v'])
            b = rng.integers(0, 8, 8); n['plays'].append({h: (own[h][0] + price * (t + (x[b[h]] - a) * (8 / 7) ** .5), 0) for h in range(8)})
        true += m['weight'] * top / die[m['stage']]
    return out, true
g = best(moves); by = [collections.defaultdict(list) for _ in range(4)]
for m in moves: by[m['stage']][m['start']].append(m)
draws = []
for _ in range(int(os.environ.get('DRAWS', 100))):
    draws.append(best([m for b in by for ks in [list(b)] for i in rng.integers(0, len(ks), len(ks)) for m in b[ks[i]]]))
draws.sort(); n = len(draws); print(f'perfect learner, estimated: G {g:.3f}, e^G {math.exp(g):.2f}; starts drawn again {n} times: middle {math.exp(draws[n // 2]):.2f}, 95% {math.exp(draws[int(.025 * n)]):.2f} to {math.exp(draws[int(.975 * n) - 1]):.2f}')
for share, size in ((0, 0), (.02, .3), (.05, .3), (.1, .1), (.2, .05)):
    for _ in range(2): f, t = made_up(share, size); print(f'made up, {100 * share:.0f}% of rivals save {100 * size:.0f}%: true G {t:.3f}, estimate {best(f):.3f}')
