"""Tetrises a life against time a move for one endless player (src/both.c) at many search settings, by replays.

usage: WIDTH=24 SPATIAL=1 DELTA=2 FLAGS="..." python3 tools/searchlives.py OUT.csv MODEL PRICE SETTING [SETTING ...]

A setting is KEEP@ABOVE, with +DEPTHxNEXT@DEEP to look further ahead on the riskiest boards and *FACTOR to change the price
on dying: 3@-14.6 keeps 3 landings and looks one piece ahead where the log risk is above -14.6; 3@-14.6+2x3@-12 looks
two ahead, with 3 replies kept, above -12; 3@-16*2 has twice the price. A row a setting and seed is added to OUT.csv as each finishes.

As tools/raredeaths.py, with four stages where it has three: ordinary play is cut into spells that start above -13, and
replayed to -10, on to -7, to -4 and to death. The last step is where nearly all its error came from. A death that jumps
a level counts as a death there. The search is on throughout, so the ordinary play also gives the Tetris rate, the share
of moves searched and the time a move: on busy cores, so compare it only within one run of this tool.
SEEDS (51,52), PIECES (2000000), TIMES (10,20,20,20), WORKERS (all cores), WORK (runs-live/searchlives) for finished
pieces of work, which are never done twice. ONLY=play stops after the ordinary play, STAGES=2 after two stages.
LEVELS (-13,-10,-7,-4) are the log risks where spells start and stages end, for a player that reads risk differently."""
import csv, hashlib, math, os, re, subprocess, sys, time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
env = os.environ; out, model, price, *settings = sys.argv[1:]; Most = 500
Base, *Levels = [float(x) if '.' in x else int(x) for x in env.get('LEVELS', '-13,-10,-7,-4').split(',')]; Levels.append(None)
seeds = [int(x) for x in env.get('SEEDS', '51,52').split(',')]; pieces = int(env.get('PIECES', 2000000)); times = [int(x) for x in env.get('TIMES', '10,20,20,20').split(',')]
workers = int(env.get('WORKERS', os.cpu_count())); shape = [f'{k}={env[k]}' for k in ('WIDTH', 'SPATIAL', 'DELTA') if k in env]; flags = env.get('FLAGS', '-DSTART=-10').replace('-DLONG_CYCLE=1', '')
build = Path('runs-live') / ('build-doom' + ''.join(x if x.isalnum() else '-' for x in ''.join(shape) + flags))
subprocess.run(['make', '-s', 'ARCH=native', 'CAP=1', *shape, f'BUILD={build}', f'CFLAGS={flags} -DLONG_CYCLE=1', f'{build}/doomboth'], check=True)
key = hashlib.sha256(b''.join(Path(p).read_bytes() for p in (build / 'doomboth', model))).hexdigest()[:12]
work = Path(env.get('WORK', 'runs-live/searchlives')) / key; pool = ThreadPoolExecutor(workers)
def parse(s):
    m = re.fullmatch(r'(\d+)@(-?[\d.]+)(?:\+(\d+)x(\d+)@(-?[\d.]+))?(?:\*([\d.]+))?', s); assert m, s
    k, above, depth, nxt, deep, factor = m.groups()
    e = {'SEARCH': k, 'SEARCH_ABOVE': above, 'SEARCHED': '1', 'PRICE': repr(float(price) * float(factor or 1))}
    return {**e, 'SEARCH_DEPTH': depth, 'SEARCH_NEXT': nxt, 'SEARCH_DEEP_ABOVE': deep} if depth else e
def cached(path, args, **more):  # stdout, stderr of a call, kept once it has finished
    done = Path(f'{path}.done')
    if not done.exists():
        r = subprocess.run([build / 'doomboth', *map(str, args)], text=True, capture_output=True, check=True, env={**env, **more})
        tmp = Path(f'{path}.tmp'); tmp.write_text(r.stdout + '#' + r.stderr); tmp.rename(done)
    return done.read_text().split('#')
