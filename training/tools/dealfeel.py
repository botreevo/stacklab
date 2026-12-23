"""How do two ways of changing the pieces feel? The odds and the pieces of whole races, from src/moderace.c's TRACE.

usage: python3 tools/dealfeel.py OUT.csv LENGTH NAME=RACES.csv:TRACE ...

moved: deals where some piece is at least 1.5 times as likely as usual or under two thirds of it. strong: 3 times, or under a third.
drought: the longest wait for an I in a race. repeats: the longest run of one piece. help is measured in nats, how far the odds are from
even; `top tenth` is the share of a race's help in its most helped tenth of deals, 10% if it's steady. thirds: the average help a
deal in the first, middle and last third of the race's full length. last 20: the same in the last 20 deals before topping out."""
import csv, math, sys
out, L, rows = sys.argv[1], int(sys.argv[2]), []
mean = lambda v: sum(v) / len(v) if v else float('nan')
def at(v, p): v = sorted(v); return v[min(len(v) - 1, int(p * len(v)))]
for a in sys.argv[3:]:
    name, f = a.split('=', 1); f, t = f.split(':'); R = {int(x[0]): (int(x[1]), int(x[3]), int(x[4])) for x in (l.split(',') for l in open(f))}; G = {}
    for l in open(t): x = l.split(','); p = [float(y) for y in x[3:]]; G.setdefault(int(x[0]), []).append((int(x[2]), min(p), max(p), sum(q * math.log(7 * q) for q in p if q > 0)))
    moved = strong = n = 0; dry = []; rep = []; top = []; third = [[0, 0] for _ in range(3)]; last = []; low = []; count = [0] * 7
    for g, d in G.items():
        run = best = wait = longest = 0; prev = -1
        for i, (q, lo, hi, h) in enumerate(d):
            n += 1; count[q] += 1; low.append(lo); moved += hi >= 1.5 / 7 or lo < 2 / 21; strong += hi >= 3 / 7 or lo < 1 / 21
            run = run + 1 if q == prev else 1; prev = q; best = max(best, run); wait = 0 if q == 0 else wait + 1; longest = max(longest, wait); c = third[3 * i // L]; c[0] += h; c[1] += 1
        rep.append(best); dry.append(longest); h = sorted((x[3] for x in d), reverse=True); s = sum(h)
        if s > 1e-9 and len(h) >= 20: top.append(sum(h[:len(h) // 10]) / s * len(h) / (len(h) // 10) / 10)
        if R[g][2]: last += [x[3] for x in d[-20:]]
    T = [r[0] for r in R.values()]; m = mean(T); low.sort()
    rows.append(dict(dealt=name, races=len(T), tetrises=f'{m:.2f}', se=f'{math.sqrt(mean([(x - m) ** 2 for x in T]) / len(T)):.2f}', t10=at(T, .1), t50=at(T, .5), t90=at(T, .9), topped_pct=f'{100 * mean([r[2] for r in R.values()]):.1f}', pieces=f'{mean([r[1] for r in R.values()]):.0f}',
        moved_pct=f'{100 * moved / n:.1f}', strong_pct=f'{100 * strong / n:.2f}', rarest_pct=f'{100 * low[0]:.2g}', rarest_1_in_100=f'{100 * low[n // 100]:.1f}', drought_mean=f'{mean(dry):.1f}', drought_1_in_10=at(dry, .9), repeats_mean=f'{mean(rep):.2f}', repeats_1_in_10=at(rep, .9), i_pct=f'{100 * count[0] / n:.1f}', sz_pct=f'{100 * (count[4] + count[5]) / n:.1f}',
        nats_a_deal=f'{sum(c[0] for c in third) / n:.4f}', top_tenth_pct=f'{100 * mean(top):.0f}', first_third=f'{third[0][0] / max(1, third[0][1]):.4f}', middle_third=f'{third[1][0] / max(1, third[1][1]):.4f}', last_third=f'{third[2][0] / max(1, third[2][1]):.4f}', last_20=f'{mean(last):.4f}'))
with open(out, 'w', newline='') as f: w = csv.DictWriter(f, list(rows[0]), lineterminator='\n'); w.writeheader(); w.writerows(rows)
for r in rows: print('\n'.join(f'  {k}: {v}' for k, v in r.items()).replace('  dealt: ', '', 1))
