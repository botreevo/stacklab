"""Points per life, and how lines are cleared, in continuous play.

usage: python3 tools/clears.py OUT PLAYER [PLAYER ...]     PLAYER as in longgames.py: arm:seed:CAP:model.bin[:PLAY_H]

Plays blocks 0-31 (BLOCKS=n for 0 to n-1) with src/clears.c. WIDTH defaults to 32. Writes:
  OUT.csv         one row per player and one per arm: points per piece g, deaths per piece d, points per
                  life g/d, and the percentage of lines cleared four, three, two and one at a time
  OUT-height.csv  the same shares per arm by stack height before the move
Errors on g/d are jackknifed: over blocks for a player, over seeds for an arm.
"""
import csv, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import numpy as np

out = sys.argv[1]; blocks, width = int(os.environ.get('BLOCKS', 32)), os.environ.get('WIDTH', '32')
assert blocks <= 100, 'blocks 100-115 are for final confirmation only'
players = []
for p in sys.argv[2:]:
    arm, seed, cap, model, *h = p.split(':'); play = h[0] if h else cap
    d = Path('runs-long') / f'build-clears-w{width}-c{cap}-p{play}'
    subprocess.run(['make', '-s', 'ARCH=native', f'WIDTH={width}', f'CAP={cap}', f'BUILD={d}', f'CFLAGS=-DPLAY_H={play}', f'{d}/clears'], check=True)
    players.append((arm, seed, cap, play, d / 'clears', model))
def go(job):
    p, b = job
    return np.array([x.split(',') for x in subprocess.check_output([p[4], str(b), p[5]], text=True).splitlines()], int)[:, 1:]
jobs = [(p, b) for p in players for b in range(blocks)]
with ThreadPoolExecutor(int(os.environ.get('WORKERS', os.cpu_count()))) as pool: x = np.array(list(pool.map(go, jobs)))
x = x.reshape(len(players), blocks, 21, 7)       # pieces, points, deaths, singles, doubles, triples, Tetrises

def life(t): return t[..., 1] / t[..., 2]
def jackknife(parts):                            # error of points per life from independent parts
    n = len(parts)
    if n < 2: return float('nan')
    v = life(parts.sum(0) - parts); return ((n - 1) / n * ((v - v.mean()) ** 2).sum()) ** .5
def shares(t):
    lines = t[3:] * np.arange(1, 5); return dict(zip(('single_pct', 'double_pct', 'triple_pct', 'tetris_pct'), np.round(100 * lines / max(lines.sum(), 1), 2)))
def summary(arm, seed, cap, play, t, parts):
    return dict(arm=arm, seed=seed, CAP=cap, PLAY_H=play, pieces=t[0], deaths=t[2], points_per_piece=round(t[1] / t[0], 3),
                deaths_per_million=round(1e6 * t[2] / t[0], 1), points_per_life=round(life(t)), points_per_life_se=round(jackknife(parts)), **shares(t))
rows, heights = [], []
for p, y in zip(players, x): rows.append(summary(*p[:4], y.sum((0, 1)), y.sum(1)))
for arm in dict.fromkeys(p[0] for p in players):
    k = [i for i, p in enumerate(players) if p[0] == arm]; y = x[k]; p = players[k[0]]
    rows.append(summary(arm, 'all', p[2], p[3], y.sum((0, 1, 2)), y.sum((1, 2))))
    for h, t in enumerate(y.sum((0, 1))):
        if t[0]: heights.append(dict(arm=arm, height=h, pieces=t[0], pieces_pct=round(100 * t[0] / y[..., 0].sum(), 3), deaths=t[2],
                                     lines=(t[3:] * np.arange(1, 5)).sum(), points_per_piece=round(t[1] / t[0], 2), **shares(t)))
for name, r in ((out + '.csv', rows), (out + '-height.csv', heights)):
    with open(name, 'w', newline='') as f:
        w = csv.DictWriter(f, r[0].keys(), lineterminator='\n'); w.writeheader(); w.writerows(r)
print(open(out + '.csv').read())
