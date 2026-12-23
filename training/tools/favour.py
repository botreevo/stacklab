"""Budgets that make two players win half their 340-piece races each. Games of src/moderace.c with DEALING=race.

usage: python3 tools/favour.py sweep|refine|final PLAYERS.txt STRONG OUT.csv [WEAKER ...]

PLAYERS.txt: name tool judge.so judge.bin model [LAPSE MISTAKE]. The judge says what each piece is worth to that player.
Three ways to even a match: help (the weaker gets +B), hinder (the stronger gets -B), both (+B and -B).
sweep plays a grid of budgets on races 1-1024; refine three budgets about the sweep's answer on 10001-14096;
final the refined budget on 20001-24096, never played before. Most Tetrises wins, then the earlier last Tetris.

DEAL=luck in the environment levels by luck instead of favour: B is then the luck asked for, judge.so is src/judgeluck.c and
PLAYERS.txt also gives each player FORECAST=... and LUCK_TABLE=.... Any NAME=VALUE there is set for that player's games.
final then adds the luck dealt, by result and, as sqrt(asked x by result), by the pieces. GRID=0,.5,... are the sweep's budgets."""
import bisect, csv, hashlib, math, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import numpy as np
raw = Path('raw'); raw.mkdir(exist_ok=True); PART = 128; W = int(os.environ.get('WORKERS', 4)); pool = ThreadPoolExecutor(W)
P = {l.split()[0]: l.split()[1:] for l in open(sys.argv[2]) if l.strip() and l[0] != '#'}
GRID = [float(x) for x in os.environ.get('GRID', '0,.25,.5,.75,1,1.5,2,3,5,10,30,100').split(',')]; LUCK = os.environ.get('DEAL') == 'luck'
def part(name, b, a, trace):
    tool, lib, judge, model, *slip = P[name]; own = dict(x.split('=', 1) for x in slip if '=' in x); slip = [x for x in slip if '=' not in x]; key = f'{name}@{b:g}-{a}' + ('t' if trace else ''); f = raw / (key + '.csv')
    if not f.exists():
        e = dict(os.environ, BUDGET=f'{b:g}', BUDGET_RULE='share' if LUCK else 'rarer', DEALING='race', LENGTH='340', **own); e.update(zip(('LAPSE', 'MISTAKE'), slip)); t = raw / (key + '.trace')
        if trace: e['TRACE'] = str(t)
        r = subprocess.run([tool, lib, judge, model, '0', str(a), str(a + PART - 1), '340'], env=e, text=True, capture_output=True, check=True).stdout
        if trace: # the pieces dealt, one string a race
            q = {}
            for l in open(t): v = l.split(',', 3); q.setdefault(v[0], []).append(v[2])
            t.unlink(); r = ''.join(l + ',' + ''.join(q[l.split(',')[0]]) + '\n' for l in r.split())
        g = f.with_suffix('.tmp'); g.write_text(r); g.replace(f)
    return [l.split(',') for l in f.read_text().split()]
def games(name, b, first, last, trace=False): return [pool.submit(part, name, b, a, trace) for a in range(first, last + 1, PART)]
got = {}
def load(jobs): return [r for j in jobs for r in j.result()]
def arr(rows): return np.array([[int(x) for x in r[:9]] for r in rows]) # race tetrises points pieces topped singles doubles triples last
def wins(weak, strong):
    assert (weak[:, 0] == strong[:, 0]).all()
    d = (1000 * weak[:, 1] - weak[:, 8]) - (1000 * strong[:, 1] - strong[:, 8]); w = (d > 0) + .5 * (d == 0)
    return w.mean(), w.std(ddof=1) / len(w) ** .5, w
def rarity(name, rows): # where each race stands among the player's even-odds races, on the bell curve; ties split
    from statistics import NormalDist
    n = np.full(35, .01)
    for l in open(next(x for x in P[name] if x.startswith('LUCK_TABLE=')).split('=')[1]):
        a, t, c = l.split(',')
        if int(a) == 340: n[int(t)] += float(c)
    n /= n.sum(); below = np.cumsum(n) - n; q = np.clip(below[rows[:, 1]] + np.random.default_rng(1).random(len(rows)) * n[rows[:, 1]], 1e-9, 1 - 1e-9); nd = NormalDist(); return np.array([nd.inv_cdf(x) for x in q])
