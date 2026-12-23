"""How much longer players live when pieces are dealt as NES Tetris deals them: factors with 95% intervals.

usage: python3 tools/nes.py results/nes-direct.csv results/nes-estimates.csv OUT.csv

The first is from tools/lifetimes.py and the second from tools/raredeaths.py, both built with FLAGS=...-DNES=n (src/board.h).
Player names end in -nes0 (even odds), -nes1 (NES) or -nes2 (with the console's uneven second roll), and estimates in
-seedN after that; the seeds are pooled. Direct factors use the exact interval for a ratio of two Poisson rates; the
estimates' use their own standard errors, which are a little narrow. The Tetris rate's own error is ignored."""
import csv, math, re, sys
def rows(p): return list(csv.DictReader(open(p)))
def tail(k, n, p): return sum(math.exp(math.lgamma(n + 1) - math.lgamma(i + 1) - math.lgamma(n - i + 1) + i * math.log(p) + (n - i) * math.log(1 - p)) for i in range(k + 1))
def share(k, n, q):                                  # p with P(X <= k) = q
    lo, hi = 1e-12, 1 - 1e-12
    for _ in range(100): mid = (lo + hi) / 2; lo, hi = (mid, hi) if tail(k, n, mid) > q else (lo, mid)
    return lo
direct = {r['player']: (float(r['pieces']), int(r['deaths']), float(r['tetrises_per_piece'])) for r in rows(sys.argv[1])}
estimate = {}
for r in rows(sys.argv[2]): estimate.setdefault(re.sub(r'-seed\d+$', '', r['player']), []).append(r)
for k, v in estimate.items():
    w = [1 / float(r['rel_se']) ** 2 for r in v]; per = [float(r['tetrises_per_piece']) for r in v if r['tetrises_per_piece']]
    estimate[k] = (math.exp(sum(a * math.log(float(r['pieces_per_life'])) for a, r in zip(w, v)) / sum(w)), 1 / math.sqrt(sum(w)), sum(per) / len(per) if per else 0)
pairs = [(f'{p}-nes0', f'{q}-nes{n}', how, same) for p, q, n, how, same in (
    ('dellacherie', 'dellacherie', 1, 'direct', ''), ('bcts', 'bcts', 1, 'direct', ''),
    ('small-t15000', 'small-t15000', 1, 'direct', 'setting'), ('small-t15000', 'small-t15000-at30000', 1, 'direct', 'rate'),
    ('small-t50000', 'small-t50000', 1, 'direct', 'setting'),
    ('small-t50000', 'small-t50000', 1, 'estimate', 'setting'), ('survive-1', 'survive-1', 1, 'estimate', ''), ('dial-v150000', 'dial-v150000', 1, 'estimate', 'setting'), ('dial-v150000', 'dial-v500000', 1, 'estimate', 'rate'),
    ('survive-1', 'survive-1', 2, 'estimate', ''), ('dial-v150000', 'dial-v150000', 2, 'estimate', 'setting'))]
out = []
for a, b, how, same in pairs:
    t = direct if how == 'direct' else estimate
    if a not in t or b not in t: continue
    if how == 'direct':
        (n, d, x), (m, e, y) = t[a], t[b]; f = (m / e) / (n / d)                                  # d of d + e deaths fall in the even games
        odds = lambda p: p / (1 - p) * m / n
        lo, hi = odds(share(d - 1, d + e, .975)), odds(share(d, d + e, .025)); even, nes = n / d, m / e
    else:
        (even, s, x), (nes, u, y) = t[a], t[b]; f = nes / even; z = 1.96 * math.hypot(s, u); lo, hi = f * math.exp(-z), f * math.exp(z)
    g = y / x if x else 0
    out.append(dict(even=a, nes=b, how=how, same=same, life_even=round(even), life_nes=round(nes), life_factor=round(f, 2), life_factor_low=round(lo, 2), life_factor_high=round(hi, 2),
        rate_even_pct=round(1000 * x, 2) if x else '', rate_nes_pct=round(1000 * y, 2) if y else '', tetrises_even=round(even * x) if g else '', tetrises_nes=round(nes * y) if g else '',
        **{f'tetrises_factor{k}': round(v * g, 2) if g else '' for k, v in (('', f), ('_low', lo), ('_high', hi))}))
with open(sys.argv[3], 'w', newline='') as f: w = csv.DictWriter(f, out[0], lineterminator='\n'); w.writeheader(); w.writerows(out)
for r in out: print(*r.values())
