"""Score pools at several race lengths and in continuous play, and keep each race's survival.

usage: python3 tools/longgames.py OUT RACES PLAYER [PLAYER ...]
  RACES   race lengths, comma separated, e.g. 340,1000 (0 for continuous play alone)
  PLAYER  arm:seed:CAP:model.bin[:PLAY_H], PLAY_H defaulting to CAP. Models with the same seed are paired.

Plays blocks 0-31 (BLOCKS=n for 0 to n-1) with src/race.c, and the continuous half of src/eval.c.
A race of RACE_H plans min(pieces left, PLAY_H) ahead. Raw output is cached in LONG_CACHE (default
runs-long/cache) by build and model contents, so an interrupted run resumes. WIDTH defaults to 32. Writes:
  OUT.csv           one row per player and game
  OUT-paired.csv    each arm minus the first, with standard errors over seeds and over blocks
  OUT-survival.csv  share of races still alive, and deaths per million since the last row
Deaths in a race's last 50 pieces are counted apart from earlier ones: with the end in sight, a player
can risk its board for points, and has little left to lose.
"""
import csv, hashlib, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import numpy as np

out, lengths = sys.argv[1], [int(x) for x in sys.argv[2].split(',') if int(x)]
ENDING = 50
blocks, width = int(os.environ.get('BLOCKS', 32)), os.environ.get('WIDTH', '32')
assert blocks <= 100, 'blocks 100-115 are for final confirmation only'
cache = Path(os.environ.get('LONG_CACHE', 'runs-long/cache')); cache.mkdir(parents=True, exist_ok=True)
players = []
for p in sys.argv[3:]:
    arm, seed, cap, model, *h = p.split(':')
    players.append(dict(arm=arm, seed=seed, CAP=int(cap), PLAY_H=int(h[0]) if h else int(cap), model=model))
assert len({(p['arm'], p['seed']) for p in players}) == len(players), 'arm and seed must be unique'

def build(kind, cap, play, race):
    # The continuous build plays one-piece races, since eval.c always plays some.
    d = cache / f'build-{kind}-w{width}-c{cap}-p{play}-r{race}'
    subprocess.run(['make', '-s', 'ARCH=native', f'WIDTH={width}', f'CAP={cap}', f'BUILD={d}',
                    f'CFLAGS=-DPLAY_H={play} -DRACE_H={race}', f'{d}/{kind}'], check=True)
    return d / kind

games = []
for p in players:
    digest = hashlib.sha256(Path(p['model']).read_bytes()).hexdigest()[:16]
    for r in lengths:
        play = min(p['PLAY_H'], r)
        games.append((p, r, play, 'race', digest))
    games.append((p, 0, p['PLAY_H'], 'eval', digest))
binaries = {k: build(*k) for k in {(kind, p['CAP'], play, r or 1) for p, r, play, kind, _ in games}}

def go(job):
    (p, r, play, kind, digest), b = job
    binary = binaries[kind, p['CAP'], play, r or 1]
    code = hashlib.sha256(binary.read_bytes()).hexdigest()[:8]
    f = cache / f'{digest}-{code}-{b}.csv'
    if not f.exists():
        args = [str(b), str(b), p['model']] if kind == 'race' else [str(b), p['model']]
        text = subprocess.run([binary, *args], stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, text=True, check=True).stdout
        tmp = f.with_suffix('.tmp'); tmp.write_text(text); tmp.replace(f)
    rows = list(csv.reader(f.open()))
    if kind == 'race':
        rows = np.array(rows[1:], int); assert len(rows) == 256
        return rows[:, [2, 3, 6]]                 # points, topped out, pieces survived
    pop = np.array([x[1:] for x in rows if x[0] == 'pop'], int); assert len(pop) == 25
    return pop[:, 1].sum(), pop[:, 2].sum()       # points and deaths in 20,000 pieces

jobs = [(g, b) for g in games for b in range(blocks)]
with ThreadPoolExecutor(int(os.environ.get('WORKERS', os.cpu_count()))) as pool: done = list(pool.map(go, jobs))

def write(name, rows):
    with open(name, 'w', newline='') as f:
        w = csv.DictWriter(f, rows[0].keys(), lineterminator='\n'); w.writeheader(); w.writerows(rows)

