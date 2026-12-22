"""Tetrises a game for players that search on most or all moves, from replays of their risky moments.

usage: SEARCH=3 SEARCH_ABOVE=-10 python3 tools/searchedlives.py OUT.csv NAME=MODEL:PRICE

tools/raredeaths.py starts its replays where the search starts, which fails when a player's risk is hardly ever that low.
Here the ordinary play is searched too (doomboth.c, SEARCHED=1), so the first level can be anywhere. It is the lowest that
at most 1.5% of moves are above, with at most half of moves above the level 1 below it, where a replay ends. The next two
are 60% and 25% of it. The rate and the deaths seen come from the ordinary play. Without SEARCH, play is greedy.
SEED (1), PIECES (1000000), TIMES (10,40,80), LEVEL_PIECES (100000), shape and FLAGS as in raredeaths.py. One core."""
import csv, math, os, subprocess, sys, tempfile
from pathlib import Path
env = {'SEARCHED': '1', **os.environ}; seed = int(env.get('SEED', 1)); pieces = env.get('PIECES', '1000000'); times = env.get('TIMES', '10,40,80').split(',')
shape = [f'{k}={env[k]}' for k in ('WIDTH', 'SPATIAL', 'DELTA') if k in env]; flags = env['FLAGS']
build = Path(env.get('BUILD', 'runs-live/build-searched')); subprocess.run(['make', '-s', 'ARCH=native', 'CAP=1', *shape, f'BUILD={build}', f'CFLAGS={flags} -DLONG_CYCLE=1', f'{build}/doomboth'], check=True)
name, model = sys.argv[2].split('=', 1); model, price = model.rsplit(':', 1); env['PRICE'] = price
def doom(*a, **more): return subprocess.check_output([build / 'doomboth', *map(str, a)], text=True, env={**env, **more})
with tempfile.TemporaryDirectory() as tmp:
    table = [list(map(int, x.split(','))) for x in doom('levels', model, seed + 500, env.get('LEVEL_PIECES', 100000)).split()]
    base = next(b[0] for a, b in zip(table, table[1:]) if b[2] <= .015 * b[1] and a[2] <= .5 * a[1])
    f = Path(tmp) / 'spells'; n, deaths, tet, lines = map(int, doom('spells', model, seed + 600, pieces, base, f).split(','))
    starts = f.read_text().splitlines(); rate = len(starts) / n; var = 1 / max(1, len(starts)); shown = [str(len(starts))]
    for k, up in enumerate((.6 * base, .25 * base, None)):
        to = Path(tmp) / f's{k}'; out = doom('replay', model, f, base, times[k], 1000 * seed + k, **({'UP': str(up), 'OUT': str(to)} if up is not None else {}))
        p = [int(r.split(',')[2]) / int(times[k]) for r in out.split()]; m = sum(p) / len(p); rate *= m; shown.append(f'{sum(p) * int(times[k]):.0f}/{len(p) * int(times[k])}')
        if not m: raise SystemExit(f'{name}: nothing got through stage {k}: {shown}')
        var += sum((x - m) ** 2 for x in p) / len(p) ** 2 / m ** 2
        if up is not None: boards = to.read_text().splitlines(); f.write_text('\n'.join(boards[::max(1, len(boards) // 500)]) + '\n')
se = math.sqrt(var); per = tet / n; g = lambda z: round(per / rate * math.exp(z * se))
row = dict(player=name, value_of_life=round(float(price) / 1200, 3), search=f"{env['SEARCH']} above {env.get('SEARCH_ABOVE', '-inf')}" if 'SEARCH' in env else 'none', tetris_rate_pct=round(400 * tet / lines, 2),
    tetrises_per_life=g(0), low=g(-1.96), high=g(1.96), pieces_per_life=round(1 / rate), rel_se=round(se, 3), level=base, stages=' '.join(shown), pieces=n, deaths_seen=deaths, deaths_expected=round(n * rate, 1))
out = Path(sys.argv[1])
with out.open('w', newline='') as f: w = csv.DictWriter(f, row, lineterminator='\n'); w.writeheader(); w.writerow(row)
print(*row.values())