ways = dict(help=lambda b: (b, 0), hinder=lambda b: (0, -b), both=lambda b: (b, -b))
WAYS = os.environ.get('WAYS', 'help,hinder,both').split(',')
mode, strong, out = sys.argv[1], sys.argv[3], Path(sys.argv[4]); weaker = sys.argv[5:]
rows = list(csv.DictReader(out.open())) if out.exists() else []
def write():
    keys = []; [keys.append(k) for r in rows for k in r if k not in keys]
    with out.open('w', newline='') as f: w = csv.DictWriter(f, keys, lineterminator='\n'); w.writeheader(); w.writerows(rows)
if mode == 'sweep':
    jobs = {(strong, -b if b else 0): games(strong, -b if b else 0, 1, 1024) for b in GRID if not b or WAYS != ['help']}
    for n in weaker: jobs.update({(n, b): games(n, b, 1, 1024) for b in GRID})
    a = {}; at = lambda k: a.setdefault(k, None) if a.get(k) is not None else a.__setitem__(k, arr(load(jobs[k]))) or a[k]
    for n in weaker:
        for way, f in ways.items():
            if way not in WAYS: continue
            pts = []
            for b in GRID:
                x, y = f(b); m, e, _ = wins(at((n, x)), at((strong, y if y else 0))); pts.append((b, m, e))
            est = None
            for (b0, m0, _), (b1, m1, _) in zip(pts, pts[1:]):
                if m0 < .5 <= m1: t = (.5 - m0) / (m1 - m0); est = math.expm1(math.log1p(b0) + t * (math.log1p(b1) - math.log1p(b0))); break
            slope = None if est is None else (m1 - m0) / (math.log1p(b1) - math.log1p(b0)) / (1 + est)
            rows = [r for r in rows if (r['weaker'], r['way']) != (n, way)] + [dict(weaker=n, way=way, even='' if est is None else f'{est:.3f}', se='' if est is None else f'{.0156 / slope:.3f}', **{f'at_{b:g}': f'{m:.3f}' for b, m, _ in pts})]
            print(n, way, 'even at', est and f'{est:.2f} ± {.0156 / slope:.2f}', ' '.join(f'{b:g}:{m:.2f}' for b, m, _ in pts), flush=True); write()
def guess(n, way, src): return next((float(r['budget'] if 'budget' in r else r['even']) for r in csv.DictReader(open(src)) if (r['weaker'], r['way']) == (n, way) and r.get('budget' if 'budget' in r else 'even')), None)
cache = {}
def loaded(name, b, first, last, trace=False):
    k = name, b, first, trace
    if k not in cache: cache[k] = games(name, b, first, last, trace)
    return cache[k]
if mode == 'refine': # the sweep's answer x .85, 1 and 1.15, and a straight line through them; or, without THREE set, the sweep's answer alone and the sweep's slope
    src = os.environ['FROM']; plan = {(n, w): guess(n, w, src) for n in weaker for w in ways if w in WAYS}; todo = {}
    for (n, w), g in plan.items():
        if any((r['weaker'], r['way']) == (n, w) for r in rows): continue
        if g is None: print(n, w, 'no budget is enough'); continue
        todo[n, w] = [round(g * s, 3) for s in ((.85, 1, 1.15) if 'THREE' in os.environ else (1,))]
        for b in todo[n, w]: x, y = ways[w](b); loaded(n, x, 10001, 14096); loaded(strong, y or 0, 10001, 14096)
    for (n, w), bs in todo.items():
        if any((r['weaker'], r['way']) == (n, w) for r in rows): continue
        v = [];
        for b in bs: x, y = ways[w](b); v.append(wins(arr(load(loaded(n, x, 10001, 14096))), arr(load(loaded(strong, y or 0, 10001, 14096))))[2])
        X = np.array(bs) - np.mean(bs); slope = lambda m: (X * m).sum() / (X * X).sum() if len(bs) > 1 else .0156 / next(float(r['se']) for r in csv.DictReader(open(src)) if (r['weaker'], r['way']) == (n, w)); m = np.array([x.mean() for x in v]); est = np.mean(bs) + (.5 - m.mean()) / slope(m); se = np.mean(v, 0).std(ddof=1) / 4096 ** .5 / slope(m)
        rows = [r for r in rows if (r['weaker'], r['way']) != (n, w)] + [dict(weaker=n, way=w, budget=f'{est:.2f}', se=f'{se:.3f}', slope=f'{slope(m):.3f}', tried='/'.join(f'{b:g}' for b in bs), won='/'.join(f'{x:.3f}' for x in m))]
        print(*rows[-1].values(), flush=True); write()
