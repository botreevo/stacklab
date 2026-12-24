"""The third pruner and more replies on boards with holes, for the taught network at fast settings: PLAN.md, "Do the pruner and the holes split help at fast settings?"
  python3 tools/fast_pruner.py WORK set SHARES.t TIMES.t ..    shares by counts on the first, then prices by time on the others: WORK/set.json. No score is read
  python3 tools/fast_pruner.py WORK race pick|judge [ARM]      three arms on blocks 0-15, or one on 16-31. Finished races are kept
  python3 tools/fast_pruner.py WORK read pick|judge FAST [ARM] [OUT.csv.gz]    FAST: the work directory of tools/fast_teach.sh, for the player without them on the same races
An arm is how many replies boards with holes get: as many as the old pruner's 80, 90 or 95%."""
import csv, gzip, json, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
W, step, *A = sys.argv[1:]; os.makedirs(W + '/r', exist_ok=True); W = os.path.abspath(W); A = [os.path.abspath(x) if os.path.exists(x) else x for x in A]; os.chdir(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
F = '-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DEXPECT=1 -DTETRIS_ONLY=1'
R = F + ' -DSWIFT=2 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DRACE_H=340 -DMEMO=18 -DWAYS=2048 -DMORE_ON_HOLES=1'
for name, flags, src in (('retime', R, 'src/retime.c'), ('race', R, 'src/race.c'), ('luck', F + ' -DSWIFT=1', 'src/luck.c')):
    if not os.path.exists(f'{W}/{name}'): subprocess.run(['gcc', *flags.split(), src, '-lm', '-o', f'{W}/{name}'], check=True)
OLD, NEW = (os.path.abspath(f'models/pruner/tetris-only-1-{x}-medium.net') for x in ('24000-avg3000', 'by-losses-3')); NETS = {s: os.path.abspath(f'results/fast-teach/taught-{s}.bin') for s in '23'}
BASE, ARMS = [.1, .03, .01], ['80', '90', '95']; pool = ThreadPoolExecutor(4)
def env(pruner, keep, hole, price, holeprice): return {**os.environ, 'ADAPT': os.path.abspath('models/adaptive/tetris-only-1-24000-avg3000-three-ahead.txt'), 'PRUNER_NET': pruner, 'PRUNE': f'99,{keep}', 'PRICE': f'{price:.6g}', 'HOLES_FROM': '1', 'HOLES_PRICE': f'{holeprice:.6g}', 'HOLES_KEEP': str(hole)}
def run(times, *e):
    o = subprocess.run([W + '/retime', NETS['2']], stdin=open(times), capture_output=True, text=True, env=env(*e), check=True).stdout
    us, nets, passes = re.search(r'([\d.]+) us .* ([\d.]+) networks and ([\d.]+) pruner', o).groups(); a, b = re.search(r'without holes ([\d.]+) .* with ([\d.]+)', o).groups()
    return dict(us=float(us), nets=float(nets), passes=float(passes), none=float(a), hole=float(b))
def share(first, base, kind, want): # the new pruner's share that values as many boards a move on boards of this kind
    lo, hi = .3, .995
    for _ in range(4):
        pts = [lo + (hi - lo) * i / 5 for i in range(1, 5)]
        for p, r in zip(pts, list(pool.map(lambda p: run(first, NEW, p, p, base, base), pts))):
            if r[kind] <= want: lo = max(lo, p)
            else: hi = min(hi, p)
    return round((lo + hi) / 2, 4)
if step == 'set':
    first, *rest = A; out = {}
    import math
    def timed(base, players, turns=12): # fastest of twelve turns on each file, one at a time: the machine has two speeds
        best = {}
        for turn in range(turns):
            for t in rest:
                for i in (range(len(players)) if turn % 2 else reversed(range(len(players)))): best[i, t] = min(best.get((i, t), 9e9), run(t, *players[i])['us'])
        return [sum(best[i, t] / best[0, t] for t in rest) / len(rest) for i in range(len(players))]
    for base in BASE:
        old = dict(zip(ARMS, pool.map(lambda a: run(first, OLD, .8, int(a) / 100, base, base), ARMS))); keep = share(first, base, 'none', old['80']['none'])
        for a in ARMS:
            hole = share(first, base, 'hole', old[a]['hole']); tries = [1, 1.3, 1.7, 2.3] if a != '80' else [.85, 1, 1.18]
            z = timed(base, [(OLD, .8, .8, base, base)] + [(NEW, keep, hole, base * m, base) for m in tries])[1:]
            i = max(1, min(len(z) - 1, next((j for j, v in enumerate(z) if v < 1), len(z) - 1))); f = (z[i - 1] - 1) / (z[i - 1] - z[i]); m = math.exp(math.log(tries[i - 1]) + f * math.log(tries[i] / tries[i - 1]))
            mine = (NEW, keep, hole, base * m, base); c = run(first, *mine); check = timed(base, [(OLD, .8, .8, base, base), mine])[1]
            out[f'{base}_{a}'] = dict(keep=keep, hole=hole, price=base * m, holeprice=base, time=check, nets=c['nets'] / old['80']['nets'], passes=c['passes'] / old['80']['passes'])
            print(base, a, 'tries', [round(v, 3) for v in z], {k: round(v, 5) for k, v in out[f'{base}_{a}'].items()}, flush=True)
    json.dump(out, open(W + '/set.json', 'w'), indent=1); print('set')
C = json.load(open(W + '/set.json')) if step != 'set' else {}
if step in ('race', 'read'): blocks = range(16) if A[0] == 'pick' else range(16, 32)
def race(j):
    a, base, s, b = j; o = f'{W}/r/{a}_{base}_{s}_{b}'; c = C[f'{base}_{a}']
    if os.path.exists(o + '.csv'): return
    e = env(NEW, c['keep'], c['hole'], c['price'], c['holeprice']); e['TIMES'] = o + '.t'
    r = subprocess.run([W + '/race', str(b), str(b), NETS[s]], env=e, capture_output=True, text=True, check=True).stdout.splitlines()
    l = subprocess.run([W + '/luck', o + '.t', 'models/taught/five-pair-1-24000-avg3000.bin'], capture_output=True, text=True, check=True).stdout.splitlines(); assert len(r) == len(l) == 257
    open(o + '.tmp', 'w').write('\n'.join(x + ',' + y.split(',')[5] for x, y in zip(r, l)) + '\n'); os.rename(o + '.tmp', o + '.csv'); os.remove(o + '.t')
arms = ARMS if A and A[0] == 'pick' else [x for x in A if x in ARMS]
if step == 'race': list(pool.map(race, [(a, p, s, b) for b in blocks for p in BASE for a in arms for s in '23'])); print('raced', A)
if step == 'read':
    import numpy as np
    fast = A[1]; short = {.1: '.1', .03: '.03', .01: '.01'}; e = lambda v: f'{v.mean():+.3f} ± {v.std(ddof=1) / len(v) ** .5:.3f} (by blocks {v.reshape(16, 256).mean(1).std(ddof=1) / 4:.3f})'; rows = []
    def get(f, who):
        x = [q for b in blocks for q in csv.DictReader(open(f.format(b)))]; k = [c for c in x[0] if 'luck' in c][0]; assert len(x) == 4096; rows.extend((*who, q['block'], q['race'], q['tetrises'], q['lines'], q['topped'], q['nes'], q[k]) for q in x)
        return np.array([[float(q['tetrises']) - float(q[k]) / 1200, float(q['tetrises']), float(q['topped'])] for q in x])
    if any(not os.path.exists(f'{W}/r/{a}_{p}_{s}_{b}.csv') for a in arms for p in BASE for s in '23' for b in blocks): sys.exit('not complete')
    old = {(p, s): get(f'{fast}/race/1e-3-{s}_{short[p]}_' + '{}.csv', ('old', p, s)) for p in BASE for s in '23'}
    for a in arms:
        new = {(p, s): get(f'{W}/r/{a}_{p}_{s}_' + '{}.csv', (a, p, s)) for p in BASE for s in '23'}; d = {q: new[q] - old[q] for q in new}
        for p in BASE: m = (d[p, '2'] + d[p, '3']) / 2; print(a, p, 'old', (old[p, '2'] + old[p, '3']).mean(0).round(3) / 2, 'gain, luck out', e(m[:, 0]), 'plain', e(m[:, 1]), 'topped', e(m[:, 2]))
        m = sum(d.values()) / 6; print(a, 'ALL', e(m[:, 0]), 'plain', e(m[:, 1]))
    if A[-1].endswith('.gz'): f = gzip.open(A[-1], 'wt', newline=''); w = csv.writer(f); w.writerow('arm,price,seed,block,race,tetrises,lines,topped,nes,luck'.split(',')); w.writerows(rows); f.close()
