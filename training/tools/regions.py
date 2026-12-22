"""Lifetimes from src/regions.c: the unbiased staged estimate, and Markov ones that trust regions of boards to forget.

usage: python3 tools/regions.py life DIR OUT.csv [ROUNDS]     DIR holds PLAYER.BY.ROUND.csv and .trace from `regions split`
       python3 tools/regions.py far DIR PLAYER OUT.csv       chances of reaching a region within n pieces, against play

The Markov estimates take the chance of moving from region to region in one piece from every board in the same traces,
ordinary play and staged alike, and solve for the pieces from an empty board to death. How long a visit lasts needs
no measuring apart: the expected life from chances per piece is the same as from chances per visit and mean stays.
That lets staged runs, which are mostly about to go wrong, stand for all boards of their region. The weighted
estimates count each board as often as ordinary play would meet it. Then the flows between regions are the true ones,
and any division whatever gives back the staged estimate: regions add nothing but a check.
Regions: height; cells (height with holes); risk (whole units of log risk); fine (risk with height); and, for `far` only,
height3 and risk3, where a board keeps the last of a ladder of levels 3 apart that play touched, so that a brush with a
level isn't a visit. A staged run doesn't know which that was when it starts, so they can't be used for lives."""
import csv, math, sys
from pathlib import Path
import numpy as np
from scipy.sparse import csr_matrix, identity, diags
from scipy.sparse.linalg import spsolve
Mark = np.dtype([('height', 'u1'), ('holes', 'u1'), ('risk', '<i2')])
def runs(path):
    """Boards of a trace, with for each the next board's place, -1 for a death and -2 for the end of what was watched."""
    x = np.fromfile(path, Mark); h = x['height']; board = h < 253; at = np.flatnonzero(board); place = np.cumsum(board) - 1
    after = h[at + 1]; nxt = np.where(after < 253, place[np.minimum(at + 1, len(h) - 1)], np.where(after == 255, -1, -2))
    first = h[at - 1] == 254; stage = np.zeros(len(h), int); o = np.flatnonzero(h == 254); stage = np.repeat(x['holes'][o], np.diff(np.append(np.cumsum(board)[o], board.sum())))
    return x['height'][at].astype(int), x['holes'][at].astype(int), x['risk'][at] / 100., nxt, first, stage
def ladder(v, first, gap=3):
    """The last level touched, of those gap apart."""
    out = np.empty(len(v), int); k = 0; w = np.floor(v / gap)
    for i, (x, f) in enumerate(zip((v / gap).tolist(), first.tolist())):
        if f: k = round(x)
        elif x >= k + 1: k = math.floor(x)
        elif x <= k - 1: k = math.ceil(x)
        out[i] = k
    return out
def regions(kind, t):
    h, holes, risk, nxt, first, stage = t
    if kind == 'height': return h
    if kind == 'risk': return np.floor(np.maximum(risk, -20)).astype(int) + 20
    if kind == 'fine': return (np.floor(np.maximum(risk, -20)).astype(int) + 20) * 20 + h
    if kind == 'cells': return h * 10 + np.digitize(holes, [1, 2, 3, 5, 8, 12, 17])
    return ladder(h if kind == 'height3' else np.maximum(risk, -20) + 20, first)
def counts(kind, t):
    g = regions(kind, t); n = t[3]; live = n >= 0; dead = n == -1
    return np.concatenate([np.stack([g[live], g[n[live]]], 1), np.stack([g[dead], np.full(dead.sum(), -1)], 1)]), g[np.flatnonzero(t[4] & (t[5] == 0))[0]]
def table(pairs, w=None):
    p = pairs[:, 0] * 1000 + pairs[:, 1] + 1; k, i = np.unique(p, return_inverse=True); return dict(zip(k.tolist(), np.bincount(i, w).tolist()))
