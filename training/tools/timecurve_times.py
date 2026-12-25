"""Time a move of every player on the time curve, on one machine, one job at a time, in turns: python3 tools/timecurve_times.py CURVE_DIR LOOK_DIR WORK > times.csv
Races 0-15 of block 60. ms a move by race.c's own clock, or src/lookrace.c's for the look. More turns for the short ones. Prints name,ms for each run: tools/timecurve.py takes the median of those within 1.3 of the fastest, as this kind of machine has two speeds."""
import os, re, subprocess, sys
C, L, W = map(os.path.abspath, sys.argv[1:4]); os.makedirs(W, exist_ok=True); os.chdir(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); T = os.getcwd()
F = '-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DEXPECT=1 -DTETRIS_ONLY=1 -DSWIFT=2 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DRACE_H=340 -DWIDTH=16 -DMORE_ON_HOLES=1 '
base = dict(x.split('=', 1) for x in subprocess.run(['bash', '-c', '. tools/recordplayer.env; . tools/together.env; env'], capture_output=True, text=True, check=True).stdout.splitlines() if '=' in x); base.pop('LOOK', None)
record, fast = base['RECORD_NET'], T + '/results/fast-teach/taught-2.bin'; P = {}
def add(name, turns, r, m, p, hp, k, hk, net=record, ways=1024): P[name] = (turns, f'-DREPLIES={r} -DMEMO={m} -DWAYS={ways}', net, {'PRICE': p, 'HOLES_PRICE': hp, 'PRUNE': '99,' + k, 'HOLES_KEEP': hk})
add('fast0.04', 24, 3, 18, '.1851', '.1851', '.7431', '.7164', fast, 2048); add('fast0.1', 24, 3, 18, '.02165', '.02165', '.7376', '.7309', fast, 2048)
add('usual', 12, 3, 18, '.000425', '.00028', '.7368', '.8336')
for l in re.search(r'export SETTINGS="(.*?)"', open('tools/timecurve.sh').read(), re.S)[1].splitlines(): n, *v = l.split(); add(n, {'t0.2': 24, 't0.4': 24, 't2.4': 8, 't6': 4, 't20': 2, 'tlook': 2}[n], *v)
for n, (_, f, *_) in P.items(): subprocess.run(['gcc', *(F + f).split(), 'src/race.c', '-lm', '-o', f'{W}/{n}'], check=True)
def run(n):
    e = {**base, 'RACES': '0-15'}
    if n == 'look':
        o = subprocess.run([L + '/play20', '60', '60', record], env={**e, 'LOOK': '0.130007,-1.2667,1.898,-2.23922'}, capture_output=True, text=True, check=True).stdout.splitlines()[1:]; o = [x.split(',') for x in o]; return 1000 * sum(float(x[11]) for x in o) / sum(int(x[6]) for x in o)
    _, _, net, v = P[n]; return float(re.search(r'([\d.]+) us', subprocess.run([f'{W}/{n}', '60', '60', net], env={**e, **v}, capture_output=True, text=True, check=True).stderr)[1]) / 1000
turns = {**{n: v[0] for n, v in P.items()}, 'look': 2}; most = max(turns.values())
for i in range(most):
    for n, t in turns.items():
        if i * t // most != (i - 1) * t // most: print(f'{n},{run(n):.4f}', flush=True)
