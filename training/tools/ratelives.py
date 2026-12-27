"""How endless networks hold up away from the 40% they learned at: the rate each price on dying gives, then lives by replay at 30, 40 and 50%, without search.

usage: SEEDS=181,182 python3 tools/ratelives.py WORK NAME...    NAME: A to F, the cohort of tools/guide.sh. WORK/NAME-prices.csv and NAME-RATE.csv, a row a seed (tools/searchlives.py)."""
import csv, math, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
here = Path(__file__).resolve().parent.parent; work = Path(sys.argv[1]).resolve(); work.mkdir(parents=True, exist_ok=True); os.chdir(here)
NETS = {}
for l in (here / 'tools/guide.sh').read_text().split('<<N\n')[1].split('\nN')[0].splitlines():
    n, h, r, c, d, price, m = l.split(); NETS[n] = (int(h), int(r), int(c), int(d), float(price), str(here / 'models' / m))
LEVELS = {30: '-14,-11,-8,-4', 40: '-13,-10,-7,-4', 50: '-11,-8.5,-6.5,-4'}; SMALL = {30: '-11,-9,-7,-4', 40: '-10,-8,-6,-3.5', 50: '-8.5,-7,-5.5,-3.5'}
for name in sys.argv[2:]:
    h, r, c, d, own, model = NETS[name]; swift = 2 if c else 1
    flags = f'-DROWF={r} -DCOLF={c} -DHID={d} -DSTART=-10 -DFAST=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1 -DSWIFT={swift} -DPRUNED=1 -DREBORN=1 -DDISCOUNT=.99'
    shape = [f'WIDTH={h}', 'SPATIAL=1', 'DELTA=2']; build = work / f'build-{name}'
    subprocess.run(['make', '-s', 'ARCH=native', 'CAP=1', *shape, f'BUILD={build}', f'CFLAGS={flags} -DLONG_CYCLE=1', f'{build}/both'], check=True)
    def rate(k):
        out = subprocess.run([build / 'both', 'play', model, repr(own * k), '71', '1000000', '1000000'], capture_output=True, text=True, check=True).stdout.strip().splitlines()[-1].split(',')
        a, b, t3, t = map(int, out[6:10]); return k, int(out[4]), 400 * t / (a + 2 * b + 3 * t3 + 4 * t), t
    table = work / f'{name}-prices.csv'
    if not table.exists():
        with ThreadPoolExecutor(4) as pool: rows = list(pool.map(rate, [100, 30, 10, 5.5, 3, 1.7, 1, .5, .25, .12, .05, .02, .005, .001]))
        table.write_text('times_own_price,died_in_a_million,rate_pct,tricks\n' + ''.join(f'{k},{x},{y:.2f},{z}\n' for k, x, y, z in rows))
    rows = [(float(q['times_own_price']), float(q['rate_pct'])) for q in csv.DictReader(table.open())]; print(name, [f'{k:g}x {y:.1f}%' for k, y in rows], flush=True)
    for want in (30, 40, 50):
        at = [i for i in range(len(rows) - 1) if rows[i][1] <= want <= rows[i + 1][1]]
        if not at: print(name, want, 'not reached', flush=True); continue
        (k0, y0), (k1, y1) = rows[at[-1]], rows[at[-1] + 1]; k = k0 * (k1 / k0) ** ((want - y0) / (y1 - y0)); out = work / f'{name}-{want}.csv'
        env = {**os.environ, **dict(s.split('=') for s in shape), 'PRUNE_MASS': '.9', 'PRUNE_BELOW': '0', 'PRUNER_NET': f'{here}/models/pruner/endless-steady40-54-by-losses-1.net', 'TIMES': '10,20,10,10', 'LEVELS': (LEVELS if name in 'ABC' else SMALL)[want], 'WORK': f'{work}/lives-{name}', 'FLAGS': flags}
        subprocess.run([sys.executable, 'tools/searchlives.py', out, model, repr(own * k), '3@99'], env=env, check=True, stdout=subprocess.DEVNULL)
        for q in csv.DictReader(out.open()): print(f"{name} {want}% seed {q['seed']}: {k:.3g} times its price, rate {q['tetris_rate_pct']}%, {q['tetrises_per_life']} a life ({q['low']}-{q['high']}), stages {q['stages']}, {q['core_minutes']} core-min", flush=True)
