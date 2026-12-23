"""The 10,000-piece confirmation of the larger dial on blocks 132-135, by the rule fixed in PLAN.md before the first race.

usage: python3 tools/largerconfirm.py RACES.csv JUDGED.csv

RACES has player,block,race,... from src/race.c or src/both.c, with the NES score as nes. JUDGED has player,block,race,...,made,lost from
src/dialluck.c. It refuses anything but the full 1,024 races of each player, so it can't be used to peek."""
import csv, sys, numpy as np
PLAYERS = 'larger', 'record'
KEYS = [(b, r) for b in range(132, 136) for r in range(256)]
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
    return 'CLEAR lead for the larger dial' if u > 2 * e else 'CLEAR lead for the record player' if u < -2 * e else 'not clear'
if __name__ == '__main__':
    races, judged = table(sys.argv[1]), table(sys.argv[2]); T, U, N = {}, {}, {}
    for p in PLAYERS:
        a, b = [races[p][k] for k in KEYS], [judged[p][k] for k in KEYS]
        assert all(x['tetrises'] == y['tetrises'] for x, y in zip(a, b))
        T[p] = np.array([float(x['tetrises']) for x in a]); U[p] = T[p] - [float(y['made']) + float(y['lost']) for y in b]
        N[p] = np.array([float(x['nes']) for x in a]) / 12000   # % of the most a race can score, 1,200,000
        f = lambda v: '%.1f +/- %.1f' % stat(v)
        print(f"{p:7} Tetrises {f(T[p])}, less luck {f(U[p])}; NES {stat(N[p])[0]:.2f} +/- {stat(N[p])[1]:.2f}%; "
              f"Tetris rate {400 * T[p].sum() / sum(int(x['lines']) for x in a):.1f}%; topped out {100 * np.mean([int(x['topped']) for x in a]):.1f}%")
    t, u, n = (stat(X['larger'] - X['record']) for X in (T, U, N))
    print(f'larger less record: Tetrises less luck {u[0]:+.1f} +/- {u[1]:.1f}, plain {t[0]:+.1f} +/- {t[1]:.1f}; NES {n[0]:+.2f} +/- {n[1]:.2f} points of max. {verdict(t, u)}')
