"""Shares and price for the record player with another pruner and more replies on boards with holes, by counts and time alone: PLAN.md, "The two small gains together".
  python3 tools/together.py WORK PRUNER.net TIMES [TIMES2 ..]     TIMES: recorded boards (race.c's TIMES); the shares are set on the first, the price by time on the others, with counts on the first beside it.
Boards without holes: the share that values as many boards a move as the old pruner's 80%. With a hole: as the old one's 90%. Both at .00028. Price: the record player's time."""
import os, re, subprocess, sys, statistics as st
from concurrent.futures import ThreadPoolExecutor
W, NEW, FIRST, *REST = sys.argv[1:]; os.makedirs(W, exist_ok=True); NEW = os.path.realpath(NEW); here = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
F = '-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=2 -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DTETRIS_ONLY=1 -DRACE_H=340 -DMEMO=18 -DWAYS=2048 -DMORE_ON_HOLES=1'
B = os.path.abspath(W) + '/retime'; subprocess.run(['gcc', *F.split(), 'src/retime.c', '-lm', '-o', B], cwd=here, check=True)
E = dict(x.split('=', 1) for x in subprocess.run(['bash', '-c', '. tools/recordplayer.env; env | grep -E "^(PRUNE|PRUNER_NET|ADAPT|PRICE|RECORD_NET)="'], cwd=here, capture_output=True, text=True, check=True).stdout.split())
def run(times, pruner, keep, hole, price, holeprice='.00028'):
    e = {**os.environ, **E, 'PRUNER_NET': pruner, 'PRUNE': f'99,{keep}', 'PRICE': str(price), 'HOLES_FROM': '1', 'HOLES_PRICE': holeprice, 'HOLES_KEEP': str(hole)}
    o = subprocess.run([B, E['RECORD_NET']], stdin=open(times), capture_output=True, text=True, env=e, check=True).stdout
    us, nets, passes = re.search(r'([\d.]+) us .* ([\d.]+) networks and ([\d.]+) pruner', o).groups(); a, b = re.search(r'without holes ([\d.]+) .* with ([\d.]+)', o).groups()
    return dict(us=float(us), nets=float(nets), passes=float(passes), none=float(a), hole=float(b))
OLD = E['PRUNER_NET']; pool = ThreadPoolExecutor(4)
ref, more = pool.map(lambda h: run(FIRST, OLD, .8, h, .00028), (.8, .9)); print('record player', ref, '\nthe old one keeping 90% on holes', more, flush=True)
lo, hi = dict(none=.3, hole=.3), dict(none=.97, hole=.99); want = dict(none=ref['none'], hole=more['hole'])
for _ in range(5): # fifths, four at a time; the two kinds of board share nothing, so one run tells both
    pts = [{k: lo[k] + (hi[k] - lo[k]) * i / 5 for k in lo} for i in range(1, 5)]
    for p, r in zip(pts, pool.map(lambda p: run(FIRST, NEW, p['none'], p['hole'], .00028), pts)):
        for k in lo:
            if r[k] <= want[k]: lo[k] = max(lo[k], p[k])
            elif p[k] < hi[k]: hi[k] = p[k]
keep, hole = (round((lo[k] + hi[k]) / 2, 4) for k in ('none', 'hole')); print(f'shares: {keep} without holes, {hole} with', run(FIRST, NEW, keep, hole, .00028), flush=True)
def timed(prices): # fastest of four turns for each race file, everything one at a time on one core, turns taken in rotation
    best = {}
    for turn in range(4):
        for t in REST:
            for p in ([None] + prices)[::1 if turn % 2 else -1]:
                r = run(t, OLD, .8, .8, .00028) if p is None else run(t, NEW, keep, hole, p); best[p, t] = min(best.get((p, t), 9e9), r['us'])
    return {p: [best[p, t] / best[None, t] for t in REST] for p in prices}
P = [.00034, .0004, .00046]
for p, r in zip(P, pool.map(lambda p: run(FIRST, NEW, keep, hole, p), P)): print(f"price {p}: {r['nets'] / ref['nets']:.4f} of the record player's networks a move, {r['passes'] / ref['passes']:.4f} of its pruner passes", r, flush=True)
z = timed(P)
for p in P: print(f'price {p}: {st.mean(z[p]):.4f} of the record player\'s time', [round(x, 4) for x in z[p]], flush=True)
