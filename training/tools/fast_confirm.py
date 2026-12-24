"""Is the network taught to play fast the best player at 40 and 100 us a move? PLAN.md, "The fast player on reserved blocks"
  python3 tools/fast_confirm.py WORK time              prices by time on block 60, one at a time: WORK/set.json. Then checks them with new turns
  python3 tools/fast_confirm.py WORK race 900 947      finished races are kept
  python3 tools/fast_confirm.py WORK read 900 947 OUT.csv.gz"""
import csv, gzip, json, math, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
W, step, *A = sys.argv[1:]; os.makedirs(W + '/r', exist_ok=True); W = os.path.abspath(W); os.chdir(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); M = os.getcwd() + '/models/'
F = '-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DEXPECT=1 -DTETRIS_ONLY=1 '
R = '-DSWIFT=2 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DRACE_H=340 -DMEMO=18 -DWAYS=2048 '
for name, flags, src in (('large', R + '-DWIDTH=16 -DMORE_ON_HOLES=1', 'src/race.c'), ('small', R + '-DWIDTH=8 -DROWF=12 -DCOLF=8 -DHID=32', 'src/race.c'), ('luck', '-DWIDTH=16 -DSWIFT=1', 'src/luck.c')):
    if not os.path.exists(f'{W}/{name}'): subprocess.run(['gcc', *(F + flags).split(), src, '-lm', '-o', f'{W}/{name}'], check=True)
NET = {'taught': 'results/fast-teach/taught-2.bin', 'untaught': 'models/playouts/tetris-only-1-leaffit-then-playouts-1.bin', 'small': 'results/small-step/more-2.bin'}
SHARE = {40: ('.7431', '.7164'), 100: ('.7376', '.7309')} # the third pruner's, without holes and with, as in results/fast-pruner/settings.json at .1 and .03
START = {('taught', 40): .177, ('taught', 100): .0212, ('small', 40): .0771, ('small', 100): .015} # from the times of fast_teach
def env(who, u, price):
    e = {**os.environ, 'PRICE': f'{price:.6g}'}
    if who == 'small': return {**e, 'PRUNER_NET': M + 'pruner/small-more-2-by-losses-1.net', 'PRUNE': '99,.7476', 'ADAPT': M + 'adaptive/xs2-tetris-4-20000-two-ahead.txt'}
    return {**e, 'PRUNER_NET': M + 'pruner/tetris-only-1-by-losses-3-medium.net', 'PRUNE': '99,' + SHARE[u][0], 'HOLES_FROM': '1', 'HOLES_KEEP': SHARE[u][1], 'HOLES_PRICE': f'{price:.6g}', 'ADAPT': M + 'adaptive/tetris-only-1-24000-avg3000-three-ahead.txt'}
