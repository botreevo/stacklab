"""An endless network without search at about 40 and 60% Tetrises: finds the price that gives each rate, then its lives by replay.

usage: SEEDS=175,176 python3 tools/nosearchlives.py WORK TAG MODEL [parent]

MODEL is a dial from 30 to 100 million Tetrises a life trained with a discount of .99, or with `parent` a network for one price
(40% only). SMALL=1 is for the app's size (16/24/16/64) and not 24/36/24/96. HIGH=1 is for a dial from 3 to 60,000 trained with .997, at 60% only. WORK/TAG-40.csv and TAG-60.csv get a row a seed (tools/searchlives.py). Prices come from play seed 71: 250,000
pieces each, then a million each for the closer look, as half a point of Tetris rate is worth about 7% of the life. Four cores, about a minute a seed and rate.
At 60% top-outs are counted in 12 million pieces of ordinary play a seed: a life is only about 200,000 pieces, and a network whose risk never falls to where replays start
plays every replay to its death (seen with HIGH=1 on 28 December: over three core-hours for part of one seed). Small networks' replays at 40% start from -10, as in tools/ratelives.py."""
import csv, math, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
here = Path(__file__).resolve().parent.parent; work, tag, model = Path(sys.argv[1]).resolve(), sys.argv[2], str(Path(sys.argv[3]).resolve()); parent = len(sys.argv) > 4; work.mkdir(parents=True, exist_ok=True); os.chdir(here)
RATES = {20: (1e7, 1e8, '-12,-10,-7.5,-4'), 30: (1e6, 3e7, '-11,-9,-7,-4'), 50: (1e4, 1e6, '-8.5,-7,-5.5,-3.5')}  # for RATES=20,30,50 in place of 40 and 60, small networks only
small, up = os.environ.get('SMALL'), os.environ.get('HIGH')
flags = ('-DROWF=24 -DCOLF=16 -DHID=64' if small else '-DROWF=36 -DCOLF=24 -DHID=96') + ' -DSTART=-10 -DFAST=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1 -DSWIFT=2 -DPRUNED=1 -DREBORN=1 -DDISCOUNT=.99' + ('7' if up else '') + ('' if parent else ' -DDIAL=64 -DDIAL_LOW=1200*3. -DDIAL_HIGH=1200*6e4' if up else ' -DDIAL=64 -DDIAL_LOW=1200*30. -DDIAL_HIGH=1200*1e8')
shape = ['WIDTH=16' if small else 'WIDTH=24', 'SPATIAL=1', 'DELTA=2']; build = work / ('build-parent' if parent else 'build-high' if up else 'build-dial')
subprocess.run(['make', '-s', 'ARCH=native', 'CAP=1', *shape, f'BUILD={build}', f'CFLAGS={flags} -DLONG_CYCLE=1', f'{build}/both'], check=True)
def rate(price, pieces):
    out = subprocess.run([build / 'both', 'play', model, repr(price * 1200), '71', str(pieces), '1000000'], capture_output=True, text=True, check=True).stdout
    a, b, c, t = map(int, out.strip().splitlines()[-1].split(',')[6:10]); return 400 * t / (a + 2 * b + 3 * c + 4 * t)
for want, low, high, levels in ([(int(r), *RATES[int(r)]) for r in os.environ['RATES'].split(',')] if 'RATES' in os.environ else ((40, 3e5, 3e7, '-10,-8,-6,-3.5' if small else '-13,-10,-7,-4'), (60, 100, 1e5, None))):
    if parent and want == 60: break
    if up and want == 40: continue
    for pieces in (250000, 1000000):
        prices = [low * (high / low) ** (i / 5) for i in range(6)]
        with ThreadPoolExecutor(4) as pool: rates = list(pool.map(lambda p: rate(p, pieces), prices))
        k = [i for i in range(5) if rates[i] >= want >= rates[i + 1]]
        if not k and pieces > 250000: # the short look's bracket can just miss, so look as far again on each side
            low, high = low / (high / low), high * (high / low); prices = [low * (high / low) ** (i / 5) for i in range(6)]
            with ThreadPoolExecutor(4) as pool: rates = list(pool.map(lambda p: rate(p, pieces), prices))
            k = [i for i in range(5) if rates[i] >= want >= rates[i + 1]]
        if not k: sys.exit(f'{tag}: {want}% not reached, {[round(r, 1) for r in rates]}')
        k = k[-1]; low, high = prices[k], prices[k + 1]; price = low * (high / low) ** ((rates[k] - want) / (rates[k] - rates[k + 1]))
    out = work / f'{tag}-{want}.csv'
    if levels is None:
        rows = []
        for seed in map(int, os.environ['SEEDS'].split(',')):
            with ThreadPoolExecutor(4) as pool: got = list(pool.map(lambda i: list(map(int, subprocess.run([build / 'both', 'play', model, repr(price * 1200), str(seed * 1000 + i), '3000000', '1000000'], capture_output=True, text=True, check=True).stdout.strip().splitlines()[-1].split(',')[3:10])), range(4)))
            n, died, _, a, b, c, t = map(sum, zip(*got)); assert died, 'no top-outs'; se = died ** -.5; rows.append(dict(seed=seed, price=repr(price * 1200), pieces=n, top_outs=died, tetris_rate_pct=round(400 * t / (a + 2 * b + 3 * c + 4 * t), 2), tetrises_per_life=round(t / died), low=round(t / died * math.exp(-1.96 * se)), high=round(t / died * math.exp(1.96 * se)), rel_se=round(se, 3)))
        with out.open('w', newline='') as f: w = csv.DictWriter(f, list(rows[0]), lineterminator='\n'); w.writeheader(); w.writerows(rows)
    env = {**os.environ, **dict(s.split('=') for s in shape), 'PRUNE_MASS': '.9', 'PRUNE_BELOW': '0', 'PRUNER_NET': f'{here}/models/pruner/endless-steady40-54-by-losses-1.net', 'TIMES': '10,20,10,10', 'LEVELS': levels, 'WORK': f'{work}/lives', 'FLAGS': flags}
    if levels: subprocess.run([sys.executable, 'tools/searchlives.py', out, model, repr(price * 1200), '3@99'], env=env, check=True, stdout=subprocess.DEVNULL)
    for r in csv.DictReader(out.open()): print(f"{tag} at {want}%, seed {r['seed']}: price {price:.0f}, rate {r['tetris_rate_pct']}%, {r['tetrises_per_life']} Tetrises a life ({r['low']}-{r['high']})", flush=True)
