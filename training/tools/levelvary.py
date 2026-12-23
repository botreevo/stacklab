"""Players who vary from game to game: PLAN.md, "The chance of each final count, shown live", part 4. Follows tools/level.py DIR fit.
usage: python3 tools/levelvary.py DIR kinds | score OUT.csv | browser OUT.csv     kinds needs the games ev-111 to 118 (strong), 211 to 218 (4178) and 311 to 318 (238), SLIP=any KEEP=0"""
import csv, json, os, subprocess, sys
import numpy as np
from level import *
MIX = {'taught': range(111, 119), '4178': range(211, 219), '238': range(311, 319)}; GRID = np.arange(29) / 4; KIND = .7 * np.arange(11)
KINDS = f'{D}/n/kinds.net'; TOOL = D + '/new/l-taught'
def kind(b, average): b['slip'] = b['made'] / 8; b['final'] = np.clip(np.round(average / .7), 0, 10); b['made'] = 0; return b
def fitKinds(): # which level a board, its pieces left and its Tetrises come from
    files = []; games = np.zeros(11)
    for net, seeds in MIX.items():
        m = levelMap(net, [s - 10 for s in seeds]) # the games of tools/level.py
        for s in seeds:
            b = boards(f'ev-{s}'); b = b[b['left'] < 100]; b = kind(b, np.clip(m(slipT(b['slip'])), 0, 7)); f = f'{D}/n/kinds-{s}.bin'; b.tofile(f); files.append(f)
            games += np.bincount(np.clip(np.round(np.clip(m(slipT(counts(f'ev-{s}')[:, 0])), 0, 7) / .7), 0, 10).astype(int), minlength=11)
    np.savetxt(f'{D}/n/kinds-games.txt', games); print('games of each kind', games)
    subprocess.run([TOOL, 'fit', MODEL, '1', '5', KINDS, *files], check=True, env={**os.environ, 'KINDS': '1'})
def evidence(b): # log chance of the board at every level of GRID, up to a constant; none at the start
    k = kind(b.copy(), 0); f = f'{D}/n/kinds-{os.getpid()}'; k.tofile(f + '.bin'); subprocess.run([TOOL, 'judge', MODEL, KINDS, f + '.bin', '-1', f + '.out'], check=True, env={**os.environ, 'KINDS': '1'}); p = np.fromfile(f + '.out', '<f4').reshape(-1, 11).astype(float); os.remove(f + '.bin'); os.remove(f + '.out')
    games = np.loadtxt(f'{D}/n/kinds-games.txt'); last = np.nonzero(games)[0].max(); e = np.log(np.maximum(p, 1e-9) / np.maximum(games, 1)); e[:, last + 1:] = e[:, [last]]; e -= e.max(1, keepdims=True); i = np.minimum((GRID / .7).astype(int), 9); w = GRID / .7 - i; e = e[:, i] * (1 - w) + e[:, i + 1] * w; e[b['left'] == 100] = 0; return e
SAID = np.maximum.accumulate(table('level') @ np.arange(11)); SETTING = np.interp(GRID, SAID, np.arange(201) / 200); START = np.stack([judge('level', np.array([(np.zeros(20, 'u2'), 100, 0, 0, 0, 0, 0)], SEEN), t)[0] for t in SETTING])
SEEDS = (7001, 7101, 601, 602, .5) if os.environ.get('ROUND') == '1' else (7002, 7102, 603, 604, .8) # test games, histories, the same of the strong network, and the chance of no spread
def draws(): # each player: how likely a game of theirs is at every level, and how likely such a player is beforehand
    from scipy.stats import beta
    edges = np.concatenate([[0], GRID[1:] / 7 - 1 / 56, [1]]); G = [np.eye(29)]; P = [np.full(29, SEEDS[4] / 29)]
    for k in (12, 5, 2, 1, .4): G.append(np.stack([np.diff(beta.cdf(edges, m * k, (1 - m) * k)) for m in GRID[1:-1] / 7])); P.append(np.full(27, (1 - SEEDS[4]) / 5 / 27))
    return np.concatenate(G), np.log(np.concatenate(P))
