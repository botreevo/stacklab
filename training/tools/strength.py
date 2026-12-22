"""Tetrises a life in the game of fixed difficulty (src/mode.c, rank design, one fixed judge), for the best-possible frontier.

usage: python3 tools/strength.py OUT.csv STRENGTH,... NAME=TOOL:MODEL:PRICE [...]

TOOL is a build of mode.c in the network's shape. JUDGE_LIB and JUDGE are the judge's library and network.
GAMES (400) lives each, 25 to a seed from FIRST (20001), split over WORKERS (4). Every life is played to its end, so
nothing is cut short. 95% intervals treat lives as independent. One row a player and strength; a rerun replaces it."""
import csv, math, os, statistics, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
env = os.environ; games, first = int(env.get('GAMES', 400)), int(env.get('FIRST', 20001)); out = Path(sys.argv[1])
jobs = [(p.split('=', 1)[0], *p.split('=', 1)[1].split(':'), float(s), first + k) for s in sys.argv[2].split(',') for p in sys.argv[3:] for k in range(games // 25)]
def play(job):
    name, tool, model, price, s, seed = job
    r = subprocess.run([tool, env['JUDGE_LIB'], env['JUDGE'], model, str(s), str(seed), '1000000000000', '25'], text=True, capture_output=True, check=True, env={**env, 'PRICE': price, 'DESIGN': 'rank'}).stdout
    return name, s, price, [(int(q[3]), int(q[4])) for q in (l.split(',') for l in r.split())]
got = {}
with ThreadPoolExecutor(int(env.get('WORKERS', 4))) as pool:
    for name, s, price, lives in pool.map(play, jobs): got.setdefault((name, s, price), []).extend(lives)
rows = {(r['player'], float(r['strength'])): r for r in csv.DictReader(out.open())} if out.exists() else {}
for (name, s, price), g in got.items():
    n, t = [x for x, _ in g], [x for _, x in g]; row = dict(player=name, strength=s, price=price, lives=len(g))
    for key, v in (('tetrises_per_life', t), ('pieces_per_life', n)):
        m = statistics.mean(v); e = statistics.stdev(v) / math.sqrt(len(v)) / m if m else 0
        row.update({key: f'{m:.5g}', key + '_low': f'{m * math.exp(-1.96 * e):.5g}', key + '_high': f'{m * math.exp(1.96 * e):.5g}'})
    row['tetris_pct'] = f'{1000 * sum(t) / sum(n):.2f}'; rows[name, s] = row; print(*row.values(), flush=True)
rows = [rows[k] for k in sorted(rows, key=lambda k: k[1])]
with out.open('w', newline='') as f: w = csv.DictWriter(f, rows[0].keys(), lineterminator='\n'); w.writeheader(); w.writerows(rows)