def judge(s, seed):
    e = parse(s); d = work / f'{s}-{price}-{pieces}-{"-".join(map(str, times))}-{seed}{env.get("LEVELS", "")}'.replace('*', 'p'); d.mkdir(parents=True, exist_ok=True); began = time.time(); parts = workers * 2
    play = list(pool.map(lambda i: cached(d / f'play{i}', ['spells', model, seed * 1000 + i, pieces // parts, Base, d / f'spells{i}'], TIMED='1', **e), range(parts)))
    n, died, tet, lines = (sum(x) for x in zip(*(map(int, a.split(',')) for a, _ in play))); sec, share, deep = (sum(x) for x in zip(*(map(float, b.split(',')) for _, b in play)))
    starts = [x for i in range(parts) for x in (d / f'spells{i}').read_text().splitlines()]
    row = dict(setting=s, seed=seed, price=e['PRICE'], pieces=n, us_a_move_busy=round(1e6 * sec / n, 1), searched_pct=round(100 * share / parts, 3), deeper_pct=round(100 * deep / parts, 4),
               tetrises_per_piece=round(tet / n, 6), tetris_rate_pct=round(400 * tet / lines, 2), spells=len(starts))
    print(time.strftime('%T'), s, seed, f"{row['us_a_move_busy']} us, {row['searched_pct']}% searched, {row['deeper_pct']}% deeper, rate {row['tetris_rate_pct']}%, {len(starts)} spells", flush=True)
    if env.get('ONLY') == 'play': return row
    # the chance of dying is worked out from the last stage back: a spell reaches the next level with chance p, or dies on the way with chance j
    f = d / 'level0'; f.write_text('\n'.join(starts) + '\n'); stages = []
    for k, up in enumerate(Levels):
        have = sum(1 for _ in f.open()); size = max(1, math.ceil(have / (workers * 12)))
        def chunk(a):
            more = {'UP': str(up), 'OUT': str(d / f'up{k}-{a}')} if up is not None else {}
            a0, _ = cached(d / f'replay{k}-{a}', ['replay', model, f, Base, times[k], 1000 * seed + k], FROM=str(a), TO=str(a + size), **more, **e)
            return a0.splitlines(), Path(more['OUT']).read_text().splitlines() if more else []
        got = list(pool.map(chunk, range(0, have, size))); died = [int(r.split(',')[2]) for x, _ in got for r in x]; boards = [b for _, x in got for b in x]
        up_by = [0] * have
        for b in boards: up_by[int(b.split(',')[2])] += 1
        stages.append(([u / times[k] for u in up_by], [(x - u) / times[k] for x, u in zip(died, up_by)]))
        print(time.strftime('%T'), s, seed, f'stage {k + 1}: {sum(died)}/{have * times[k]}, {sum(died) - len(boards)} at once, {time.time() - began:.0f} s', flush=True)
        if str(k + 1) == env.get('STAGES'): return row
        if up is None: break
        if not boards: break
        f = d / f'level{k + 1}'; step = max(1, len(boards) // Most); f.write_text('\n'.join(boards[::step]) + '\n')
    dies, var = 1., 0.  # chance of death from a crossing of the last level reached, and its relative variance
    for u, j in reversed(stages):
        x = [a * dies + b for a, b in zip(u, j)] if up is None and (u, j) is not stages[-1] else j
        m = sum(x) / len(x); part = sum(a for a in u) / len(u) * dies / m if m else 0
        var = (part * part * var if (u, j) is not stages[-1] else 0) + (sum((y - m) ** 2 for y in x) / len(x) / len(x) / m ** 2 if m else 0); dies = m
    rate = len(starts) / n * dies; se = math.sqrt(var + 1 / max(1, len(starts))); per = tet / n
    ends = [round(per / rate * math.exp(z * 1.96 * se)) for z in (0, -1, 1)] if rate else ['', '', '']
    row.update(tetrises_per_life=ends[0], low=ends[1], high=ends[2], rel_se=round(se, 3), deaths_seen=round(sum(sum(j) * t for (_, j), t in zip(stages, times))),
               stages=' '.join(f'{sum(u) / len(u) + sum(j) / len(j):.5f}' for u, j in stages), core_minutes=round((time.time() - began) * workers / 60))
    return row
for seed in seeds:
    for s in settings:
        path = Path(out); rows = list(csv.DictReader(path.open())) if path.exists() else []
        if any(r['setting'] == s and r['seed'] == str(seed) and r.get('tetrises_per_life') for r in rows): continue
        new = judge(s, seed); rows = [r for r in rows if (r['setting'], r['seed']) != (s, str(seed))] + [new]; print(*new.values(), flush=True)
        fields = max((list(r) for r in rows), key=len); tmp = Path(out + '.tmp')
        with tmp.open('w', newline='') as f: w = csv.DictWriter(f, fields, lineterminator='\n'); w.writeheader(); w.writerows(rows)
        tmp.rename(path)
