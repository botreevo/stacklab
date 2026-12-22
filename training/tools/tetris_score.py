"""Tetrises per life and the check of predicted risk, from the same clean games (src/calibrate.c).

usage: python3 tools/tetris_score.py SCORES.csv RISK.csv PIECES NAME=MODEL:PRICE [NAME=MODEL:PRICE ...]
Plays PIECES (a multiple of 2,000,000) in streams of 2M on the long-cycle generator, from stream FIRST (201).
FLAGS must match training (default -DSTART=-10 -DTETRIS_ONLY=1). SHAPE=rc is the row-and-column shape; bWIDTH, cHID and
sWIDTH-ROWF-COLF-HID are those of tools/ladder.sh. Finished streams are kept in runs-tetris/cache,
so a run that is cut off carries on. Repeating a name replaces its rows. Points use the normal line scores.
Each stream starts from empty and its unfinished last life counts as pieces without a death.
95% intervals are exact for a steady death rate. The one on real/predicted risk comes from the death count.
"""
import csv, hashlib, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import math
def cdf(k, m): return sum(math.exp(i * math.log(m) - m - math.lgamma(i + 1)) for i in range(k + 1)) if m else 1.
def solve(k, p):
    lo, hi = 0., 10. + 3 * k
    for _ in range(80): mid = (lo + hi) / 2; lo, hi = (mid, hi) if cdf(k, mid) > p else (lo, mid)
    return lo
scores, risks, pieces = Path(sys.argv[1]), Path(sys.argv[2]), int(sys.argv[3])
SIZE, first = 2_000_000, int(os.environ.get('FIRST', 201)); assert pieces % SIZE == 0
flags = os.environ.get('FLAGS', '-DSTART=-10 -DTETRIS_ONLY=1') + ' -DLONG_CYCLE=1'
rc = os.environ.get('SHAPE') == 'rc'; shape = ['WIDTH=16', 'SPATIAL=1', 'DELTA=2'] if rc else ['WIDTH=32']; fast = rc
if (x := os.environ.get('SHAPE', 'rc')) != 'rc':
    if x[0] == 's': w, r, c, h = x[1:].split('-'); shape = [f'WIDTH={w}', 'SPATIAL=1', 'DELTA=2']; flags += f' -DROWF={r} -DCOLF={c} -DHID={h}'; fast = not (int(h) % 16 or int(r) % 2 or int(c) % 2)
    else: shape = [f'WIDTH={x[1:]}']; flags += ' -DCOLUMNS=3 -DBUMPS=0' * (x[0] == 'c')
flags += ' -DFAST=1 -mprefer-vector-width=512' * fast
build = 'runs-tetris/build' + ''.join(c if c.isalnum() else '-' for c in flags + ''.join(shape) * (x != 'rc'))
subprocess.run(['make', '-s', 'ARCH=native', *shape, 'CAP=1', f'BUILD={build}', f'CFLAGS={flags}', f'{build}/calibrate'], check=True)
cache = Path('runs-tetris/cache'); cache.mkdir(parents=True, exist_ok=True)
players = [(n, *m.rsplit(':', 1)) for n, m in (a.split('=', 1) for a in sys.argv[4:])]
def go(job):
    _, model, price, seed = job
    key = hashlib.sha256(Path(model).read_bytes() + f'{flags}|{price}|{seed}|{SIZE}'.encode()).hexdigest()[:24]; f = cache / f'{key}.csv'
    if not f.exists():
        t = f.with_suffix('.tmp'); t.write_text(subprocess.check_output([f'{build}/calibrate', model, price, str(seed), str(SIZE)], text=True)); t.replace(f)
    return f.read_text().split()
jobs = [(n, m, p, s) for n, m, p in players for s in range(first, first + pieces // SIZE)]
with ThreadPoolExecutor(int(os.environ.get('WORKERS', os.cpu_count()))) as pool: done = list(pool.map(go, jobs))
def write(path, new):
    names = {r['player'] for r in new}
    old = [r for r in csv.DictReader(path.open()) if r['player'] not in names] if path.exists() else []
    with path.open('w', newline='') as f: w = csv.DictWriter(f, new[0].keys(), lineterminator='\n'); w.writeheader(); w.writerows(old + new)
table, risk = [], []
for name, _, price in players:
    tot, bins = [0] * 6, {}
    for j, lines in zip(jobs, done):
        if j[0] != name: continue
        for l in lines:
            v = l.split(',')
            if v[0] == 'total': tot = [a + int(b) for a, b in zip(tot, v[2:])]
            else: bins[int(v[2])] = [a + float(b) for a, b in zip(bins.get(int(v[2]), [0] * 4), v[3:])]
    n, d, *cl = tot; lines = sum(k * c for k, c in enumerate(cl, 1)); lo, hi = solve(d, .025), solve(d - 1, .975) if d else 0
    said, was = sum(b[1] for b in bins.values()), sum(b[2] for b in bins.values()); ratio = was / said
    life = lambda x: round(x / d) if d else ''
    row = dict(player=name, price_tetrises=round(float(price) / 1200), pieces=n, deaths=d, tetrises_per_life=life(cl[3]), tetrises_per_life_low=round(cl[3] / lo), tetrises_per_life_high=round(cl[3] / hi) if d else '',
        pieces_per_life=life(n), life_low=round(n / lo), life_high=round(n / hi) if d else '', tetris_line_share=round(4 * cl[3] / lines, 4), points_per_piece=round(sum(a * b for a, b in zip((40, 100, 300, 1200), cl)) / n, 3),
        real_over_predicted=round(ratio, 3), ratio_low=round(ratio * hi / d, 3) if d else '', ratio_high=round(ratio * lo / d, 3) if d else '')
    table.append(row); print(*(f'{k}={v}' for k, v in row.items()))
    for b in sorted(bins, reverse=True):
        c, s, w, x = bins[b]; risk.append(dict(player=name, log_risk=b, landings=int(c), predicted=f'{s / c:.4g}', real=f'{w / c:.4g}', real_over_predicted=round(w / s, 3), died_next=int(x)))
write(scores, table); write(risks, risk)
