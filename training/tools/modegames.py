"""Many games of fixed difficulty for the game-mode study: src/mode.c over players and strengths. Resumable.

usage: python3 tools/modegames.py DIR BIN JUDGE.so JUDGE.bin [GAMES [PIECES [WORKERS]]]

BIN holds mode.c built as zen100, zen500, hand, both and bothrc. DIR/PLAYER.csv gets strength,game,pieces,tetrises,
died for each game, 25 games at a time, until GAMES (400) or PIECES (3000000) for that player and strength."""
import os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
out, tools, judge = Path(sys.argv[1]), Path(sys.argv[2]), sys.argv[3:5]
GAMES, PIECES, WORKERS = (int(x) for x in (sys.argv[5:] + ['400', '3000000', '2'][len(sys.argv) - 5:]))
M = Path('models'); WEAK = tools / '../weak'; ALL = [0, .1, .2, .3, .4, .5, .6, .7, .8, .9, .99]; HARD = ALL[3:]
z = lambda e: ('zen100', M / 'zen-countdown-100.bin', {'LAPSE': e}, ALL)
PLAYERS = {'points 100, 10% slips': z('.1'), 'points 100, 3% slips': z('.03'), 'points 100, 1% slips': z('.01'), 'points 100': z('0'),
  'points 500': ('zen500', M / 'zen-countdown-500.bin', {}, ALL),
  'BCTS, 3% slips': ('hand', '1', {'LAPSE': '.03'}, ALL), 'BCTS, 1% slips': ('hand', '1', {'LAPSE': '.01'}, ALL),
  'price 1e7, 10% slips': ('bothrc', M / 'both-rc-1e7.bin', {'PRICE': '1e7', 'LAPSE': '.1'}, ALL),
  'price 1e7, 3% slips': ('bothrc', M / 'both-rc-1e7.bin', {'PRICE': '1e7', 'LAPSE': '.03'}, ALL),
  'price 1e7, 1% slips': ('bothrc', M / 'both-rc-1e7.bin', {'PRICE': '1e7', 'LAPSE': '.01'}, ALL),
  'Tetrises 15000': ('both', M / 'tetris-15000-1.bin', {'PRICE': '1.8e7'}, HARD),
  'price 1e7': ('bothrc', M / 'both-rc-1e7.bin', {'PRICE': '1e7'}, HARD),
  'price 3e7': ('bothrc', M / 'both-rc-3e7.bin', {'PRICE': '3e7'}, HARD),
  'price 3e7 + look-ahead': ('bothrc', M / 'both-rc-3e7.bin', {'PRICE': '3e7', 'SEARCH': '3', 'SEARCH_ABOVE': '-10'}, HARD)}
for m in sorted(WEAK.glob('model-5-*.bin'), key=lambda p: int(p.stem.split('-')[2])):
    PLAYERS[f"early training {m.stem.split('-')[2]}s"] = ('both', m, {'PRICE': '1e6'}, ALL)
if os.environ.get('ONLY'): PLAYERS = {k: v for k, v in PLAYERS.items() if os.environ['ONLY'] in k}
out.mkdir(exist_ok=True); done = {}
for f in out.glob('*.csv'):
    for r in f.read_text().split('\n')[1:]:
        if r: s, g, n, _, _ = r.split(','); x = done.setdefault((f.stem, float(s)), [0, 0]); x[0] += 1; x[1] += int(n)
def play(name, s, chunk):
    x = done.setdefault((name, float(s)), [0, 0])
    if x[0] >= min(GAMES, 25 * (chunk + 1)) or x[1] >= PIECES: return
    tool, model, env, _ = PLAYERS[name]
    r = subprocess.run([tools / tool, *judge, model, str(s), str(3000 + chunk), '600000', '25'], text=True, capture_output=True, env={**os.environ, **env}, check=True).stdout.split()
    rows = [l.split(',') for l in r]; f = out / f'{name}.csv'; new = not f.exists()
    with open(f, 'a') as h: # one write each, so a restart never finds half a chunk
        h.write(('strength,game,pieces,tetrises,died\n' if new else '') + ''.join(f'{s},{25 * chunk + i},{q[3]},{q[4]},{q[5]}\n' for i, q in enumerate(rows)))
    x[0] += len(rows); x[1] += sum(int(q[3]) for q in rows)
    if x[0] < 25 * (chunk + 1): x[0] = 25 * (chunk + 1)
with ThreadPoolExecutor(WORKERS) as pool:
    for chunk in range(GAMES // 25): # everyone gets a few games first
        list(pool.map(lambda j: play(*j, chunk), [(n, s) for n, p in PLAYERS.items() for s in p[3]]))
        print('chunk', chunk, flush=True)
