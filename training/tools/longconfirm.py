"""The 10,000-piece confirmation of the dial with search on blocks 136-137, by the rule fixed in PLAN.md before the first race.

usage: python3 tools/longconfirm.py RACES.csv JUDGED.csv

RACES has player,block,race,... from src/race.c or src/both.c, JUDGED has player,block,race,...,made,lost from src/dialluck.c.
It refuses anything but the full 512 races of each player, so it can't be used to peek."""
import csv, sys, numpy as np
PLAYERS = 'dial', 'confirmed at .002', 'confirmed at .01'
KEYS = [(b, r) for b in (136, 137) for r in range(256)]
def table(path):
    g = {p: {} for p in PLAYERS}
    for r in csv.DictReader(open(path)):
        k = int(r['block']), int(r['race']); assert k not in g[r['player']]; g[r['player']][k] = r
    for p in PLAYERS: assert sorted(g[p]) == KEYS, f'{p}: {len(g[p])} of {len(KEYS)} races'
    return g
def stat(x): return x.mean(), x.std(ddof=1) / len(x) ** .5
def verdict(plain, less):
    (m, s), (u, e) = plain, less
    if abs(m - u) > 2 * s: return 'UNRESOLVED: plain and less luck differ by more than 2 of the plain standard errors'
    return 'CLEAR lead for the dial' if u > 2 * e else 'CLEAR lead for the confirmed player' if u < -2 * e else 'not clear'
if __name__ == '__main__':
    races, judged = table(sys.argv[1]), table(sys.argv[2]); T, U, N = {}, {}, {}
    for p in PLAYERS:
        a, b = [races[p][k] for k in KEYS], [judged[p][k] for k in KEYS]
        assert all(x['tetrises'] == y['tetrises'] and x['points'] == y['points'] for x, y in zip(a, b))
        T[p] = np.array([float(x['tetrises']) for x in a]); U[p] = T[p] - [float(y['made']) + float(y['lost']) for y in b]
        N[p] = np.array([float(x['points']) for x in a]) / 12000   # % of the most a race can score, 1,200,000
        f = lambda v: '%.1f +/- %.1f' % stat(v)
        print(f"{p:18} Tetrises {f(T[p])}, less luck {f(U[p])}; NES {stat(N[p])[0]:.2f} +/- {stat(N[p])[1]:.2f}%; "
              f"Tetris rate {400 * T[p].sum() / sum(int(x['lines']) for x in a):.1f}%; topped out {100 * np.mean([int(x['topped']) for x in a]):.1f}%")
    for name, other in ('MAIN', PLAYERS[1]), ('SECOND', PLAYERS[2]):
        t, u, n = (stat(X[PLAYERS[0]] - X[other]) for X in (T, U, N))
        print(f'{name}: dial less {other}: Tetrises less luck {u[0]:+.1f} +/- {u[1]:.1f}, plain {t[0]:+.1f} +/- {t[1]:.1f}; NES {n[0]:+.2f} +/- {n[1]:.2f} points of max. {verdict(t, u)}')
