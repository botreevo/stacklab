"""Pieces to finish the race to ten Tetrises, when a top-out means starting all over, from src/totens.c's games.
usage: python3 tools/totens.py A.csv [B.csv ...]   each against the first, on the games both have.
Pieces to a finish = pieces a try / share of tries finished.
RESTART=n, for games that start on given boards: a top-out adds n pieces, those of a whole race from an empty board, in place of the same board again. With ODD=1's lines, also
how many tries had a landing that topped out although another didn't."""
import csv, math, os, sys
def load(f): return {int(r[0]): (int(r[1]), int(r[2]), int(r[4]), int(r[5]), int(r[7]) if len(r) > 7 else 0) for r in csv.reader(open(f))}
restart = float(os.environ.get('RESTART', 0))
def stat(v): m = sum(v) / len(v); return m, math.sqrt(sum((x - m) ** 2 for x in v) / (len(v) - 1) / len(v))
def score(g):
    n = len(g)
    if restart: v = {k: x[1] + (1 - x[0]) * restart for k, x in g.items()}; m = sum(v.values()) / n; return m, {k: x - m for k, x in v.items()}, sum(x[0] for x in g.values()) / n
    p = sum(x[0] for x in g.values()) / n; m = sum(x[1] for x in g.values()) / n / p
    return m, {k: (x[1] - m * x[0]) / p for k, x in g.items()}, p
first = None
print('player,tries,topped_out_pct,pieces_when_finished,pieces_to_a_finish,error,less_the_first,error,lines_otherwise,cells_left' + (',topped_out_by_choice' if restart else ''))
for f in sys.argv[1:]:
    g = load(f)
    if first: both = first.keys() & g.keys()
    m, infl, p = score(g); done = [x for x in g.values() if x[0]]; line = [os.path.basename(f)[:-4], len(g), f'{100 * (1 - p):.2f}', f'{stat([x[1] for x in done])[0]:.2f}', f'{m:.2f}', f'{stat(list(infl.values()))[1]:.2f}']
    if first:
        a, b = score({k: first[k] for k in both}), score({k: g[k] for k in both}); d = [b[1][k] - a[1][k] for k in both]; line += [f'{b[0] - a[0]:+.2f}', f'{stat(d)[1]:.2f}']
    else: line += ['', '']; first = g
    print(','.join(map(str, line + [f'{stat([x[2] for x in done])[0]:.1f}', f'{stat([x[3] for x in done])[0]:.1f}'] + ([sum(x[4] > 0 for x in g.values())] if restart else []))))
