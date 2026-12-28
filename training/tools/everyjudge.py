"""An every-rate network at the app's size with the app's search (three landings, one piece ahead, every reply, no pruner): the price that gives a Tetris rate, then its lives by replay.

usage: python3 tools/everyjudge.py WORK MODEL RATE LOW HIGH [LEVELS]     LOW and HIGH in Tetrises a top-out, around the price. SEEDS (171 to 178)
Prices are read from six plays of 2 million pieces on seed 170, evenly spaced in the log, and lives from the seeds. WORK/RATE-prices.csv and WORK/RATE.csv. HIGH=1 is for the 10,000-piece dial (3 to 60,000, .997).
LOOKS is pieces a price (2000000). ONLY=prices stops there. Finished pieces of work are kept, so rerun the same line to carry on."""
import csv, os, subprocess, sys
from pathlib import Path
import numpy as np
os.chdir(Path(__file__).resolve().parent.parent)
work, model, rate, low, high, *levels = sys.argv[1:]; work = Path(work).resolve(); model = str(Path(model).resolve()); work.mkdir(parents=True, exist_ok=True); low, high = float(low), float(high); up = 'HIGH' in os.environ
env = {**os.environ, 'WIDTH': '16', 'SPATIAL': '1', 'DELTA': '2', 'TIMES': '10,20,10,10', 'WORK': str(work / 'pieces'), 'LEVELS': levels[0] if levels else '-13,-10,-7,-4',
       'FLAGS': '-DROWF=24 -DCOLF=16 -DHID=64 -DSTART=-10 -DFAST=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1 -DSWIFT=2 -DREBORN=1 ' + ('-DDISCOUNT=.997 -DDIAL=64 -DDIAL_LOW=3600. -DDIAL_HIGH=72000000.' if up else '-DDISCOUNT=.99 -DDIAL=64 -DDIAL_LOW=1200*30. -DDIAL_HIGH=1200*1e8')}
def run(out, price, **more): subprocess.run([sys.executable, 'tools/searchlives.py', out, model, repr(price * 1200), '3@-99' ], env={**env, **more}, check=True)
P = np.geomspace(low, high, 6); rows = []
for i, p in enumerate(P):
    f = work / f'{rate}-price-{i}.csv'
    if not f.exists(): run(f, float(p), SEEDS='170', ONLY='play', PIECES=os.environ.get('LOOKS', '2000000'))
    r = next(csv.DictReader(f.open())); rows.append((float(p), float(r['tetris_rate_pct']), int(r['spells'])))
with (work / f'{rate}-prices.csv').open('w') as f: f.write('price,tetris_rate_pct,spells\n' + ''.join(f'{p:.0f},{r},{s}\n' for p, r, s in rows))
c = np.polyfit(np.log(P), [r for _, r, _ in rows], 2) # a smooth curve through the six
g = np.geomspace(low, high, 4001); y = np.polyval(c, np.log(g)); want = float(rate); print(*rows, sep='\n')
assert y.min() <= want <= y.max(), 'rate not reached'
price = float(g[np.abs(y - want).argmin()]); print('price', round(price), flush=True)
if os.environ.get('ONLY') == 'prices': sys.exit()
run(work / f'{rate}.csv', price, SEEDS=os.environ.get('SEEDS', '171,172,173,174,175,176,177,178'))
