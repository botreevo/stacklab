"""How good a player is, from three numbers: their best result, how many times they've had it, and the pieces they've played.
usage: python3 tools/strength.py DIR score OUT.csv     needs the games and forecasts of tools/newgame.py levels DIR
Players come from one of two families, each a line of players from the worst to the best, by average 0, .25, ... 7:
  levels    what luck.bin was taught: players of many kinds and sizes, slipping more or less
  luck      the strong network, with luck held against it: the chance of each final count is the strong player's times a weight
A family gives, for every average, the chance of each final count from the start and from any board, and the pieces a game takes that ends on each count."""
import csv, sys, os
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from newgame import *
from level import *
from math import lgamma
GRID = np.arange(29) / 4; N = np.arange(11); START = np.array([(np.zeros(20, 'u2'), 100, 0, 0, 0, 0, 0)], SEEN)
SAID = np.maximum.accumulate(table('level') @ N); SETTING = np.interp(GRID, SAID, np.arange(201) / 200); STRONG = np.interp(6.434, SAID, np.arange(201) / 200)
SAVED = [(0, .42), (.007, .42), (.02, .48), (.05, .54), (.08, .56), (.12, .62), (.22, .69), (.3, .73), (.4, .79), (.55, .86), (.65, .9), (.77, .94), (.88, .975), (1, 1)] # by how often a goal is made: the pieces a hit when quitting by the rule, over never quitting (results/luck/newgame-levels.csv)
saved = lambda p: np.interp(p, *zip(*SAVED))
def lean(p, mean): # the chances p, leant towards more or fewer Tetrises until they average `mean`
    if not mean: return np.where(N == 0, 1, 1e-6)
    lo, hi = -9., 9.
    for _ in range(60): t = (lo + hi) / 2; q = p * np.exp(t * (N - 5)); lo, hi = (t, hi) if (q @ N) / q.sum() < mean else (lo, t)
    return q / q.sum()
class Levels:
    name = 'levels'
    def __init__(self):
        c = np.concatenate([counts(f'any-{n}-{s}') for n, r in (('taught', range(101, 109)), ('4178', range(201, 209)), ('238', range(301, 309))) for s in r])
        m = {n: levelMap(n, r) for n, r in (('taught', range(101, 109)), ('4178', range(201, 209)), ('238', range(301, 309)))}; a = np.concatenate([np.clip(m[n](slipT(counts(f'any-{n}-{s}')[:, 0])), 0, 7) for n, r in (('taught', range(101, 109)), ('4178', range(201, 209)), ('238', range(301, 309))) for s in r])
        self.pieces = np.zeros((29, 11)); self.start = np.zeros((29, 11)) # counted from games, not the network's opening forecast, which says ten far too often. Smoothed: games by players within half a Tetris or so of each average
        for i, g in enumerate(GRID):
            w = np.exp(-.5 * ((a - g) / (.1 + .05 * g)) ** 2); s = np.bincount(c[:, 1].astype(int), w, 11); v = np.bincount(c[:, 1].astype(int), w * c[:, 2], 11); self.pieces[i] = (v + 100 * 1.) / (s + 1.); self.start[i] = lean(s / s.sum() + 1e-6, g)
    def chances(self, b): return np.stack([judge('level', b, t) for t in SETTING], 1)
class Luck:
    name = 'luck'
    def __init__(self):
        c = np.concatenate([counts(f'rD-{k}') for k in (601, 602, 603, 604)]); s = np.bincount(c[:, 1].astype(int), minlength=11) / len(c) + 1e-5; s /= s.sum(); z = np.arange(-9, 3.01, .05); w = np.array([luckWeights(s, v) for v in z]); p = w * s; p /= p.sum(1, keepdims=True); a = np.maximum.accumulate(p @ N); self.z = np.interp(GRID, a, z); self.w = np.array([luckWeights(s, v) for v in self.z])
        self.start = self.w * s; self.start /= self.start.sum(1, keepdims=True); self.pieces = np.tile([c[c[:, 1] == n, 2].mean() if (c[:, 1] == n).any() else 100 for n in N], (29, 1)); print('luck needed for each average', dict(zip(GRID[::4], self.z[::4].round(2))), 'averages', (self.start @ N)[::4].round(2))
    def chances(self, b):
        s = judge('level', b, STRONG); f = s[:, None] * self.w[None] + 1e-12 * (N >= b['made'][:, None])[:, None]; return f / f.sum(2, keepdims=True)
def strength(family, best, times, pieces, quits=.5):
    """The chance of each average, all alike before anything is played. `quits` is how likely it is that they quit by the rule, after one more than their best."""
    s = np.maximum(family.start, 1e-12); s = s / s.sum(1, keepdims=True); L = family.pieces; at = s[:, best]; below = s[:, :best].sum(1); atLeast = s[:, best:].sum(1); lp = []
    more = 1 - below - at; goal = np.where(more > .01, more, at + more) # what they'd be after: one more than their best, or the same again if that's nearly out of reach
    for way, chance in ((0, 1 - quits), (1, quits)):
        n = pieces / (saved(goal) if way else np.ones(29)) # playing this many pieces without quitting would show as much
        if best == 0: l = (n / L[:, 0]) * np.log(at) # none in all that play
        else:
            lower = (s[:, :best] * L[:, :best]).sum(1) / np.maximum(below, 1e-12); rest = np.maximum(n - times * L[:, best], 0) / lower # games that came to less
            l = times * np.log(at) + rest * np.log(np.maximum(below, 1e-12)) + np.array([lgamma(r + times + 1) - lgamma(r + 1) for r in rest]) - lgamma(times + 1)
        lp.append(l + np.log(max(chance, 1e-12)))
    lp = np.logaddexp(*lp); p = np.exp(lp - lp.max()); return p / p.sum()
