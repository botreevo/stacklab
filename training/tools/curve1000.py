"""Tetrises against time a move at 1,000 pieces: PLAN.md, "One curve of Tetrises against time at 1,000 pieces". Four cores with AVX-512; finished parts are kept, so run a step again to go on.
  python3 tools/curve1000.py WORK build     the programs, and checks: stored races of the record player repeat, and the fast network's survival output is fitted to the record's (tools/middlehead.py; HEAD=dir with its alive and 5200-0.times)
  python3 tools/curve1000.py WORK price     each setting's price, by time alone on block 60, one job at a time
  python3 tools/curve1000.py WORK pick      the ways to choose from, blocks 8-15. Then "picked" prints them and writes picked.txt
  python3 tools/curve1000.py WORK races     blocks 700-707, 2,048 races a setting. Prints no score
  python3 tools/curve1000.py WORK times     every setting in turns on block 60, one job at a time: times.csv
  python3 tools/curve1000.py WORK read OUT  once all races are in"""
import csv, glob, gzip, math, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
W, step, *A = sys.argv[1:]; os.makedirs(W + '/r', exist_ok=True); W = os.path.abspath(W); A = [os.path.abspath(a) for a in A]; os.chdir(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); sys.path.insert(0, 'tools'); M = os.getcwd() + '/models/'
RECORD = M + 'survival/tetris-only-1-leaffit-then-playouts-1-dial-risk.bin'; FAST = os.getcwd() + '/results/fast-teach/taught-2.bin'; TABLE = M + 'adaptive/tetris-only-1-24000-avg3000-three-ahead.txt'
# name: program, network, pruner, kept, kept with a hole or more, price on boards with holes as a share of the other, ms a move wanted (None: price as given), price. The slow two are 2.2 and 4.5 times the record's time, 1.47 ms on this machine on the races that prices are set by
S = {'greedy': ('later', RECORD, 1, '.7018', '.7018', 1, None, 1e9), 'record': ('later', RECORD, 1, '.7018', '.92', .25, None, .0004),
     'twice': ('later', RECORD, 1, '.95', '.95', .66, 2.2 * 1.47, .0003), 'four': ('later', RECORD, 1, '.95', '.95', .66, 4.5 * 1.47, .00005)}
for t, p in (('0.04', .18), ('0.1', .021), ('0.2', .006), ('0.4', .002)):
    S[t + ' alike'] = ('later', RECORD, 1, '.7018', '.7018', 1, float(t), p); S[t + ' holes'] = ('later', RECORD, 1, '.7018', '.92', .25, float(t), p)
for t, k, h, p in (('0.04', '.7431', '.7164', .18), ('0.1', '.7376', '.7309', .021)):
    S[f'fast {t} plain'] = ('plain', FAST, 3, k, h, 1, float(t), p); S[f'fast {t} priced'] = ('later', W + '/fast-risk.bin', 3, k, h, 1, float(t), p)
PICK = [n for n in S if n.split()[-1] in ('alike', 'holes', 'plain', 'priced')]
def price(n): return S[n][7] if S[n][6] is None else float(open(f'{W}/{n}.price').read())
def env(n, p=None):
    _, _, pr, k, h, share, *_ = S[n]; p = p or price(n)
    return {**os.environ, 'PRUNER_NET': f'{M}pruner/tetris-only-1-by-losses-{pr}-medium.net', 'ADAPT': TABLE, 'PRUNE': '99,' + k, 'PRICE': f'{p:.8g}', 'HOLES_FROM': '1', 'HOLES_KEEP': h, 'HOLES_PRICE': f'{p * share:.8g}', 'LATER_WORTH': '44'}
def clock(n, races, p=None): return float(re.search(r'([\d.]+) us', subprocess.run([f'{W}/{S[n][0]}', '60', '60', S[n][1]], env={**env(n, p), 'RACES': races}, capture_output=True, text=True, check=True).stderr)[1]) / 1000
def part(job):
    n, b, a = job; o = f"{W}/r/{n.replace(' ', '_')}-{b}-{a}"
    if os.path.exists(o + '.csv'): return
    r = subprocess.run([f'{W}/{S[n][0]}', str(b), str(b), S[n][1]], env={**env(n), 'RACES': f'{a}-{a + 31}', 'TIMES': o + '.times'}, capture_output=True, text=True, check=True).stdout.split()
    l = subprocess.run([W + '/luck', o + '.times', M + 'taught/five-pair-1-24000-avg3000.bin'], capture_output=True, text=True, check=True).stdout.split(); assert len(r) == len(l) == 33 and all(x.split(',')[:2] == y.split(',')[:2] for x, y in zip(r[1:], l[1:]))
    open(o + '.tmp', 'w').write('\n'.join(f"{x},{y.split(',')[5]}" for x, y in zip(r, l)) + '\n'); os.rename(o + '.tmp', o + '.csv'); os.remove(o + '.times')
