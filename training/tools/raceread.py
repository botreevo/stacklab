"""The fresh race tests side by side: python3 tools/raceread.py FOLDER, with games as results/races/fresh.sh leaves them.
Pieces: restarts, a top-out starts the race over; priced, it costs one more race too (at least 150 pieces). On careless boards the race started over is the player's own from an empty board. Finished: pieces in the races that finished, which differ from player to player."""
import csv, os, sys
import numpy as np
D = sys.argv[1]
def load(f): return {int(r[0]): (int(r[1]), int(r[2])) for r in csv.reader(open(f'{D}/{f}.csv'))}
def games(who, what):
    if who != 'two': return load(f'{who}-{what}')
    a, b = load(f'two-{what}-a'), load(f'two-{what}-b'); left = iter(sorted(b)); return {k: (b[j][0], t + b[j][1]) if ok and (j := next(left)) is not None else (0, t) for k, (ok, t) in sorted(a.items())}
def score(g, R, extra):
    p, t = np.array([g[k] for k in sorted(g)]).T; V = R or t.sum() / p.sum(); v = t + (1 - p) * (V + extra * max(150, V)); return v.mean(), (v - v.mean()) / (1 if R else p.mean())
def err(v): return v.std(ddof=1) / np.sqrt(len(v))
own = {}; out = [['races', 'boards', 'player', 'games', 'topped_out_pct', 'error', 'restarts', 'error', 'priced', 'error', 'finished', 'first_less_this_restarts', 'error', 'first_less_this_priced', 'error']]
def table(title, board, what, players, keep=None, span=None):
    first = None
    for who in players:
        g = games(who, what); full = g
        if board == 'empty': own[who, span] = sum(x[1] for x in g.values()) / sum(x[0] for x in g.values()); R = 0
        else: R = own[who, span]
        if keep: g = {k: v for k, v in g.items() if keep(k)}
        p = np.array([v[0] for v in g.values()]); t = np.array([v[1] for v in g.values()]); s = [score(g, R, e) for e in (0, 1)]
        row = [title, board, who, len(g), f'{100 * (1 - p.mean()):.2f}', f'{100 * err(p):.2f}'] + [x for m, d in s for x in (f'{m:.1f}', f'{err(d):.1f}')] + [f'{t[p == 1].mean():.1f}']
        if first: row += [x for (m, d), (l, e) in zip(first, s) for x in (f'{m - l:+.2f}', f'{err(d - e):.2f}')]
        else: first = s
        out.append(row)
if __name__ == '__main__':
    many = ['pick', 'two', 'dial', 'rule']
    table('10', 'empty', '10', ['pick', 'today'], span=10); table('30', 'empty', '30', many, span=30); table('100', 'empty', '100', many, span=100)
    for k in range(1, 11): table(f'{k} to go', 'careless', 'm10', ['pick', 'today'], lambda g, k=k: g % 10 == k - 1, 10)
    table('1 to 10 to go', 'careless', 'm10', ['pick', 'today'], span=10); table('30', 'careless', 'm30', many, span=30); table('11 to 100 to go', 'careless', 'm11', many, span=100); table('100', 'careless', 'm100', many, span=100)
    csv.writer(sys.stdout, lineterminator='\n').writerows(out)