exe = lambda who: W + ('/small' if who == 'small' else '/large')
def clock(who, u, price): return [float(x) for x in re.findall(r'([\d.]+) (?:us|networks)', subprocess.run([exe(who), '60', '60', NET[who]], env={**env(who, u, price), 'RACES': '0-127'}, capture_output=True, text=True, check=True).stderr)[:2]]
def clean(v): lo = min(v); k = sorted(x for x in v if x < 1.3 * lo); return k[len(k) // 2], len(k) # the machine has two speeds, 1.6 times apart: the median of the runs at the faster one
def turns(players, n):
    t = {p: [] for p in players}; nets = {}
    for i in range(n):
        for p in (players if i % 2 else players[::-1]): a = clock(*p); t[p].append(a[0]); nets[p] = a[1]
    return {p: (*clean(v), min(v), nets[p]) for p, v in t.items()}
def solve(points, want): # price for a time, by a straight line through log time against log price
    x, y = [math.log(p) for p, _ in points], [math.log(t) for _, t in points]; mx, my = sum(x) / len(x), sum(y) / len(y); s = sum((a - mx) * (b - my) for a, b in zip(x, y)) / sum((a - mx) ** 2 for a in x); return math.exp(mx + (math.log(want) - my) / s)
if step == 'time':
    C = {}
    for u in (40, 100):
        g = [(w, u, START[w, u] * k) for w in ('taught', 'small') for k in (.8, .9, 1, 1.12)]; t = turns(g, 16)
        for p in g: print(p[0], u, f'{p[2]:.5f}', 'median of clean %.2f of %d, fastest %.2f us, %.1f networks' % t[p], flush=True)
        a = float(f"{solve([(p[2], t[p][0]) for p in g if p[0] == 'taught'], u):.4g}"); b = float(f"{solve([(p[2], t[p][0]) for p in g if p[0] == 'small'], 1.015 * u):.4g}")
        while True: # the others get at least the new player's time by both measures, or more: 2% off the price a time
            q = [('taught', u, a), ('untaught', u, a), ('small', u, b)]; t = turns(q, 24)
            for p in q: print('check', *p, 'median of clean %.2f of %d, fastest %.2f us, %.1f networks' % t[p], f'{t[p][0] / t[q[0]][0]:.4f} {t[p][2] / t[q[0]][2]:.4f} of the new one\'s time', flush=True)
            if min(t[q[2]][0] / t[q[0]][0], t[q[2]][2] / t[q[0]][2]) >= 1: break
            b = float(f'{b * .98:.4g}')
        C.update({f'taught {u}': a, f'untaught {u}': a, f'small {u}': b, f'times {u}': {p[0]: t[p] for p in q}})
    json.dump(C, open(W + '/set.json', 'w'), indent=1); print('set')
else: C = json.load(open(W + '/set.json')); blocks = range(int(A[0]), int(A[1]) + 1); K = [(w, u) for u in (40, 100) for w in ('taught', 'untaught', 'small')]
def race(j):
    w, u, b = j; o = f'{W}/r/{w}_{u}_{b}'
    if os.path.exists(o + '.csv'): return
    r = subprocess.run([exe(w), str(b), str(b), NET[w]], env={**env(w, u, C[f'{w} {u}']), 'TIMES': o + '.t'}, capture_output=True, text=True, check=True).stdout.splitlines()
    l = subprocess.run([W + '/luck', o + '.t', M + 'taught/five-pair-1-24000-avg3000.bin'], capture_output=True, text=True, check=True).stdout.splitlines(); assert len(r) == len(l) == 257
    open(o + '.tmp', 'w').write('\n'.join(x + ',' + y.split(',')[5] for x, y in zip(r, l)) + '\n'); os.rename(o + '.tmp', o + '.csv'); os.remove(o + '.t')
if step == 'race': list(ThreadPoolExecutor(4).map(race, [(w, u, b) for b in blocks for w, u in K])); print('raced', *A)
if step == 'read':
    import numpy as np
    if any(not os.path.exists(f'{W}/r/{w}_{u}_{b}.csv') for w, u in K for b in blocks): sys.exit('not complete')
    X, rows = {}, []
    for w, u in K:
        x = [q for b in blocks for q in csv.DictReader(open(f'{W}/r/{w}_{u}_{b}.csv'))]; k = [c for c in x[0] if 'luck' in c][0]; assert len(x) == 256 * len(blocks); rows += [(w, u, *(q[c] for c in ('block', 'race', 'tetrises', 'lines', 'topped', 'nes', k))) for q in x]
        X[w, u] = np.array([[float(q['tetrises']) - float(q[k]) / 1200, *(float(q[c]) for c in ('tetrises', 'lines', 'nes', 'topped'))] for q in x])
    def e(v): a, b = v.std(ddof=1) / len(v) ** .5, v.reshape(len(blocks), 256).mean(1).std(ddof=1) / len(blocks) ** .5; return f'{v.mean():+.4f} ± {max(a, b):.4f} (races {a:.4f}, blocks {b:.4f}), {v.mean() / max(a, b):.1f} errors'
    for u in (40, 100):
        for w in NET: m = X[w, u].mean(0); print(f'{u} us {w:9} luck out {m[0]:.3f}  plain {m[1]:.3f} ± {X[w, u][:, 1].std() / len(rows) ** .5 * 6 ** .5:.3f}  Tetris rate {400 * m[1] / m[2]:.2f}%  NES {m[3] / 408:.2f}%  topped out {100 * m[4]:.2f}%')
        o = max(('untaught', 'small'), key=lambda w: X[w, u][:, 0].mean())
        for w in ('untaught', 'small'): d = X['taught', u] - X[w, u]; print(f'  taught less {w}: luck out {e(d[:, 0])}; plain {e(d[:, 1])}; topped out {e(100 * d[:, 4])}', '<- the better, the test' if w == o else '')
    f = gzip.open(A[2], 'wt', newline=''); w = csv.writer(f); w.writerow('player,us,block,race,tetrises,lines,topped,nes,luck'.split(',')); w.writerows(rows); f.close()