if mode == 'final':
    N0 = int(os.environ.get('FIRST', 20001)); N1 = N0 + 4095; src = os.environ['FROM']; races = []
    plan = [(n, 'none', 0) for n in weaker if N0 == 20001] + [(n, w, guess(n, w, src)) for n in weaker for w in ways if w in WAYS]; g = dict(ways, none=lambda b: (0, 0))
    for n, w, b in plan:
        if b is not None: x, y = g[w](b); loaded(n, x, N0, N1, True); loaded(strong, y or 0, N0, N1, True)
    for n, w, b in plan:
        if b is None: rows = [r for r in rows if (r['weaker'], r['way']) != (n, w)] + [dict(weaker=n, way=w, budget='none in reach')]; write(); continue
        x, y = g[w](b); p, q = load(loaded(n, x, N0, N1, True)), load(loaded(strong, y or 0, N0, N1, True)); u, v = arr(p), arr(q); m, e, won = wins(u, v)
        both = [min(int(i[3]), int(j[3])) for i, j in zip(p, q)]; same = [sum(c == d for c, d in zip(i[9], j[9])) for i, j in zip(p, q)]; gap = u[:, 1] - v[:, 1]; ipc = lambda z: 100 * sum(r[9].count('0') for r in z) / sum(len(r[9]) for r in z)
        r = dict(weaker=n, way=w, budget=f'{b:g}', races=len(won), weaker_wins=f'{m:.4f}', se=f'{e:.4f}', drawn_pct=f'{100 * (won == .5).mean():.2f}', level_tetrises_pct=f'{100 * (gap == 0).mean():.1f}', within_2_pct=f'{100 * (abs(gap) <= 2).mean():.1f}', mean_gap=f'{gap.mean():.2f}', median_abs_gap=f'{np.median(abs(gap)):g}')
        for s, z, t in (('weaker', u, p), ('stronger', v, q)):
            r |= {f'{s}_tetrises': f'{z[:, 1].mean():.2f}', f'{s}_sd': f'{z[:, 1].std(ddof=1):.2f}', f'{s}_topped_pct': f'{100 * z[:, 4].mean():.1f}', f'{s}_pieces': f'{z[:, 3].mean():.0f}', f'{s}_nes_pct': f'{z[:, 2].mean() / 408:.1f}', f'{s}_I_pct': f'{ipc(t):.1f}'}
        if LUCK:
            for k, name, z, a in (('weaker', n, u, x), ('stronger', strong, v, y)): d = rarity(name, z).mean(); r |= {f'{k}_luck_by_result': f'{d:.2f}', f'{k}_luck_by_pieces': f'{math.copysign(math.sqrt(max(0, d * a)), a) if a else 0:.2f}'}
        r |= dict(same_piece_pct=f'{100 * sum(same) / sum(both):.1f}', either_topped_pct=f'{100 * ((u[:, 4] + v[:, 4]) > 0).mean():.1f}', both_topped_pct=f'{100 * ((u[:, 4] * v[:, 4]) > 0).mean():.1f}')
        rows = [k for k in rows if (k['weaker'], k['way']) != (n, w)] + [r]; write(); print(*(f'{k}={z}' for k, z in r.items()), flush=True)
        races += [[n, w, b, i[0], i[1], i[8], i[3], i[4], j[1], j[8], j[3], j[4], k] for i, j, k in zip(p, q, same)]
    import gzip
    with gzip.open(os.environ['RACES'], 'wt', newline='') as f: c = csv.writer(f, lineterminator='\n'); c.writerow('weaker,way,budget,race,weaker_tetrises,weaker_last,weaker_pieces,weaker_topped,stronger_tetrises,stronger_last,stronger_pieces,stronger_topped,same_piece'.split(',')); c.writerows(races)
