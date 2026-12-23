"""Endless lives dealt at luck z for every rolling 340 pieces (src/luckylive.c), against what was asked.

usage: python3 tools/luckylive.py OUT.csv LIFE DIR        DIR has Z_SIGMA_PART.csv, with 0_SIGMA_PART.csv the even odds
LIFE is the player's usual pieces a life, from elsewhere. A stretch's rarity u is its place among the even-odds stretches by Tetrises plus the
value its board gained, a death at the bottom (ties at random). u should be z on average with a spread of 1, and lives k times as short."""
import bisect, csv, glob, math, os, random, statistics, sys
from statistics import NormalDist
random.seed(1); nd = NormalDist(); out, life, d = sys.argv[1], float(sys.argv[2]), sys.argv[3]; runs = {}
for f in glob.glob(d + '/*.csv') + glob.glob(d + '/.*.csv'):
    z, sigma, part = os.path.basename(f)[:-4].split('_'); r = runs.setdefault((float(z), sigma), []); r += [[float(x) for x in l.split(',')] for l in open(f)]
even = [w for (z, _), r in runs.items() if z == 0 for w in r]; score = lambda w: (0, random.random()) if w[5] else (1, w[2] + w[3]); order = sorted(map(score, even)); n = len(order)
def u(w): return nd.inv_cdf((bisect.bisect(order, score(w)) + random.random()) / (n + 1))
def limits(k): # 95% on a count, by bisection on the Poisson chances
    def cdf(j, m): return sum(math.exp(i * math.log(m) - m - math.lgamma(i + 1)) for i in range(j + 1))
    def solve(f, a, b):
        for _ in range(60):
            m = (a + b) / 2; a, b = (m, b) if f(m) else (a, m)
        return a
    return (solve(lambda m: 1 - cdf(k - 1, m) < .025, 1e-9, k + 1) if k else 0, solve(lambda m: cdf(k, m) > .025, k + 1e-9, k + 10 * math.sqrt(k + 1) + 10))
rows = []; p = 1 - math.exp(-340 / life)
for (z, sigma), r in sorted(runs.items()):
    pieces = sum(w[1] for w in r); deaths = sum(w[5] for w in r); lo, hi = limits(int(deaths)); full = [w for w in r if w[1] == 340 or w[5]]; us = [u(w) for w in full]; m = sum(us) / len(us); sd = math.sqrt(sum((x - m) ** 2 for x in us) / len(us)); alive = [w for w in r if not w[5]]
    k = nd.cdf(nd.inv_cdf(p) - z) / p; own = sum(w[4] for w in alive) / len(alive); lows = sorted(w[6] for w in r)
    rows.append(dict(z=z, sigma=sigma, pieces=int(pieces), deaths=int(deaths), pieces_a_life=round(pieces / deaths) if deaths else '', life_lo=round(pieces / hi), life_hi=round(pieces / lo) if lo else '', expected_life=round(life / k), stretches=len(full), luck_mean=f'{m:.3f}', luck_mean_se=f'{sd / math.sqrt(len(us)):.3f}', luck_spread=f'{sd:.3f}', tetris_rate_pct=f'{1000 * sum(w[2] for w in r) / pieces:.2f}', tetrises_a_life=round(sum(w[2] for w in r) / deaths) if deaths else '', tetrises_in_340=f'{sum(w[2] for w in alive) / len(alive):.3f}', rarest_pct=f'{100 * lows[0]:.2g}', rarest_typical_stretch=f'{100 * lows[len(lows) // 2]:.1f}', commonest_pct=f'{100 * max(w[7] for w in r):.1f}', nats_a_piece=f'{sum(w[8] for w in r) / pieces:.5f}', spread_of_340=f"{statistics.pstdev(w[2] + w[3] for w in alive):.3f}"))
with open(out, 'w', newline='') as f: w = csv.DictWriter(f, list(rows[0]), lineterminator='\n'); w.writeheader(); w.writerows(rows)
for r in rows: print(' '.join(f'{k}={x}' for k, x in r.items()))
