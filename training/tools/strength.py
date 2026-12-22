"""Tetrises a life in the game of fixed difficulty (src/mode.c, rank design, one fixed judge), for the best-possible frontier.

usage: python3 tools/strength.py OUT.csv STRENGTH,... NAME=TOOL:MODEL:PRICE [...]

TOOL is a build of mode.c in the network's shape. JUDGE_LIB and JUDGE are the judge's library and network.
GAMES (400) lives each, PER (25) to a seed from FIRST (20001), split over WORKERS (4). Every life is played to its end, so
nothing is cut short. tetris_rate_pct is Tetris lines over lines cleared, and pct_of_max is normal scoring over 120 a piece.
95% intervals treat lives as independent. One row a player and strength; a rerun replaces it."""
import csv, hashlib, math, os, statistics, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
env = os.environ; games, first, per = int(env.get('GAMES', 400)), int(env.get('FIRST', 20001)), int(env.get('PER', 25)); out = Path(sys.argv[1])
jobs = [(p.split('=', 1)[0], *p.split('=', 1)[1].split(':'), float(s), first + k) for s in sys.argv[2].split(',') for p in sys.argv[3:] for k in range(games // per)]
def play(job):
    name, tool, model, price, s, seed = job
    key = hashlib.sha256('|'.join([*(hashlib.sha256(Path(f).read_bytes()).hexdigest() for f in (tool, env['JUDGE_LIB'], env['JUDGE'], model)), price, str(s), str(seed), env.get('SEARCH', ''), env.get('SEARCH_ABOVE', ''), *([str(per)] if per != 25 else [])]).encode()).hexdigest()[:24]
    f = cache / f'{key}.csv' # so a stopped call loses only the seeds being played
    if f.exists(): r = f.read_text()
    else: r = subprocess.run([tool, env['JUDGE_LIB'], env['JUDGE'], model, str(s), str(seed), '1000000000000', str(per)], text=True, capture_output=True, check=True, env={**env, 'PRICE': price, 'DESIGN': 'rank', 'CLEARS': '1'}).stdout; t = f.with_suffix('.tmp'); t.write_text(r); t.replace(f)
    return name, s, price, [(int(q[3]), int(q[4]), *map(int, q[29:])) for q in (l.split(',') for l in r.split())]
got = {}; cache = Path('runs-live/strength-cache'); cache.mkdir(parents=True, exist_ok=True)
with ThreadPoolExecutor(int(env.get('WORKERS', 4))) as pool:
    for name, s, price, lives in pool.map(play, jobs): got.setdefault((name, s, price), []).extend(lives)
rows = {(r['player'], float(r['strength'])): r for r in csv.DictReader(out.open())} if out.exists() else {}
for (name, s, price), g in got.items():
    n, t = [q[0] for q in g], [q[1] for q in g]; row = dict(player=name, strength=s, price=price, lives=len(g))
    for key, v in (('tetrises_per_life', t), ('pieces_per_life', n)):
        m = statistics.mean(v); e = statistics.stdev(v) / math.sqrt(len(v)) / m if m else 0
        row.update({key: f'{m:.5g}', key + '_low': f'{m * math.exp(-1.96 * e):.5g}', key + '_high': f'{m * math.exp(1.96 * e):.5g}'})
    if len(g[0]) > 2: # a build of mode.c that prints the other line clears
        lines = [sum(k * q[i] for q in g) for i, k in ((2, 1), (3, 2), (4, 3), (1, 4))]; points = sum(p * sum(q[i] for q in g) for i, p in ((2, 40), (3, 100), (4, 300), (1, 1200)))
        row['tetris_rate_pct'] = f'{100 * lines[3] / sum(lines):.2f}'; row['pct_of_max'] = f'{100 * points / (120 * sum(n)):.2f}'
    rows[name, s] = row; print(*row.values(), flush=True)
rows = [rows[k] for k in sorted(rows, key=lambda k: k[1])]
keys = list(dict.fromkeys(k for r in rows for k in r))
with out.open('w', newline='') as f: w = csv.DictWriter(f, keys, lineterminator='\n'); w.writeheader(); w.writerows(rows)
