"""The luck of the pieces: how much it varies for each player, how far it moves the result, and what's dealt when -1 or +1 is asked.
usage: python3 tools/pieceluck.py RACES.csv.gz SPREAD.csv DEALT.csv
RACES: run (e even odds, z first strengths, y corrected), asked, length, sure (0 any deal, 1 a last I, 2 also 10 or more I and an even
number of T), reference (own, or slips: the forecast for 10% slips), player, slips, race, tetrises, topped, luck, variance"""
import csv, gzip, sys, numpy as np
from statistics import NormalDist
N = NormalDist(); G = {}
for r in csv.reader(gzip.open(sys.argv[1], 'rt')):
    if r[0] != 'run': G.setdefault(tuple(r[:7]), []).append([float(v) for v in r[8:]])
G = {k: np.array(v) for k, v in G.items()}
def place(s, x): s = np.sort(s); return np.array([N.inv_cdf((i + .5) / (len(s) + 1)) for i in np.searchsorted(s, x)])
def scores(t): # each result's average place among them all, ties sharing
    o = np.argsort(np.argsort(t + np.random.default_rng(1).random(len(t)) * 1e-3)); s = np.array([N.inv_cdf((i + .5) / len(t)) for i in o]); return np.array([s[t == x].mean() for x in t])
A = [['length', 'sure', 'reference', 'player', 'slips', 'races', 'tetrises', 'spread', 'spread_from_the_odds', 'moves_result_by', 'variance_differs_between_games']]
B = [['length', 'sure', 'player', 'slips', 'asked', 'corrected', 'strength', 'dealt', 'spread', 'tetrises_even', 'tetrises', 'topped_even', 'topped']]; used = {}
for (run, z, l, s, ref, p, e), a in sorted(G.items()):
    if run == 'e':
        t, L, v = a[:, 0], a[:, 2], a[:, 3]; u = scores(t); A.append([l, s, ref, p, e, len(t), f'{t.mean():.2f}', f'{L.std():.3f}', f'{v.mean() ** .5:.3f}', f'{np.cov(L, u)[0, 1] / L.std():.3f}', f'{v.std() / v.mean():.2f}'])
for run in 'zy':
    for (r, z, l, s, ref, p, e), a in sorted(G.items()):
        if r != run: continue
        base = G['e', '0', l, s, ref, p, e]; w = place(base[:, 2], a[:, 2]); k = l, s, p, e, z; g = 1 / base[:, 3].mean() ** .5
        if run == 'z': used[k] = abs(w.mean())
        B.append([l, s, p, e, z, int(run == 'y'), f"{float(z) * g / (used[k] if run == 'y' else 1):.2f}", f'{w.mean():.2f}', f'{w.std():.2f}', f'{base[:, 0].mean():.2f}', f'{a[:, 0].mean():.2f}', f'{base[:, 1].mean():.3f}', f'{a[:, 1].mean():.3f}'])
for f, x in ((sys.argv[2], A), (sys.argv[3], B)): csv.writer(open(f, 'w', newline=''), lineterminator='\n').writerows(x)