table, survival, score = [], [], {}
for i, (p, r, play, kind, _) in enumerate(games):
    part = done[i * blocks:(i + 1) * blocks]
    row = dict(arm=p['arm'], seed=p['seed'], CAP=p['CAP'], PLAY_H=play, RACE_H=r or '', game=f'{r}-piece race' if r else 'continuous')
    if r:
        per = np.array([x[:, 0].mean() for x in part]); x = np.concatenate(part)
        pieces, dead = x[:, 2].sum(), x[:, 1].sum()
        row.update(mean=round(per.mean(), 1), se_blocks=round(per.std(ddof=1) / blocks ** .5, 1), topped_pct=round(100 * x[:, 1].mean(), 2),
                   points_per_100=round(100 * x[:, 0].sum() / pieces, 1), deaths_per_million=round(1e6 * dead / pieces, 1), pieces=pieces)
        cut = r - ENDING; mid = np.array([((y[:, 1] == 1) & (y[:, 2] <= cut)).sum() for y in part])
        before = np.array([np.minimum(y[:, 2], cut).sum() for y in part])
        row.update(mid_deaths_per_million=round(1e6 * mid.sum() / before.sum(), 1), topped_before_ending_pct=round(100 * mid.sum() / len(x), 2),
                   topped_in_ending_pct=round(100 * (dead - mid.sum()) / len(x), 2))
        score[p['arm'], p['seed'], row['game'], 'points'] = per
        score[p['arm'], p['seed'], row['game'], 'mid-game deaths per million'] = 1e6 * mid / before
        step = max(r // 20, 1)
        for a in range(0, r, step):
            z = min(a + step, r); alive = (x[:, 2] > a).sum()
            died = ((x[:, 1] == 1) & (x[:, 2] > a) & (x[:, 2] <= z)).sum(); lived = (np.clip(x[:, 2], a, z) - a).sum()
            survival.append(dict(arm=p['arm'], seed=p['seed'], RACE_H=r, PLAY_H=play, start=a, end=z, races=len(x), alive_at_start=alive,
                                 deaths=died, pieces=lived, deaths_per_million=round(1e6 * died / lived, 1) if lived else ''))
    else:
        points, deaths = (np.array(v) for v in zip(*part))
        per = points / 200                        # 20,000 pieces a block
        row.update(mean=round(per.mean(), 1), se_blocks=round(per.std(ddof=1) / blocks ** .5, 1), topped_pct='',
                   points_per_100=round(per.mean(), 1), deaths_per_million=round(deaths.mean() * 50, 1), pieces=20000 * blocks,
                   mid_deaths_per_million='', topped_before_ending_pct='', topped_in_ending_pct='')
        score[p['arm'], p['seed'], 'continuous', 'points per 100'] = per
        score[p['arm'], p['seed'], 'continuous', 'deaths per million'] = deaths * 50.
    table.append(row)
write(out + '.csv', table)
if survival: write(out + '-survival.csv', survival)

arms = list(dict.fromkeys(p['arm'] for p in players)); paired = []
for game, measure in dict.fromkeys(k[2:] for k in score):
    for arm in arms:
        mine = {s: v for (a, s, g, m), v in score.items() if (a, g, m) == (arm, game, measure)}
        base = {s: v for (a, s, g, m), v in score.items() if (a, g, m) == (arms[0], game, measure)}
        both = sorted(mine.keys() & base.keys()); means = [mine[s].mean() for s in mine]
        row = dict(game=game, measure=measure, arm=arm, seeds=len(mine), mean=round(np.mean(means), 1),
                   se_seeds=round(np.std(means, ddof=1) / len(means) ** .5, 1) if len(means) > 1 else '',
                   minus=arms[0], paired_seeds='', difference='', difference_se_seeds='', difference_se_blocks='')
        if arm != arms[0] and both:
            d = np.array([mine[s] - base[s] for s in both]); seed, block = d.mean(1), d.mean(0)
            row.update(paired_seeds=len(both), difference=round(d.mean(), 1),
                       difference_se_seeds=round(seed.std(ddof=1) / len(both) ** .5, 1) if len(both) > 1 else '',
                       difference_se_blocks=round(block.std(ddof=1) / blocks ** .5, 1))
        paired.append(row); print(*(f'{k}={v}' for k, v in row.items() if v != ''), flush=True)
write(out + '-paired.csv', paired)
