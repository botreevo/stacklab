"""How the seven pieces' worths are spread: is one piece to be avoided, is one wanted, or neither? From src/moderace.c's WORTHS lines.

usage: python3 tools/worths.py OUT.csv NAME=FILE ...

Each board's worths are put on a scale from 0, the worst piece, to 1, the best. Avoid: the second worst is at .5 or more, so
the worst stands alone. Wanted: the second best is at .5 or less. Both can't hold. Boards are also counted by how
much is at stake, best less worst, since on many boards the piece hardly matters. gain and loss are what a budget of +B
or -B is worth on the average board, in points, under the rarer-pieces rule: the budget's effect on the next piece alone."""
import csv, math, sys
def spend(v, B):
    lo, hi = min(v), max(v)
    if hi <= lo: return sum(v) / 7
    if B < 0: return -spend([-x for x in v], -B)
    level = sum(v) / 7
    for _ in range(100):
        c = 0; s = 0; n = 0; used = set()
        for i in sorted((i for i in range(7) if v[i] < level), key=lambda i: v[i]):
            r = math.sqrt(level - v[i]); c1 = (B + n + 1) / (s + r)
            if c1 * r <= 1: break
            used.add(i); s += r; n += 1; c = c1
        w = [1 / (c * math.sqrt(level - v[i])) if i in used else 1 for i in range(7)]; new = sum(a * b for a, b in zip(w, v)) / sum(w)
        if abs(new - level) < 1e-9 * (hi - lo): break
        level = new
    return level
out = []
for a in sys.argv[2:]:
    name, f = a.split('=', 1); rows = [[float(x) for x in l.split(',')[2:]] for l in open(f)]; N = len(rows); stake = 0; kinds = dict(avoid=[0, 0], wanted=[0, 0], neither=[0, 0]); g = {B: 0 for B in (1, -1, 3, -3, 10, -10, 30, -30)}
    avoided = [0] * 7; sought = [0] * 7
    for v in rows:
        s = sorted(v); r = s[6] - s[0]; k = 'neither'
        if r > 0:
            if (s[1] - s[0]) / r >= .5: k = 'avoid'; avoided[v.index(s[0])] += 1
            elif (s[5] - s[0]) / r <= .5: k = 'wanted'; sought[v.index(s[6])] += 1
        kinds[k][0] += 1; kinds[k][1] += r; stake += r; m = sum(v) / 7
        for B in g: g[B] += spend(v, B) - m
    out.append(dict(player=name, boards=N, stake=f'{stake / N:.0f}', **{f'{k}_pct': f'{100 * x[0] / N:.1f}' for k, x in kinds.items()}, **{f'{k}_pct_of_stake': f'{100 * x[1] / stake:.1f}' for k, x in kinds.items()},
        **{f'at{B:+d}': f'{x / N:.0f}' for B, x in g.items()}, avoided='/'.join(f'{p}{n}' for p, n in zip('IOJLSZT', avoided)), wanted='/'.join(f'{p}{n}' for p, n in zip('IOJLSZT', sought))))
with open(sys.argv[1], 'w', newline='') as f: w = csv.DictWriter(f, out[0].keys(), lineterminator='\n'); w.writeheader(); w.writerows(out)
for r in out: print(*(f'{k}={v}' for k, v in r.items()))
