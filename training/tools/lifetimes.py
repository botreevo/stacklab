"""Pieces per life with intervals, for hand-made and survival-trained players, at several ceilings.

usage: python3 tools/lifetimes.py OUT.csv PIECES DEATHS CEILINGS PLAYER [PLAYER ...]
  e.g. python3 tools/lifetimes.py results/survival.csv 4000000 300 8,10,12 bcts dellacherie d99=runs-live/d99/model-1.bin

Runs SEEDS (default 4) separate piece streams for each player and ceiling, every one stopping at PIECES
pieces or DEATHS deaths. A NAME=MODEL player comes from src/live.c. Rows are added to OUT.csv, so long
runs at the real ceiling, 15, can be a separate call. Repeating a row replaces it.

Deaths are taken as a Poisson count, so the 95% interval on pieces per life is exact for a steady death
rate. With no deaths in N pieces the lower end is N/3.7 (two-sided), and there is no upper end.
"""
import csv, math, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
out, pieces, deaths, ceilings = Path(sys.argv[1]), sys.argv[2], sys.argv[3], sys.argv[4].split(',')
seeds, width = int(os.environ.get('SEEDS', 4)), os.environ.get('WIDTH', '32')
def binary(kind, c):
    d = Path('runs-live') / f'build-w{width}-ceiling{c}'
    subprocess.run(['make', '-s', 'ARCH=native', f'WIDTH={width}', 'CAP=1', f'BUILD={d}', f'CFLAGS=-DCEILING={c}', f'{d}/{kind}'], check=True); return d / kind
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
        else: name, model = p.split('=', 1); cmd = [binary('live', c), 'play', model]
        jobs += [(name, c, s, [*cmd, str(s), pieces, deaths]) for s in range(1, seeds + 1)]
with ThreadPoolExecutor(int(os.environ.get('WORKERS', os.cpu_count()))) as pool:
    done = list(pool.map(lambda j: subprocess.check_output(j[3], text=True).strip().split(','), jobs))
total = {}
for (name, c, _, _), r in zip(jobs, done):
    t = total.setdefault((name, c), [0] * 8)
    for i, x in enumerate(r[3:]): t[i] += float(x)
rows = {(r['player'], r['ceiling']): r for r in csv.DictReader(out.open())} if out.exists() else {}
for (name, c), (n, d, points, *clears, sec) in total.items():
    d = int(d); lines = sum(k * x for k, x in enumerate(clears, 1)) or 1
    rows[name, c] = dict(player=name, ceiling=c, pieces=int(n), deaths=d, pieces_per_life=round(n / d) if d else '',
        life_low=round(n / solve(d, .025)), life_high=round(n / solve(d - 1, .975)) if d else '', points_per_piece=round(points / n, 3),
        **{f'{w}_pct': round(100 * k * x / lines, 2) for k, (w, x) in enumerate(zip(('single', 'double', 'triple', 'tetris'), clears), 1)}, us_per_piece=round(1e6 * sec / n, 1))
with out.open('w', newline='') as f:
    w = csv.DictWriter(f, next(iter(rows.values())).keys(), lineterminator='\n'); w.writeheader(); w.writerows(rows.values())
for k in total: print(*rows[k].values())