def usual(counts_, start, half=20): # what luck.level did for finished games, steady players only
    w = .5 ** (np.arange(len(counts_))[::-1] / half); h = np.bincount(counts_, w, 11); l = np.log(np.maximum(start, 1e-9)) @ h; p = np.exp(l - l.max()); return p / p.sum()
class Player:
    def __init__(self, name, half=0, average=None):
        self.average = np.concatenate([counts(f'{name}-{s}')[:, 1] for s in (601, 602)]).mean(); t = np.interp(self.average, SAID, np.arange(201) / 200); self.G = games(601 + half, name, 'level', t); self.goals = {}; self.often = np.append([(self.G[3] >= n).mean() for n in N], 0)
    def quit(self, goal): # each game when quit by the rule for a goal: the count it shows, and its pieces
        if goal not in self.goals:
            T = target(self.G, goal); start = float(np.median(T[0][:, 0])); _, end = play(T, linear(.6, 1, start)); q = end < T[1]; made = self.G[1]; self.goals[goal] = np.where(q, np.maximum(made[np.arange(len(end)), np.minimum(end, 100)], 0), self.G[3]), np.where(q, end, self.G[2])
        return self.goals[goal]
def history(rng, pick, pieces, quits, every=None): # best, times, pieces and the finished counts of someone who has played so many pieces
    best = times = used = 0; seen = []
    while used < pieces:
        p = pick(used / pieces); i = rng.integers(len(p.G[2])); c, n = p.quit(best + (p.often[best + 1] > .01) or 1) if quits else (p.G[3], p.G[2]); c, n = int(c[i]), int(n[i]); used += n; seen.append(c)
        if c > best: best, times = c, 1
        elif c == best: times += 1
    return best, max(times, 1), used, seen
def score(out):
    fam = [Levels(), Luck()]; rng = np.random.default_rng(5); rows = []; P = {t: Player(n) for t, n in RA}; names = {n: P[t] for t, n in RA}
    who = {t: (lambda f, p=p: p, p.average) for t, p in P.items()}
    mix = lambda a, b, w: (lambda f: names[a] if rng.random() < w else names[b], w * names[a].average + (1 - w) * names[b].average)
    who |= {'careless in half the games: 1.0 or 6.4': mix('rA', 'rD', .5), 'careless in half the games: 2.9 or 4.8': mix('rB', 'rC', .5)}; path = ['rA', 'rF', 'rB', 'rC', 'rG']
    who |= {'improving from 1.0 to 5.8': (lambda f: names[path[min(4, int(5 * f))]], names['rG'].average)}; F = {}
    for t, n in RA: # boards of the other half of their games, for the chances
        b = boards(f'{n}-602'); b = b[b['left'] < 100]; b = b[np.sort(np.random.default_rng(1).choice(len(b), 3000, replace=False))]; F[t] = b, [f.chances(b) for f in fam]
    for title, (pick, truth) in who.items():
        for quits in (0, 1):
            for pieces in (100, 300, 1000, 3000, 10000):
                H = [history(rng, pick, pieces, quits) for _ in range(200)]; ways = {}
                for f in fam:
                    ways[f.name] = [strength(f, *h[:3]) for h in H]
                    if f.name == 'levels': ways['levels, taken never to quit'] = [strength(f, *h[:3], 0.) for h in H]; ways['levels, taken to quit'] = [strength(f, *h[:3], 1.) for h in H]
                if not quits: ways['every count, as before'] = [usual(h[3][-200:], fam[0].start) for h in H]
                for way, W in ways.items():
                    W = np.array(W); a = W @ GRID; r = dict(player=title, truth=f'{truth:.2f}', quits=quits, pieces=pieces, way=way, best=f'{np.mean([h[0] for h in H]):.1f}', average=f'{a.mean():.2f}', bias=f'{a.mean() - truth:+.2f}', typical_miss=f'{np.sqrt(np.mean((a - truth) ** 2)):.2f}', in_90_pct=f'{100 * np.mean([(np.cumsum(w)[np.searchsorted(GRID, truth, "right") - 1] > .05) and (1 - np.cumsum(w)[max(np.searchsorted(GRID, truth) - 1, 0)] > .05) for w in W]):.0f}')
                    if title in F:
                        b, C = F[title]; w = W[b['game'].astype(int) % 200]; f = np.einsum('bt,btk->bk', w, C[1 if way == 'luck' else 0]); e, o, at = events(f, b, possible(b)); r['log_loss'] = f'{loss(f, b).mean():.4f}'; r['gap'] = f'{gap(e, o):.1f}'
                        i = int(np.abs(GRID - truth).argmin()); r['log_loss_knowing_the_average'] = f'{loss(C[1 if way == "luck" else 0][:, i], b).mean():.4f}'
                    else: r['log_loss'] = r['gap'] = r['log_loss_knowing_the_average'] = ''
                    rows.append(r); print(*r.values(), sep=' | ', flush=True)
    w = csv.DictWriter(open(out, 'w', newline=''), list(rows[0]), lineterminator='\n'); w.writeheader(); w.writerows(rows)
if __name__ == '__main__': score(sys.argv[3])