def play(names, blocks): # all settings of a block before the next one
    with ThreadPoolExecutor(int(os.environ.get('CORES', 4))) as pool: list(pool.map(part, [(n, b, a) for b in blocks for n in names for a in range(0, 256, 32)]))
def load(n, blocks):
    g = {(int(r['block']), int(r['race'])): r for f in glob.glob(f"{W}/r/{n.replace(' ', '_')}-*.csv") for r in csv.DictReader(open(f)) if int(r['block']) in blocks}; assert len(g) == 256 * len(blocks), (n, len(g)); return g
stored = lambda: {(int(r['block']), int(r['race'])): r for r in csv.DictReader(gzip.open('results/confirmation-1000-holes-pruner/races.csv.gz', 'rt')) if r['player'] == 'new record' and int(r['block']) < 708}
picked = lambda: [l.strip() for l in open(W + '/picked.txt')]
chosen = lambda: ['greedy', *picked(), 'twice', 'four'] # not the record, whose races are stored
def score(G, keys):
    import luck
    col = lambda n, c: [float(G[n][k][c]) for k in keys]; less = lambda a, b: luck.stat(luck.less([x - y for x, y in zip(col(a, 'tetrises'), col(b, 'tetrises'))], [x - y for x, y in zip(col(a, 'luck'), col(b, 'luck'))])[0]); return luck, col, less
if step == 'build':
    F = '-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DRACE_H=1000 '; R = '-DSWIFT=2 -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DTETRIS_ONLY=1 -DMEMO=18 -DWAYS=2048 -DMORE_ON_HOLES=1 '
    for n, f, s in (('later', R + '-DLATER=1', 'race'), ('plain', R, 'race'), ('luck', '-DSWIFT=1', 'luck')): subprocess.run(['gcc', *(F + f).split(), f'src/{s}.c', '-lm', '-o', f'{W}/{n}'], check=True)
    H = os.environ['HEAD']; print(subprocess.run([sys.executable, 'tools/middlehead.py', H + '/alive', H + '/5200-0.times', FAST, RECORD, W + '/fast-risk.bin'], capture_output=True, text=True, check=True).stdout, flush=True)
    G = stored(); early = [k for k in sorted(G) if int(G[k]['pieces']) < 980][:5] + [(700, 0), (707, 255)]
    for b, i in early:
        x = subprocess.run([W + '/later', str(b), str(b), RECORD], env={**env('record'), 'RACES': f'{i}-{i}', 'TIMES': W + '/check.times'}, capture_output=True, text=True, check=True).stdout.split()[1].split(','); y = subprocess.run([W + '/luck', W + '/check.times', M + 'taught/five-pair-1-24000-avg3000.bin'], capture_output=True, text=True, check=True).stdout.split()[1].split(',')
        g = G[b, i]; ok = x == [g[c] for c in 'block race points topped tetrises lines pieces nes'.split()] and abs(float(y[5]) - float(g['luck'])) < .02; print(b, i, g['pieces'], 'pieces', 'repeats' if ok else ('DIFFERS', x, y, g)); assert ok
elif step == 'price':
    for n in S:
        if S[n][6] is None or os.path.exists(f'{W}/{n}.price'): continue
        want, p, tried = S[n][6], S[n][7], []; races = '0-31' if want < 1 else '0-7'
        while True:
            t = clock(n, races, p); tried.append((p, t)); print(n, f'{p:.6g} {t:.4f} ms', flush=True)
            if abs(t / want - 1) < .02: break
            assert len(tried) < 12
            if len(tried) == 1: p *= (t / want) ** 2; continue
            (a, x), (b, y) = sorted(tried, key=lambda q: abs(math.log(q[1] / want)))[:2]; k = min(max(math.log(x / y) / math.log(a / b), -1.5), -.15); p = a * (want / x) ** (1 / k)
        open(f'{W}/{n}.price', 'w').write(f'{p:.6g}\n')
