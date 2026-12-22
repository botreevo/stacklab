"""Which strength makes two players win half each, from the races of tools/moderace.py (its RACES file).

usage: python3 tools/evenmatch.py RACES.csv.gz OUT.csv                       every pair, by strength
       python3 tools/evenmatch.py RACES.csv.gz OUT.csv A@RULE:B@RULE ...     these matches: who wins, and each side's game

Most Tetrises wins; if equal, whoever made the last one earlier, counted in pieces; if that's equal too, half each. Every
race of one side meets every race of the other. Between the strengths played, the chance is read off a straight line.
harder is the strength for the stronger player against ordinary pieces, kinder the one for the weaker player, both is the
same s one way for one and the other way for the other. >0.99 means the strongest setting isn't enough.

With BUDGETS=1 in the environment it reads the races on a budget (rules bB, judge `race`) and the settings are budgets: harder
is what the stronger player gets, below 0, and so on, with the straight lines on the scale of log(1 + |budget|)."""
import bisect, collections, csv, gzip, itertools, math, os, sys
from pathlib import Path
got = collections.defaultdict(list); budgets = bool(os.environ.get('BUDGETS'))
for r in csv.DictReader(gzip.open(sys.argv[1], 'rt')):
    if r['judge'] == ('race' if budgets else 'survival'): got[r['player'], r['rule']].append((1000 * int(r['tetrises']) - int(r['last_tetris']), int(r['tetrises']), int(r['pieces']), int(r['topped_out'])))
c = {k: sorted(x[0] for x in v) for k, v in got.items()}
def wins(a, b, error=0):
    x = [(bisect.bisect_left(b, v) + bisect.bisect_right(b, v)) / 2 / len(b) for v in a]; m = sum(x) / len(x)
    if not error: return m
    y = [(bisect.bisect_left(a, v) + bisect.bisect_right(a, v)) / 2 / len(a) for v in b]; n = sum(y) / len(y)
    return m, math.sqrt(sum((v - m) ** 2 for v in x) / len(x) ** 2 + sum((v - n) ** 2 for v in y) / len(y) ** 2)
def write(out):
    with Path(sys.argv[2]).open('w', newline='') as f: w = csv.DictWriter(f, out[0].keys(), lineterminator='\n'); w.writeheader(); w.writerows(out)
    for r in out: print(*r.values())
if len(sys.argv) > 3:
    out = []
    for match in sys.argv[3:]:
        a, b = (tuple(s.split('@')) for s in match.split(':')); m, e = wins(c[a], c[b], 1); row = dict(stronger=a[0], rule=a[1], weaker=b[0], weaker_rule=b[1], stronger_wins=f'{m:.3f}', se=f'{e:.3f}')
        for side, k in (('stronger', a), ('weaker', b)):
            g = got[k]; row.update({f'{side}_tetrises': f'{sum(x[1] for x in g) / len(g):.2f}', f'{side}_topped_pct': f'{100 * sum(x[3] for x in g) / len(g):.0f}', f'{side}_pieces': f'{sum(x[2] for x in g) / len(g):.0f}'})
        out.append({**row, 'races_a_side': len(got[a])})
    write(out); sys.exit()
scale = lambda b: -math.copysign(math.log1p(abs(b)), b) if b else 0. # as a strength: kind below 0
name = {scale(float(r[1:])): r for _, r in c if r[0] == 'b'} if budgets else {float(r): r for _, r in c if r[0] not in 'xb'}
S = sorted(name); at = lambda p, s: c[p, name[s]]
show = lambda s: f'{math.expm1(s) if budgets else s:.2f}'
order = sorted({p for p, _ in c}, key=lambda p: -sum(x[1] for x in got[p, name[0.]]) / len(got[p, name[0.]]))
def even(f): # f falls through .5 as s rises
    p = None
    for s in (s for s in S if s >= 0):
        w = f(s)
        if w <= .5: return show(s if p is None else p[0] + (s - p[0]) * (p[1] - .5) / (p[1] - w))
        p = s, w
    return '>' + show(S[-1])
write([dict(stronger=a, weaker=b, wins_at_ordinary=f'{wins(at(a, 0.), at(b, 0.)):.3f}', harder=even(lambda s: wins(at(a, s), at(b, 0.))), kinder=even(lambda s: wins(at(a, 0.), at(b, -s))), both=even(lambda s: wins(at(a, s), at(b, -s))), wins_at_kindest=f'{wins(at(a, 0.), at(b, S[0])):.3f}') for a, b in itertools.combinations(order, 2)])