def natural(f, t, by):
    """How often ordinary play would meet each board of a trace: spells in ordinary play give way to the staged runs."""
    r = [list(map(float, x.split(','))) for x in open(f)]; h, holes, risk, nxt, first, stage = t; base, gap = r[0][1], 1 if by == 'risk' else 2; v = {'height': h, 'holes': h + holes // 3, 'risk': risk}[by]
    w = np.zeros(len(h)); share = r[0][3]; inside = False
    for x in r[1:]: w[stage == int(x[0])] = share / x[2]; share *= x[3] / x[2]
    n = int((stage == 0).sum()); assert (stage[:n] == 0).all()
    for i, (x, f) in enumerate(zip(v[:n].tolist(), first[:n].tolist())):
        if f or x <= base - gap: inside = False
        elif x >= base: inside = True
        w[i] = not inside
    return np.concatenate([w[nxt >= 0], w[nxt == -1]])
def life(tables, start):
    """Expected pieces from start to death, or nan if death is out of reach."""
    total = {}
    for t in tables:
        for k, c in t.items(): total[k] = total.get(k, 0) + c
    a = np.array([(k // 1000, k % 1000 - 1, c) for k, c in total.items()]); names = np.unique(a[:, 0]); place = {x: i for i, x in enumerate(names.tolist())}
    n = np.zeros(len(names)); rows, cols, vals = [], [], []; dead = 0
    for i, j, c in a.tolist():
        if j >= 0 and j not in place: continue  # a region seen only as the last of a run
        if not c: continue
        n[place[i]] += c
        if j < 0: dead += c
        else: rows.append(place[i]); cols.append(place[j]); vals.append(c)
    if not dead: return math.nan
    n[n == 0] = 1  # met only inside spells of ordinary play
    m = diags(n) - csr_matrix((vals, (rows, cols)), shape=(len(n),) * 2, dtype=float)
    with np.errstate(all='ignore'): x = spsolve(m.tocsc(), n)
    return float(x[place[start]]) if x[place[start]] > 0 else math.nan
def staged(f):
    """Deaths a piece from one round, and the pieces it played."""
    r = [list(map(float, x.split(','))) for x in open(f)]; share = r[0][3]; rate = r[0][4]
    for x in r[1:]: rate += share * x[4] / x[2]; share *= x[3] / x[2]
    return rate / (r[0][5] / 1.2), sum(x[5] for x in r)
def interval(rates):
    """Mean of the rounds' rates as a life, with 95% limits by Student's t on the log."""
    from scipy.stats import t
    m = np.mean(rates); n = len(rates); se = np.std(rates, ddof=1) / n ** .5 / m if m else math.nan; w = t.ppf(.975, n - 1) * se
    return 1 / m if m else math.inf, math.exp(-w) / m if m else math.nan, math.exp(w) / m if m else math.nan, se
def lives():
    d = Path(sys.argv[2]); most = int(sys.argv[4]) if len(sys.argv) > 4 else 8; done = {}
    for f in sorted(d.glob('*.csv')): p, by, k = f.stem.rsplit('.', 2); done.setdefault((p, by), []).append(f)
    old = {(r['player'], r['levels'], r['method'], r['rounds']): r for r in csv.DictReader(open(sys.argv[3]))} if Path(sys.argv[3]).exists() else {}
    from scipy.stats import t as student
    for (p, by), fs in done.items():
        fs = sorted(fs, key=lambda f: int(f.stem.rsplit('.', 1)[1]))[:most]
        if len(fs) < most or (p, by, d.name if d.name == 'any' else 'staged', str(most)) in old: continue
        s = [staged(f) for f in fs]; pieces = int(sum(x[1] for x in s)); rows = [(d.name if d.name == 'any' else 'staged', *interval([x[0] for x in s]))]
        tr = [] if d.name == 'any' or not fs[0].with_suffix('.trace').exists() else [runs(f.with_suffix('.trace')) for f in fs]
        for kind in {'height': ['height', 'cells'], 'holes': ['cells', 'height'], 'risk': ['risk', 'fine', 'height', 'cells']}[by] if tr else []:
           for how in ('markov', 'weighted'):
            c = [counts(kind, t) for t in tr]; tables = [table(x[0], natural(f, t, by) if how == 'weighted' else None) for x, f, t in zip(c, fs, tr)]; start = c[0][1]; whole = life(tables, start)
            each = [life(tables[:i] + tables[i + 1:], start) for i in range(len(tables))]; n = len(each)  # leaving out one round at a time
            l = np.log(each); se = math.sqrt((n - 1) / n * ((l - l.mean()) ** 2).sum()); w = student.ppf(.975, n - 1) * se
            rows.append((f'{how} {kind}', whole, whole * math.exp(-w), whole * math.exp(w), se))
        for m, x, lo, hi, se in rows:
            r = dict(player=p, levels=by, method=m, rounds=most, pieces_played=pieces, pieces_per_life=f'{x:.4g}', low=f'{lo:.4g}', high=f'{hi:.4g}', rel_se=f'{se:.3f}'); old[p, by, m, str(most)] = r; print(*r.values(), flush=True)
    with open(sys.argv[3], 'w', newline='') as f: w = csv.DictWriter(f, list(next(iter(old.values()))), lineterminator='\n'); w.writeheader(); w.writerows(old.values())
def hits(g, nxt, goal, lengths):
    """For each board of ordinary play, pieces until play next stands in goal; huge if the watching or the life ended first."""
    n = len(g); far = np.full(n, 10 ** 9); wait = 10 ** 9
    yes = goal(g).tolist(); nx = nxt.tolist()
    for i in range(n - 1, -1, -1):
        wait = far[i] = 10 ** 9 if nx[i] < 0 else 1 if yes[nx[i]] else min(wait + 1, 10 ** 9)
    return far
def far():
    """Chances learned from odd rounds of ordinary play, tested on even ones."""
    d, p = Path(sys.argv[2]), sys.argv[3]; ns = [1, 10, 30, 100, 300, 1000, 3000]; t = {}; rows = []
    for f in sorted(d.glob(f'{p}.*.trace')):
        x = runs(f); keep = x[5] == 0; n = keep.sum(); assert keep[:n].all(); t.setdefault(int(f.stem.rsplit('.', 1)[1]) % 2, []).append(tuple(y[:n] for y in x))
    for kind in ('height', 'cells', 'risk', 'fine', 'height3', 'risk3'):
        value = lambda g: g // {'cells': 10, 'fine': 20}.get(kind, 1)
        learn = [(regions(kind, x), x[3]) for x in t[1]]; test = [(regions(kind, x), x[3]) for x in t[0]]; all_ = np.concatenate([g for g, _ in learn])
        scale = np.sort(value(all_)); usual = int(scale[len(scale) // 2])
        for share in (.01, .001):
            goal = int(scale[int(len(scale) * (1 - share))]);  goal += goal == usual
            pairs = np.concatenate([np.stack([g[:-1][n[:-1] >= 0], g[1:][n[:-1] >= 0]], 1) for g, n in learn]); names = np.unique(pairs); place = {x: i for i, x in enumerate(names.tolist())}
            m = np.zeros((len(names),) * 2); np.add.at(m, (np.searchsorted(names, pairs[:, 0]), np.searchsorted(names, pairs[:, 1])), 1); m /= np.maximum(m.sum(1, keepdims=True), 1)
            inside = value(names) >= goal; m[inside] = 0; m[inside, inside] = 1
            waits = [hits(g, n, lambda q: value(q) >= goal, ns) for g, n in test]; q = inside.astype(float); at = 0; chance = {}
            for n in range(1, max(ns) + 1):
                q = m @ q
                if n in ns: chance[n] = q.copy()
            for label, want in (('usual', usual), ('halfway', (usual + goal) // 2)):
                if want >= goal or (label == 'halfway' and want == usual): continue
                for n in ns:
                    real = [((w <= n) & (value(g) == want))[:-n].sum() for (g, _), w in zip(test, waits)]; tried = [(value(g) == want)[:-n].sum() for g, _ in test]
                    c = np.concatenate([g[value(g) == want] for g, _ in test]); u, k = np.unique(c, return_counts=True); said = sum(chance[n][place[x]] * y for x, y in zip(u.tolist(), k) if x in place) / k.sum()
                    if not sum(tried): continue
                    r = np.array(real) / np.maximum(tried, 1); rows.append(dict(player=p, regions=kind, goal=goal, share=share, start=label, start_at=want, pieces=n, boards=int(sum(tried)), real=f'{sum(real) / sum(tried):.4g}', se=f'{r.std(ddof=1) / len(r) ** .5:.2g}', predicted=f'{said:.4g}'))
    out = Path(sys.argv[4]); old = [r for r in csv.DictReader(out.open()) if r['player'] != p] if out.exists() else []
    with out.open('w', newline='') as f: w = csv.DictWriter(f, list(rows[0]), lineterminator='\n'); w.writeheader(); w.writerows(old + rows)
if __name__ == '__main__': {'life': lives, 'far': far}[sys.argv[1]]()
