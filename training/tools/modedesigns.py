"""Games against each way of dealing harder pieces (src/designs.h), for the game-mode frontier. Resumable.

usage: python3 tools/modedesigns.py DIR BIN JUDGE.so [GAMES [PIECES [WORKERS]]]    DESIGNS=rank,size to pick some

BIN comes from tools/modebuild.sh. DIR/DESIGN/PLAYER.csv gets every column mode.c prints, 25 games at a time, until GAMES (100) or PIECES (1500000) for that player and strength."""
import os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
out, tools, judge = Path(sys.argv[1]), Path(sys.argv[2]), sys.argv[3]
GAMES, PIECES, WORKERS = (int(x) for x in (sys.argv[4:] + ['100', '1500000', '2'][len(sys.argv) - 4:]))
M = Path('models'); z = lambda e: ('zen100', M / 'zen-countdown-100.bin', {'LAPSE': e}); rc = lambda p, e='0': ('bothrc', M / f'both-rc-{p}.bin', {'PRICE': p, 'LAPSE': e})
near = lambda p, how='near': (p[0], p[1], {**p[2], 'MISTAKE': how}) # see MISTAKE in mode.c
PLAYERS = {'points 100, 3% slips': z('.03'), 'points 100, 1% slips': z('.01'), 'points 100': z('0'), 'points 500': ('zen500', M / 'zen-countdown-500.bin', {}),
  'price 1e7, 5% slips': rc('1e7', '.05'), 'price 1e7, 4% slips': rc('1e7', '.04'), 'price 1e7, 3% slips': rc('1e7', '.03'), 'price 1e7, 1% slips': rc('1e7', '.01'), 'price 3e7': rc('3e7'),
  'BCTS, 1% slips': ('hand', '1', {'LAPSE': '.01'}), 'points 100, 3% near misses': near(z('.03')), 'price 1e7, 3% near misses': near(rc('1e7', '.03')),
  'price 1e7, 10% lesser choices': near(rc('1e7', '.1'), 'lesser'), 'price 1e7, 0.1% slips': rc('1e7', '.001'), 'price 1e7, 0.05% slips': rc('1e7', '.0005'), 'price 1e7, 0.02% slips': rc('1e7', '.0002'), 'price 1e8': rc('1e8'), 'Tetrises 500000': ('tetrisrc', M / 'tetris-rc-next-500000-1.bin', {'PRICE': '6e8'}), 'Tetrises 15000': ('tetrisband', M / 'tetris-15000-1.bin', {'PRICE': '1.8e7'}), 'Tetrises 50000': ('tetrisband', M / 'tetris-50000-1.bin', {'PRICE': '6e7'}),
  'Tetrises 150000': ('tetrisband', M / 'tetris-150000-1.bin', {'PRICE': '1.8e8'})}
SURE = ('price 3e7', 'price 1e8', 'Tetrises 15000', 'Tetrises 50000', 'Tetrises 150000', 'Tetrises 500000', 'price 1e7, 0.1% slips', 'price 1e7, 0.05% slips', 'price 1e7, 0.02% slips') # these live too long to play ordinary games here
STRENGTHS = {'normal': [0], 'rank': [.14, .29, .41, .58], 'rank-large': [.14, .29, .41, .58], 'rank-tetris': [.1, .2, .3, .4, .5, .6], 'size': [.02, .05, .1, .17, .3, .5],
  'snakes': [.05, .1, .2, .3, .4, .5], 'drought': [.2, .4, .6, .8, .9], 'repeat': [.1, .2, .3, .4, .5, .6],
  'bursts': [.3, .5, .7, .9, 1], 'floor': [.2, .35, .5, .65, .8]}
names = os.environ.get('DESIGNS', 'normal,rank').split(','); done = {}
for f in out.glob('*/*.csv'):
    for r in f.read_text().split('\n'):
        if r: q = r.split(','); x = done.setdefault((f.parent.name, f.stem, float(q[0])), [0, 0]); x[0] += 1; x[1] += int(q[3])
def play(design, name, s, chunk):
    x = done.setdefault((design, name, float(s)), [0, 0])
    if x[0] >= 25 * (chunk + 1) or x[1] >= PIECES: return
    tool, model, env = PLAYERS[name]; e = {**os.environ, **env, 'DESIGN': design.split('-')[0].replace('normal', 'rank'), 'JUDGE_PRICE': '3e8'}
    j = {'rank-tetris': [tools / 'judgeboth.so', M / 'both-rc-3e8.bin'], 'rank-large': [tools / 'judgerc.so', M / 'survive-rc-bank-1.bin']}.get(design, [judge, M / 'survive-long-1.bin'])
    r = subprocess.run([tools / tool, *j, model, str(s), str(5000 + chunk), '600000', '25'], text=True, capture_output=True, env=e, check=True).stdout
    f = out / design / f'{name}.csv'; f.parent.mkdir(parents=True, exist_ok=True)
    with open(f, 'a') as h: h.write(r)
    x[0] = 25 * (chunk + 1); x[1] += sum(int(l.split(',')[3]) for l in r.split())
with ThreadPoolExecutor(WORKERS) as pool:
    for slow in (False, True): # everyone who loses quickly first
        for chunk in range(GAMES // 25):
            jobs = [(d, n, s) for d in names for n in PLAYERS for s in STRENGTHS[d] if (n in SURE) == slow and not (slow and d == 'normal')]
            list(pool.map(lambda j: play(*j, chunk), sorted(jobs, key=lambda j: -j[2])))
            print('slow' if slow else 'quick', 'chunk', chunk, flush=True)