def browser(out): # the same for the browser package itself, from 30 games
    rng = np.random.default_rng(8); jobs = []; rows = []
    for title, get in people().items():
        b, past = get(); b = b[np.sort(rng.choice(len(b), 10000, replace=False))]; f = f'{D}/n/vary-{len(jobs)}'; b.tofile(f + '.bin'); open(f + '.json', 'w').write(json.dumps([rng.choice(past, 30).tolist() for _ in range(60)])); jobs.append((title, b, f))
    subprocess.run(['xargs', '-P4', '-d', '\n', '-n1', 'sh', '-c', 'eval "$0"'], input='\n'.join(f'{v} node {HERE}/tools/luckhonest.js {f}.bin {f}.json {f}{n}.f32' for _, _, f in jobs for v, n in (('', 0), ('VARYING=1', 1))), text=True, check=True)
    for title, b, f in jobs:
        for way in (0, 1):
            q = np.fromfile(f'{f}{way}.f32', '<f4').reshape(-1, 11).astype(float); e, o, at = events(q, b, possible(b)); L = b['left'][at]; r = dict(player=title, varying=way)
            for name, lo, hi in STRETCH[:4]: k = (L >= lo) & (L <= hi); r['gap ' + name] = f'{gap(e[k], o[k]):.1f}'
            r['log loss'] = f'{loss(q, b).mean():.4f}'; rows.append(r); print(*r.values(), sep=' | ')
    w = csv.DictWriter(open(out, 'w', newline=''), list(rows[0]), lineterminator='\n'); w.writeheader(); w.writerows(rows)
def people():
    T = {v: (lambda p=p: (boards(f'test{p}-{SEEDS[0]}'), counts(f'set{p}-{SEEDS[1]}')[:, 1].astype(int))) for p, v in PLAYERS.items()}
    def blend(a, b, pa, one=lambda x: (boards(f'test{x}-{SEEDS[0]}'), counts(f'set{x}-{SEEDS[1]}')[:, 1].astype(int))):
        (x, c), (y, d) = one(a), one(b); r = np.random.default_rng(7); u, v = r.random(8000) < pa, r.random(4000) < pa; x = x[u[x['game'].astype(int)]]; y = y[~u[y['game'].astype(int)]]; return np.concatenate([x, y]), np.where(v, c, d)
    def strong(x):
        if x != 'S': return boards(f'test{x}-{SEEDS[0]}'), counts(f'set{x}-{SEEDS[1]}')[:, 1].astype(int)
        b = boards(f'rD-{SEEDS[2]}'); b = b[(b['game'] < 8000) & ((b['left'] % 10 == 0) | np.isin(b['left'], (5, 3, 2)))]; return b, counts(f'rD-{SEEDS[3]}')[:4000, 1].astype(int)
    T['13,342 or 1,003 slipping 10%'] = lambda: blend('A', 'C', .5); T['1,003 or 13,342 slipping 5%'] = lambda: blend('B', 'E', .5); T['strong, slips 10% in 3 games of 4'] = lambda: blend('W', 'S', .75, strong)
    return T
def score(out):
    G, prior = draws(); steady = np.arange(len(G)) < 29; like = np.log(np.maximum(G @ START, 1e-12)); rng = np.random.default_rng(SEEDS[0]); rows = []; n = np.arange(11)
    for title, get in people().items():
        b, past = get(); top = possible(b); F = np.stack([judge('level', b, t) for t in SETTING], 1); E = np.exp(evidence(b)); who = b['game'].astype(int) % 60; mid = b['left'] < 100; best = None
        for games in (1000, 100, 30, 10):
            h = np.array([np.bincount(rng.choice(past, games), minlength=11) for _ in range(60)], float); lp = prior + h @ like.T; res = {}
            for way in ('one level', 'spread', 'game in hand', 'both'):
                l = np.where(steady, lp, -np.inf) if way in ('one level', 'game in hand') else lp; w = np.exp(l - l.max(1, keepdims=True)); g = (w / w.sum(1, keepdims=True)) @ G; g = g[who]
                if way in ('game in hand', 'both'): g = g * E
                g = g / g.sum(1, keepdims=True); res[way] = np.einsum('bt,btk->bk', g, F)
            for way, f in res.items():
                ls = loss(f, b)[mid].mean(); best = min(best, ls) if best is not None and games == 1000 else ls if best is None else best; e, o, at = events(f, b, top); L = b['left'][at]; r = dict(player=title, average=f'{past.mean():.2f}', games=games, forecast=way)
                for name, lo, hi in STRETCH[:4]: k = (L >= lo) & (L <= hi); r['gap ' + name] = f'{gap(e[k], o[k]):.1f}'
                r['worst gap'] = f"{max(float(r['gap ' + s[0]]) for s in STRETCH[:4]):.1f}"; r['log loss'] = f'{ls:.4f}'; r['mean said'] = f'{(f @ n).mean():.2f}'; r['mean made'] = f"{b['final'].mean():.2f}"; rows.append(r); print(*r.values(), sep=' | ', flush=True)
    for r in rows: r['log loss added'] = f"{float(r['log loss']) - min(float(q['log loss']) for q in rows if q['player'] == r['player'] and q['games'] == 1000):.4f}"
    if out: w = csv.DictWriter(open(out, 'w', newline=''), list(rows[0]), lineterminator='\n'); w.writeheader(); w.writerows(rows)
if __name__ == '__main__': fitKinds() if sys.argv[2] == 'kinds' else (browser if sys.argv[2] == 'browser' else score)(sys.argv[3])