elif step == 'pick': play(PICK, range(8, 16))
elif step == 'picked':
    B = range(8, 16); G = {n: load(n, B) for n in PICK}; luck, col, less = score(G, sorted(G[PICK[0]])); best = []
    for a, b in zip(PICK[::2], PICK[1::2]):
        d, e = less(b, a); best.append(b if d > 0 else a); print(f'{b} less {a}: {d:+.3f} +/- {e:.3f}', *(f"{n}: {luck.stat(luck.less(col(n, 'tetrises'), col(n, 'luck'))[0])[0]:.3f}, topped {100 * luck.stat(col(n, 'topped'))[0]:.1f}%" for n in (a, b)), sep='; ')
    open(W + '/picked.txt', 'w').write('\n'.join(best) + '\n')
elif step == 'races': play(chosen(), range(700, 708)); print('all there')
elif step == 'times':
    turns = {n: 4 if n in ('twice', 'four') else 12 for n in ['record', *chosen()]}
    with open(W + '/times.csv', 'w') as f:
        f.write('setting,ms_a_move\n')
        for i in range(12):
            for n in list(turns)[::1 if i % 2 else -1]:
                if i % (12 // turns[n]) == 0: f.write(f"{n},{clock(n, '0-15'):.5f}\n"); f.flush()
elif step == 'read':
    B = range(700, 708); G = {n: load(n, B) for n in chosen()}; G['record'] = stored(); keys = sorted(G['record']); assert len(keys) == 2048 and all(set(g) == set(keys) for g in G.values()); luck, col, less = score(G, keys); T = {}
    for r in csv.DictReader(open(W + '/times.csv')): T.setdefault(r['setting'], []).append(float(r['ms_a_move']))
    def ms(v): k = sorted(x for x in v if x < 1.3 * min(v)); return (k[(len(k) - 1) // 2] + k[len(k) // 2]) / 2
    out = open(A[0] + '/curve.csv', 'w'); print('setting,ms_a_move,runs_kept,price,tetrises,error,plain,plain_error,less_record,its_error,plain_less_record,its_plain_error,tetris_rate,nes_percent,ended_early_percent,over_340_left_percent,20_to_340_left_percent', file=out)
    for n in sorted(G, key=lambda n: ms(T[n])):
        t = col(n, 'tetrises'); d = less(n, 'record') if n != 'record' else (0, 0); q = luck.stat([x - y for x, y in zip(t, col('record', 'tetrises'))]) if n != 'record' else (0, 0); left = [1000 - x if e else -1 for x, e in zip(col(n, 'pieces'), col(n, 'topped'))]
        print(n, f'{ms(T[n]):.4f}', sum(x < 1.3 * min(T[n]) for x in T[n]), f'{price(n):.6g}', *(f'{x:.3f}' for x in (*luck.stat(luck.less(t, col(n, 'luck'))[0]), *luck.stat(t), *d, *q)), f"{400 * sum(t) / sum(col(n, 'lines')):.2f}", f"{luck.stat(col(n, 'nes'))[0] / 1200:.2f}", f"{100 * luck.stat(col(n, 'topped'))[0]:.2f}", f'{100 * sum(x > 340 for x in left) / 2048:.2f}', f'{100 * sum(20 <= x <= 340 for x in left) / 2048:.2f}', sep=',', file=out)
    fast = [n for n in G if n[:4] == 'fast']
    for f in fast:
        r = next(n for n in G if n.startswith(f.split()[1] + ' ')); d, e = less(f, r); print(f'{f} less {r}: luck out {d:+.3f} +/- {e:.3f}')
    d, e = less('four', 'twice'); print(f'four less twice: {d:+.3f} +/- {e:.3f}')
    with gzip.open(A[0] + '/races.csv.gz', 'wt') as f:
        c = list(next(iter(G['greedy'].values()))); f.write('setting,' + ','.join(c) + '\n'); [f.write(f'{n},' + ','.join(G[n][k][x] for x in c) + '\n') for n in G if n != 'record' for k in keys]
