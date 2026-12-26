"""Where one perfect-ten network gains on another with search (PLAN.md): python3 tools/tenwhere.py OUT FIRST GAMES BASE=NAME,NAME... GROUP=NAME,NAME...   from tools/tentime.sh's files, no new games
what=alive: % of games in which ten is still possible with `at` to come, and each group's lead over BASE, game by game.
what=tens: perfect tens in % of all games, from the games whose own claim fell at its lowest (90 to 20 to come) to between `at` and `to` times that network's average claim at that point; and the lead.
what=truth: the final chance less the luck from there, over what the network claimed, on boards it claims between `at` and `to` times its average. One standard error beside each."""
import csv, sys, numpy as np
O, first, M = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]); G = {g.split('=')[0]: g.split('=')[1].split(',') for g in sys.argv[4:]}; base = next(iter(G))
def load(n):
    V, L, C, g = np.zeros((M, 101), 'f4'), np.zeros((M, 101), 'f4'), np.zeros(M), 0
    for f in range(first, first + M, 250):
        p = f'{O}/{n}-{f}'; t = np.fromfile(p + '.trace', '<f4').reshape(-1, 4); a = 0
        for r, z in zip(csv.DictReader(open(p + '.csv')), np.flatnonzero(t[:, 0] == 0)):
            m = t[a:z]; a = z + 1; h = m[:, 0].astype(int); V[g, h] = m[:, 1]; L[g, h] = m[:, 2]; C[g] = float(r['chance']); g += 1
    V *= 1225; L *= 1225; m = V.mean(0); low = np.min([V[:, h] / m[h] for h in range(20, 91)], 0); return V, L.cumsum(1), C * 1225, m, low
D = {n: load(n) for l in G.values() for n in l}; se = lambda x: x.std(ddof=1) / M ** .5
def show(what, at, to, f):
    b = np.mean([f(*D[n]) for n in G[base]], 0); print(what, at, to, base, '%.4g,%.2g,,' % (b.mean(), se(b)), sep=',')
    for g in list(G)[1:]: x = np.mean([f(*D[n]) for n in G[g]], 0); print(what, at, to, g, '%.4g,%.2g,%+.3g,%.2g' % (x.mean(), se(x), (x - b).mean(), se(x - b)), sep=',')
print('what,at,to,group,value,se,lead,se')
for h in 70, 60, 50, 40, 30, 20, 12: show('alive', h, '', lambda V, L, C, m, low: 100. * (V[:, h] > 0))
for a, z in (0, .1), (.1, .25), (.25, .5), (.5, 99): show('tens', a, z, lambda V, L, C, m, low: np.where((low >= a) & (low < z), C, 0.))
for s, e in (61, 90), (41, 60), (21, 40):
    for a, z in (.03, .1), (.1, .3), (.3, 1), (1, 3):
        for g in G:
            num, den = np.zeros(M), np.zeros(M)
            for n in G[g]:
                V, L, C, m, _ = D[n]
                for h in range(s, e + 1, 5): k = (V[:, h] >= a * m[h]) & (V[:, h] < z * m[h]); num += np.where(k, C - L[:, h], 0); den += np.where(k, V[:, h], 0)
            q = num.sum() / den.sum(); print(f'truth {s}-{e} to come', a, z, g, '%.3f,%.2g,,' % (q, np.sum((num - q * den) ** 2) ** .5 / den.sum()), sep=',')
