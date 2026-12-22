"""How long a survivor (src/live.c) lives, from replays of its risky moments. Minutes, not hours, when deaths are rare.

usage: [SEARCH=3 SEARCH_ABOVE=x ...] python3 tools/raredeaths.py OUT.csv NAME=MODEL [NAME=MODEL ...]

Ordinary greedy play is cut into spells that start when the safest landing's log risk rises above a level that about
1% of moves reach, and end 1 below it. Then: how often does a spell reach 3 higher, how often do those reach 3
higher again, and how often do those die, each on fresh pieces? Deaths a piece is the product. The levels are each
network's own, so badly calibrated networks can be compared, but a stage nothing reaches gives no answer.

It's unbiased for play with ordinary pieces, whatever the network was trained on. rel_se combines the stages' errors,
counted by starting board. Later stages start from boards that share ancestors, which it ignores, so treat the
interval as a little narrow and confirm a chosen player in ordinary play. Below the first level, play is greedy
by definition: SEARCH_ABOVE must not be under it (raises an error).
SEED (1) sets the pieces, PIECES (1000000) the ordinary play, TIMES (10,40,80) the plays a board at each stage.
WIDTH, SPATIAL, DELTA and FLAGS as in tools/lifetimes.py; FLAGS defaults to -DSTART=-10. One core a network."""
import csv, math, os, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
env = os.environ; seed = int(env.get('SEED', 1)); pieces = env.get('PIECES', '1000000'); times = env.get('TIMES', '10,40,80').split(',')
shape = [f'{k}={env[k]}' for k in ('WIDTH', 'SPATIAL', 'DELTA') if k in env]; flags = env.get('FLAGS', '-DSTART=-10').replace('-DLONG_CYCLE=1', '')
build = Path('runs-live') / ('build-doom' + ''.join(x if x.isalnum() else '-' for x in ''.join(shape) + flags))
subprocess.run(['make', '-s', 'ARCH=native', 'CAP=1', *shape, f'BUILD={build}', f'CFLAGS={flags} -DLONG_CYCLE=1', f'{build}/doom'], check=True)
def doom(*a, **more): return subprocess.check_output([build / 'doom', *map(str, a)], text=True, env={**env, **more})
def judge(p):
    name, model = p.split('=', 1)
    with tempfile.TemporaryDirectory() as tmp:
        table = [list(map(int, x.split(','))) for x in doom('levels', model, seed + 500, 300000).split()]
        base = next(r[0] for r in table if r[2] <= .015 * r[1])
        f = Path(tmp) / 'spells'; doom('spells', model, seed + 600, pieces, base, f)
        starts = f.read_text().splitlines(); rate = len(starts) / int(pieces); var = 1 / max(1, len(starts)); shown = []
        for k, up in enumerate((base + 3, base + 6, None)):
            to = Path(tmp) / f's{k}'
            out = doom('replay', model, f, base, times[k], 1000 * seed + k, **({'UP': str(up), 'OUT': str(to)} if up is not None else {}))
            p = [int(r.split(',')[2]) / int(times[k]) for r in out.split()]; m = sum(p) / len(p); rate *= m; shown.append(f'{sum(p) * int(times[k]):.0f}/{len(p) * int(times[k])}')
            if not m: return dict(player=name, level=base, deaths_per_piece='', pieces_per_life='', low='', high='', rel_se='', stages=' '.join(shown))
            var += (sum((x - m) ** 2 for x in p) / len(p)) / len(p) / m ** 2
            if up is None: break
            boards = to.read_text().splitlines(); step = max(1, len(boards) // 500); f.write_text('\n'.join(boards[::step]) + '\n')
    se = math.sqrt(var)
    return dict(player=name, level=base, deaths_per_piece=f'{rate:.3g}', pieces_per_life=round(1 / rate), low=round(math.exp(-1.96 * se) / rate), high=round(math.exp(1.96 * se) / rate), rel_se=round(se, 3), stages=' '.join(shown))
with ThreadPoolExecutor(int(env.get('WORKERS', os.cpu_count()))) as pool: new = list(pool.map(judge, sys.argv[2:]))
out = Path(sys.argv[1]); rows = {r['player']: r for r in csv.DictReader(out.open())} if out.exists() else {}
rows.update({r['player']: r for r in new})
with out.open('w', newline='') as f: w = csv.DictWriter(f, new[0].keys(), lineterminator='\n'); w.writeheader(); w.writerows(rows.values())
for r in new: print(*r.values())
