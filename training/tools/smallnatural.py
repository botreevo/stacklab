"""The smallest 40% endless network at its natural speed and with its usual search, for "How small can the 40% endless network be?" (PLAN.md).

usage: python3 tools/smallnatural.py WORK set | times | direct | lives      in that order. Rerun to resume.
set finds each player's price for a 40% Tetris rate, 2M pieces of play seed 61, and the line that 3% of moves pass. times: six rounds in turns on one
idle core. direct: 400 streams of a million pieces without search, deaths counted. lives: replays on seeds 71 and 72 with the search, by searchlives.py."""
import csv, json, math, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
os.chdir(Path(__file__).parent.parent); W = Path(sys.argv[1]).resolve(); W.mkdir(parents=True, exist_ok=True); step = sys.argv[2]
model = 'models/tetris-s8-12-8-32-steady40-111-short.bin'; own = 178181015; levels = '-10.5,-8,-6,-3.5'
flags = '-DROWF=12 -DCOLF=8 -DHID=32 -DSTART=-10 -DFAST=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1 -DSWIFT=2 -DPRUNED=1'
shape = dict(WIDTH='8', SPATIAL='1', DELTA='2'); prune = dict(PRUNE_MASS='.9', PRUNE_BELOW='-6', PRUNER_NET=str(Path('models/pruner/endless-steady40-54-by-losses-1.net').resolve()))
subprocess.run(['make', '-s', 'ARCH=native', 'CAP=1', *(f'{k}={v}' for k, v in shape.items()), f'BUILD={W}/build', f'CFLAGS={flags} -DLONG_CYCLE=1', f'{W}/build/doomboth'], check=True)
def play(seed, pieces, price, line=None, core=None):
    e = {**os.environ, **prune, 'PRICE': repr(price), 'TIMED': '1', **({} if line is None else {'SEARCH': '3', 'SEARCH_ABOVE': str(line), 'SEARCHED': '1'})}
    f = W / f'spells{seed}'; r = subprocess.run([*(['taskset', '-c', str(core)] if core is not None else []), f'{W}/build/doomboth', 'spells', model, str(seed), str(pieces), '0', str(f)], capture_output=True, text=True, check=True, env=e); f.unlink()
    n, died, tet, lines = map(int, r.stdout.split(',')); sec, share, _ = map(float, r.stderr.split(',')); return n, died, tet, lines, sec, share
def total(line, price, seed=61, pieces=2000000):
    with ThreadPoolExecutor(4) as p: got = list(p.map(lambda i: play(seed * 1000 + i, pieces // 8, price, line), range(8)))
    n, died, tet, lines = (sum(x[i] for x in got) for i in range(4)); return 400 * tet / lines, 100 * sum(x[5] for x in got) / 8, died
S = W / 'natural-settings.json'
if step == 'set':
    out = {}
    for name, line in ('natural', None), ('usual', -10.):
        tried = []; x = 0.; share = 0
        for _ in range(12):
            rate, share, died = total(line, own * math.exp(x)); tried.append((x, rate)); print(name, line, round(math.exp(x), 4), f'{rate:.2f}% {share:.2f}% searched, {died} deaths', flush=True)
            fine = line is None or 2 <= share <= 4
            if abs(rate - 40) < .2 and fine: break
            if not fine: line = round(line + (.7 if share > 4 else -.7), 2)
            x += (rate - 40) / 3.
        else: sys.exit(f'{name}: no setting found')
        out[name] = dict(line=line, factor=round(math.exp(x), 6), rate=round(rate, 3), searched=round(share, 3))
    S.write_text(json.dumps(out)); print(out); sys.exit()
s = json.loads(S.read_text())
if step == 'times':
    got = {}
    for r in range(6):
        for name in (('natural', 'usual'), ('usual', 'natural'))[r % 2]:
            n, _, _, _, sec, _ = play(900 + r, 500000, own * s[name]['factor'], s[name]['line'], 0); got.setdefault(name, []).append(1e6 * sec / n)
    with open(W / 'natural-times.csv', 'w') as f:
        f.write('player,round,us_a_move\n'); [f.write(f'{k},{i + 1},{t:.2f}\n') for k, v in got.items() for i, t in enumerate(v)]
    for k, v in got.items(): print(k, round(sum(v) / 6, 2), [round(t, 1) for t in v])
if step == 'direct':
    O = W / 'natural-direct.csv'; O.exists() or O.write_text('stream,pieces,deaths,tetrises,lines\n'); have = {r['stream'] for r in csv.DictReader(O.open())}
    def one(i):
        g = play(7100000 + i, 1000000, own * s['natural']['factor'])
        with O.open('a') as f: f.write(f'{7100000 + i},{g[0]},{g[1]},{g[2]},{g[3]}\n')
    with ThreadPoolExecutor(4) as p: list(p.map(one, [i for i in range(400) if str(7100000 + i) not in have]))
    t = [sum(int(r[k]) for r in csv.DictReader(O.open())) for k in ('pieces', 'deaths', 'tetrises', 'lines')]; print(t, 'Tetrises a life', t[2] / max(1, t[1]), 'rate', 400 * t[2] / t[3])
if step == 'lives':
    u = s['usual']; subprocess.run([sys.executable, 'tools/searchlives.py', str(W / 'lives-s8-usual.csv'), model, str(own), f"3@{u['line']}*{u['factor']}"], check=True,
        env={**os.environ, **shape, **prune, 'FLAGS': flags, 'LEVELS': levels, 'SEEDS': '71,72', 'TIMES': '10,20,10,10', 'WORK': str(W / 'work-usual')})
