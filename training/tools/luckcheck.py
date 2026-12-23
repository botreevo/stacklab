"""Do races dealt at luck z look like even-odds races that happened to be that lucky?

usage: python3 tools/luckcheck.py OUT.csv TABLE.csv LENGTH EVEN.csv Z=RACES.csv[:TRACE] ...

TABLE is the player's even-odds races by length and Tetrises (src/forecast.h). EVEN has other even-odds races of that length, lines
length,tetrises,topped,... from src/forecast.c. RACES and TRACE are from src/moderace.c, dealt by judgeluck.c. u is a race's rarity
on the bell curve, ties split at random. `expected` is EVEN reweighted by exp(z u), which is what dealing should give: u with a mean of z and a
spread of 1."""
import csv, math, random, sys
from statistics import NormalDist
random.seed(1); nd = NormalDist(); out, table, length = sys.argv[1], sys.argv[2], int(sys.argv[3])
n = [0.01] * 35
for l in open(table):
    a, t, c = l.split(',')
    if int(a) == length: n[int(t)] += float(c)
N = sum(n); below = [sum(n[:k]) / N for k in range(35)]
def u(t): return nd.inv_cdf(min(1 - 1e-9, max(1e-9, below[t] + random.random() * n[t] / N)))
even = [(int(x[1]), int(x[2])) for x in (l.strip().split(',') for l in open(sys.argv[4])) if int(x[0]) == length]; even = [(t, d, u(t)) for t, d in even]
def summary(v, w): # v: (tetrises, topped, u)
    W = sum(w); mean = [sum(a * x[i] for a, x in zip(w, v)) / W for i in range(3)]; m = lambda i: mean[i]; sd = lambda i: math.sqrt(sum(a * (x[i] - mean[i]) ** 2 for a, x in zip(w, v)) / W); eff = W * W / sum(a * a for a in w)
    q = sorted(zip((x[0] for x in v), w)); cut = {}; c = 0
    for t, a in q:
        c += a
        for p in (.1, .5, .9):
            if p not in cut and c >= p * W: cut[p] = t
    return dict(races=len(v), luck_mean=f'{m(2):.3f}', luck_mean_se=f'{sd(2) / math.sqrt(eff):.3f}', luck_spread=f'{sd(2):.3f}', tetrises=f'{m(0):.2f}', tetrises_se=f'{sd(0) / math.sqrt(eff):.2f}', tetrises_spread=f'{sd(0):.2f}', tetrises_10=cut[.1], tetrises_50=cut[.5], tetrises_90=cut[.9], topped_pct=f'{100 * m(1):.1f}', topped_se=f'{100 * sd(1) / math.sqrt(eff):.1f}')
rows = [dict(z=0, kind='even odds', **summary(even, [1] * len(even)))]
for a in sys.argv[5:]:
    z, f = a.split('='); f, _, trace = f.partition(':'); v = [(int(x[1]), int(x[4])) for x in (l.split(',') for l in open(f))]; v = [(t, d, u(t)) for t, d in v]
    rows.append(dict(z=z, kind='expected', **summary(even, [math.exp(float(z) * x[2]) for x in even]))); r = dict(z=z, kind='dealt', **summary(v, [1] * len(v)))
    if trace:
        low = []; high = []; far = 0; k = 0
        for l in open(trace):
            p = [float(x) for x in l.split(',')[3:]]; low.append(min(p)); high.append(max(p)); far += sum(x * math.log(7 * x) for x in p if x > 0); k += 1
        low.sort(); high.sort(); r.update(rarest_pct=f'{100 * low[0]:.2g}', rarest_1_in_100=f'{100 * low[k // 100]:.2f}', rarest_typical=f'{100 * low[k // 2]:.1f}', commonest_typical=f'{100 * high[k // 2]:.1f}', commonest_1_in_100=f'{100 * high[-k // 100]:.1f}', commonest_pct=f'{100 * high[-1]:.1f}', nats_a_piece=f'{far / k:.4f}')
    rows.append(r)
keys = list(dict.fromkeys(k for r in rows for k in r))
with open(out, 'w', newline='') as f: w = csv.DictWriter(f, keys, lineterminator='\n'); w.writeheader(); w.writerows(rows)
for r in rows: print(' '.join(f'{k}={x}' for k, x in r.items()))
