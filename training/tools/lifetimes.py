"""Pieces per life with intervals, for hand-made and survival-trained players, at several ceilings.

usage: python3 tools/lifetimes.py OUT.csv PIECES DEATHS CEILINGS PLAYER [PLAYER ...]
  e.g. python3 tools/lifetimes.py results/survival.csv 4000000 300 8,10,12 bcts dellacherie d99=runs-live/d99/model-1.bin

NAME=brake:POINTS:RISK:FACTOR:FLOOR is src/brake.c, a points network of POINTS_CAP (default 500) held back
by a survival network. NAME=both:MODEL:PRICE is src/both.c (add :SEARCH=3 or :SEARCH=3:ABOVE=x to look ahead), and NAME=search3:MODEL is a survival network that
judges its 3 safest landings one piece ahead. Add :ABOVE=x or :WITHIN=f to search only where it matters (see live.c).

Runs SEEDS (default 4) separate piece streams for each player and ceiling, every one stopping at PIECES
pieces or DEATHS deaths. Each stream is kept in runs-live/cache as it ends, so a run that is cut off carries
on: use many short streams (5,000,000 pieces is about a minute) and not a few long ones. FIRST (default 1) is
the first stream. For src/live.c players the last 200 boards before each death are kept beside it, as .last.
WIDTH, SPATIAL and DELTA set the network's shape. FLAGS adds build options, and must match those a network was trained with (START). A NAME=MODEL player comes from src/live.c. Rows are added to OUT.csv, so long
runs at the real ceiling, 15, can be a separate call. Repeating a row replaces it.

points_per_piece always uses the normal line scores. tetrises_per_life is Tetrises over deaths, which is what
counts when only Tetrises score (FLAGS=-DTETRIS_ONLY=1), with the interval from the deaths.

Deaths are taken as a Poisson count, so the 95% interval on pieces per life is exact for a steady death
rate. With no deaths in N pieces the lower end is N/3.7 (two-sided), and there is no upper end.
"""
import csv, hashlib, math, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
out, pieces, deaths, ceilings = Path(sys.argv[1]), sys.argv[2], sys.argv[3], sys.argv[4].split(',')
first, flags = int(os.environ.get('FIRST', 1)), os.environ.get('FLAGS', '')
seeds, width = int(os.environ.get('SEEDS', 4)), os.environ.get('WIDTH', '32')
shape = [f'{k}={os.environ[k]}' for k in ('SPATIAL', 'DELTA') if k in os.environ]
slug = ''.join(x if x.isalnum() else '-' for x in ''.join(shape) + flags)   # an = in a target reads as a variable to make
def binary(kind, c):
    cap = os.environ.get('POINTS_CAP', '500') if kind == 'brake' else '1'
    d = Path('runs-live') / f'build-w{width}-cap{cap}-ceiling{c}{slug}'
    subprocess.run(['make', '-s', 'ARCH=native', f'WIDTH={width}', *shape, f'CAP={cap}', f'BUILD={d}', f'CFLAGS=-DCEILING={c} {flags}', f'{d}/{kind}'], check=True); return d / kind
def cdf(k, m):                                    # chance of at most k events when m are expected
    return sum(math.exp(i * math.log(m) - m - math.lgamma(i + 1)) for i in range(k + 1)) if m else 1.
def solve(k, p):                                  # the mean at which cdf(k, mean) = p
    lo, hi = 0., 10. + 3 * k
    for _ in range(80): mid = (lo + hi) / 2; lo, hi = (mid, hi) if cdf(k, mid) > p else (lo, mid)
    return lo
jobs = []
for c in ceilings:
    for p in sys.argv[5:]:
        if p in ('bcts', 'dellacherie'): cmd, name = [binary('survive', c), str(int(p == 'bcts'))], p
        else:
            name, model = p.split('=', 1); cmd = [binary('live', c), 'play', model]
            if model.startswith('both:'): _, m, price, *lim = model.split(':'); cmd = [*(['env', lim[0], *(f'SEARCH_{x}' for x in lim[1:])] if lim else []), binary('both', c), 'play', m, price]
            if model.startswith('search'): k, m, *lim = model.split(':'); cmd = ['env', 'SEARCH=' + k[6:], *(f'SEARCH_{x}' for x in lim), binary('live', c), 'play', m]
            if model.startswith('brake:'): cmd = [binary('brake', c), *model.split(':')[1:]]
        jobs += [(name, c, s, [*cmd, str(s), pieces, deaths]) for s in range(first, first + seeds)]
cache = Path('runs-live/cache'); cache.mkdir(parents=True, exist_ok=True)
def go(j):
    cmd = j[3]; key = hashlib.sha256(b'|'.join([Path(x).read_bytes() if isinstance(x, Path) or x.endswith('.bin') else x.encode() for x in cmd])).hexdigest()[:24]
    f = cache / f'{key}.csv'
    if not f.exists():
        t = f.with_suffix('.tmp'); t.write_text(subprocess.check_output(cmd, text=True, env={**os.environ, 'LAST_BOARDS': str(f.with_suffix('.last'))})); t.replace(f)
    return f.read_text().strip().split(',')
with ThreadPoolExecutor(int(os.environ.get('WORKERS', os.cpu_count()))) as pool:
    done = list(pool.map(go, jobs))
total = {}
for (name, c, _, _), r in zip(jobs, done):
    t = total.setdefault((name, c), [0] * 8)
    for i, x in enumerate(r[3:11]): t[i] += float(x)
def tetrises(r):                                  # fill in Tetrises for a row; older ones have only rounded shares
    if not r.get('tetrises_per_piece'):
        s = [float(r[f'{w}_pct']) / 100 for w in ('single', 'double', 'triple', 'tetris')]
        lines = float(r['points_per_piece']) / (sum(x * y for x, y in zip(s, (40, 50, 100, 300))) or 1)
        r['tetrises_per_piece'] = round(lines * s[3] / 4, 7)
    t = float(r['tetrises_per_piece'])
    for k, life in (('', 'pieces_per_life'), ('_low', 'life_low'), ('_high', 'life_high')): r['tetrises_per_life' + k] = round(t * float(r[life])) if r[life] else ''
    return r
rows = {(r['player'], r['ceiling']): tetrises(r) for r in csv.DictReader(out.open())} if out.exists() else {}
for (name, c), (n, d, points, *clears, sec) in total.items():
    d = int(d); lines = sum(k * x for k, x in enumerate(clears, 1)) or 1
    rows[name, c] = dict(player=name, ceiling=c, pieces=int(n), deaths=d, pieces_per_life=round(n / d) if d else '',
        life_low=round(n / solve(d, .025)), life_high=round(n / solve(d - 1, .975)) if d else '', points_per_piece=round(sum(a * b for a, b in zip((40, 100, 300, 1200), clears)) / n, 3),
        **{f'{w}_pct': round(100 * k * x / lines, 2) for k, (w, x) in enumerate(zip(('single', 'double', 'triple', 'tetris'), clears), 1)}, us_per_piece=round(1e6 * sec / n, 1), tetrises_per_piece=round(clears[3] / n, 7))
    tetrises(rows[name, c])
with out.open('w', newline='') as f:
    w = csv.DictWriter(f, next(iter(rows.values())).keys(), lineterminator='\n'); w.writeheader(); w.writerows(rows.values())
for k in total: print(*rows[k].values())
