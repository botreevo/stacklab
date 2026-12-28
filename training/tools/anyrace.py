"""Races to any number of Tetrises: pieces to a finish by two counts, from src/anyrace.c's or totens.c's games.
usage: python3 tools/anyrace.py A.csv [B.csv ...]    each against the first, on the games both have.
restarts: a top-out starts the race over, and nothing more. priced: it costs one more race too (at least 150 pieces), as the networks are trained. RESTART=n is for games from given boards, where a
top-out adds n pieces, a whole race from an empty board. Errors by games."""
import csv, math, os, sys
def load(f): return {int(r[0]): (int(r[1]), int(r[2])) for r in csv.reader(open(f))}
R = float(os.environ.get('RESTART', 0))
def score(g):
    n = len(g); p = sum(x[0] for x in g.values()) / n; t = sum(x[1] for x in g.values()) / n; V = R or t / p; out = []
    for extra in (0, max(150, V)):  # around V fixed, a game adds its pieces and what its top-out costs; from empty boards V moves with them, by 1 / p
        v = {k: x[1] + (1 - x[0]) * (V + extra) for k, x in g.items()}; m = sum(v.values()) / n; out.append((m, {k: (x - m) / (1 if R else p) for k, x in v.items()}))
    return p, out
def se(v): m = sum(v) / len(v); return math.sqrt(sum((x - m) ** 2 for x in v) / (len(v) - 1) / len(v))
if __name__ == '__main__':
    first = None; print('player,races,topped_out_pct,restarts,error,priced,error,restarts_less_first,error,priced_less_first,error')
    for f in sys.argv[1:]:
        g = load(f); p, s = score(g); line = [os.path.basename(f)[:-4], len(g), f'{100 * (1 - p):.2f}'] + [x for m, d in s for x in (f'{m:.2f}', f'{se(d.values()):.2f}')]
        if first:
            k = first.keys() & g.keys(); a, b = score({i: first[i] for i in k})[1], score({i: g[i] for i in k})[1]
            for (m, d), (l, e) in zip(a, b): line += [f'{l - m:+.2f}', f'{se([e[i] - d[i] for i in k]):.2f}']
        else: first = g
        print(','.join(map(str, line)))
