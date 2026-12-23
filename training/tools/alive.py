"""Is a network's survival output right for the play it's used in? Chances from src/alive.c beside what the races did.

usage: python3 tools/alive.py PLAN PIECES ALIVE.csv[,...] RACES.csv[,...]

Boards are grouped by the chance of dying within PLAN pieces that the network gives. Errors leave out one race at a time."""
import csv, sys
plan, pieces = int(sys.argv[1]), int(sys.argv[2])
read = lambda names: [r for n in names.split(',') for r in csv.DictReader(open(n))]
end = {(r['block'], r['race']): pieces - int(r['pieces']) if r['topped'] != '0' else -1 for r in read(sys.argv[4])} # pieces left at the death
boards = read(sys.argv[3]); x = sorted(float(b['dies']) for b in boards)
edges = [0] + [x[int(len(x) * q)] for q in (.2, .4, .6, .8, .9, .95, .99)] + [9]; total = sum(float(b['dies']) for b in boards)
for kind, cuts, of in ('chance given', edges, lambda b: float(b['dies'])), ('height', [0, 6, 8, 10, 12, 14, 21], lambda b: int(b['height'])), ('all', [0, 2], lambda b: 1):
    print(f'{kind:>19} {"boards":>8} {"given %":>9} {"died %":>8} {"ratio":>7} {"+/-":>6} {"share of given deaths":>22}')
    for lo, hi in zip(cuts, cuts[1:]):
        g = {}
        for b in boards:
            if lo <= of(b) < hi:
                k = b['block'], b['race']; s = g.setdefault(k, [0, 0., 0]); s[0] += 1; s[1] += float(b['dies']); s[2] += end[k] > int(b['left']) - plan
        n, p, d = (sum(s[i] for s in g.values()) for i in range(3))
        if not n: continue
        r = d / p; e = (sum((s[2] - r * s[1]) ** 2 for s in g.values()) * len(g) / max(1, len(g) - 1)) ** .5 / p
        print(f'{lo:>9.4g}-{hi:<9.4g} {n:8} {100*p/n:9.3f} {100*d/n:8.3f} {r:7.2f} {e:6.2f} {100*p/total:21.1f}%')
# How well it ranks boards: the chance that a board that died within the plan is given more risk than one that lived, by race.
dead = [float(b['dies']) for b in boards if end[b['block'], b['race']] > int(b['left']) - plan]
import bisect
dead.sort(); print('ranks a doomed board above a safe one:', round(sum(bisect.bisect_left(x, v) + .5 * (bisect.bisect_right(x, v) - bisect.bisect_left(x, v)) for v in dead) / len(dead) / len(x), 3) if dead else '-', f'({len(dead)} doomed boards)')
