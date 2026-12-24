"""How much of the endless player's dying could better choices on dangerous boards prevent? Drives src/dangerroom.c.

usage: python3 tools/dangerroom.py play PROGRAM MODEL WORK SEEDS     needs WORK/start-SEED-STAGE, the levels tools/searchlives.py leaves
       python3 tools/dangerroom.py read WORK OUT.csv LIVES.csv...    LIVES are searchlives.py's rows for this player, for its stages
The search, pruner and PRICE come from the environment, as for the program. TIMES (2) replays a start, MOVES (450) a stage."""
import collections, csv, math, os, random, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
UP, SEED = (-10, -7, -4, None), 24121845
POINTS = [(-14, -14.5), (-12.62, -13.01), (-9.58, -9.78), (-6.55, -6.68), (-3.63, -3.69), (0, 0)]  # log risk forecast, log chance of dying in the replays
def chance(v):
    i = 0
    while i < len(POINTS) - 2 and v > POINTS[i + 1][0]: i += 1
    (a, b), (c, d) = POINTS[i:i + 2]; return math.exp(min(0, b + (d - b) * (v - a) / (c - a)))
def play(program, model, work, seeds):
    times, moves = int(os.environ.get('TIMES', 2)), int(os.environ.get('MOVES', 450)); pool = ThreadPoolExecutor(os.cpu_count())
    def call(path, args, **more):
        if not os.path.exists(path):
            r = subprocess.run([program, *map(str, args)], text=True, capture_output=True, check=True, env={**os.environ, **{k: str(v) for k, v in more.items()}}); open(path + '.tmp', 'w').write(r.stdout); os.rename(path + '.tmp', path)
        return open(path).read().splitlines()
    jobs = []
    for k, up in reversed(list(enumerate(UP))):
        for s in seeds:
            f = f'{work}/start-{s}-{k}'; n = sum(1 for _ in open(f)); step = math.ceil(n / 8)
            jobs += [(k, s, n, pool.submit(call, f'{work}/states-{s}-{k}-{a}', ['states', model, f, -13, times, SEED + 10 * int(s) + k, 1, -12], FROM=a, TO=a + step, **({} if up is None else {'UP': up}))) for a in range(0, n, step)]
    met, starts = collections.defaultdict(list), collections.Counter(); seen = set()
    for k, s, n, j in jobs:
        met[k] += [(s, x) for x in j.result()]
        if (k, s) not in seen: seen.add((k, s)); starts[k] += n
    print({k: len(v) for k, v in met.items()}, dict(starts), flush=True); luck = random.Random(SEED); todo = []
    for k in met:
        q = [chance(float(x.split(',')[1])) for _, x in met[k]]; lo, hi = 0, 1e12
        for _ in range(200): c = math.sqrt(max(lo, 1e-9) * hi); lo, hi = (c, hi) if sum(min(1, c * x) for x in q) < moves else (lo, c)
        keep = [(s, x, 1 / min(1, hi * y) / starts[k] / times) for (s, x), y in zip(met[k], q) if luck.random() < min(1, hi * y)]
        open(f'{work}/moves-{k}', 'w').write(''.join(x + '\n' for _, x, _ in keep)); csv.writer(open(f'{work}/weights-{k}.csv', 'w')).writerows((s, x.split(',')[0], x.split(',')[1], w) for s, x, w in keep)
        todo += [(a, k) for a in range(0, len(keep), 3)]
    cal = ','.join(f'{a}:{b}' for a, b in POINTS)
    got = [pool.submit(call, f'{work}/play-{k}-{a}', ['play', model, f'{work}/moves-{k}', 384, SEED + 1000 + 10 * k, 4, 1.5, 10], FROM=a, TO=a + 3, SCREEN=64, PLAY_PRUNE_BELOW=0, CALIBRATED=cal) for a, k in sorted(todo)]
    for i, g in enumerate(got):
        g.result()
        if i % 50 == 0: print(i, 'of', len(got), flush=True)
def read(work, out, lives):
    price = float(os.environ['PRICE']); rows = [r for f in lives for r in csv.DictReader(open(f)) if r['setting'] == '3@-16+2x3@-12*1.81' and r['stages']]
    p = [sum(float(r['stages'].split()[k]) for r in rows) / len(rows) for k in range(4)]; die = [math.prod(p[k:]) for k in range(4)]; print(len(rows), 'lives, chance of dying from each stage', *('%.3g' % x for x in die))
    moves = []
    for k in range(4):
        w = list(csv.reader(open(f'{work}/weights-{k}.csv'))); plays = [collections.defaultdict(dict) for _ in w]; first = [{} for _ in w]
        for name in os.listdir(work):
            if name.startswith(f'play-{k}-') and not name.endswith('.tmp'):
                for l in open(f'{work}/{name}'):
                    i, rank, own, risk, batch, _, q, points, *_ = l.split(','); d = first if batch == '-1' else plays; key = (own == '0', int(rank))
                    d[int(i)].setdefault(key, {})[int(batch)] = (float(points) - price * float(q), float(q))
        for (s, start, v, weight), a, f in zip(w, plays, first):
            assert f; moves.append(dict(stage=k, start=f'{s}-{k}-{start}', v=float(v), weight=float(weight), plays=[a[x] for x in sorted(a)], own=next(iter(f.items()))[1][-1][1], ranks=[x[1] for x in sorted(a)]))
    def saved(m, n, what):  # chosen on n of a half's 4 batches, scored on the other half: deaths saved, of value or of chance alone
        if len(m['plays']) < 2: return 0.
        g = []
        for half in (0, 4):
            pick = max(range(len(m['plays'])), key=lambda j: (sum(m['plays'][j][half + b][0] for b in range(n)), -j)); rest = range(4 - half, 8 - half)
            g.append(sum((m['plays'][pick][b][0] - m['plays'][0][b][0]) / price if what == 0 else m['plays'][0][b][1] - m['plays'][pick][b][1] for b in rest) / 4)
        return sum(g) / 2
    def total(parts):  # with an error by start, and each stage's part
        by = collections.defaultdict(lambda: collections.defaultdict(float))
        for m, x in zip(moves, parts): by[m['stage']][m['start']] += x
        luck = random.Random(1); sums = [sum(by[k].values()) for k in range(4)]; pools = [list(by[k].values()) for k in range(4)]
        se = [math.sqrt(sum((x - sum(q) / len(q)) ** 2 for x in q) * len(q) / (len(q) - 1)) for q in pools]
        draws = sorted(sum(sum(luck.choices(q, k=len(q))) for q in pools) for _ in range(2000)); return sum(sums), math.sqrt(sum(x * x for x in se)), sums, se, draws[50], draws[1949]
    for n in (1, 2, 4):
        parts = [m['weight'] * saved(m, n, 0) / die[m['stage']] for m in moves]; g, e, s, se, lo, hi = total(parts)
        print(f'chosen on {48 * n}: G {g:.3f} +- {e:.3f} (95% {lo:.3f} to {hi:.3f}), {g / e:.1f} errors, e^G {math.exp(g):.2f} ({math.exp(lo):.2f} to {math.exp(hi):.2f})', '1/(1-G) %.2f' % (1 / (1 - g)) if g < 1 else '', '| stages', *(f'{a:.3f}+-{b:.3f}' for a, b in zip(s, se)))
    g2 = total([m['weight'] * saved(m, 4, 1) / die[m['stage']] for m in moves]); print('by the chance of dying alone %.3f +- %.3f' % g2[:2])
    big = sorted((x * x for x in parts), reverse=True); print('moves', len(moves), 'with a rival played on', sum(len(m['plays']) > 1 for m in moves), '| variance held by the ten largest %.0f%%' % (100 * sum(big[:10]) / sum(big)), '| largest', *('%.3f' % x for x in sorted(parts, key=abs)[-10:]))
    on = [m['weight'] * m['own'] / die[m['stage']] for m in moves]; now = [m['weight'] * chance(m['v']) / die[m['stage']] for m in moves]
    print('dangerous moves on the way to a death %.1f by playouts, %.1f by the forecast' % (sum(on), sum(now)))
    with open(out, 'w', newline='') as f:
        w = csv.writer(f, lineterminator='\n'); w.writerow('stage start log_risk weight own_chance rivals_played G_48 G_96 G_192'.split())
        for m in moves: w.writerow([m['stage'] + 1, m['start'], m['v'], '%.4g' % m['weight'], '%.4g' % m['own'], max(0, len(m['plays']) - 1), *('%.5g' % (m['weight'] * saved(m, n, 0) / die[m['stage']]) for n in (1, 2, 4))])
    return moves, die, total, price
if __name__ == '__main__':
    if sys.argv[1] == 'play': play(*sys.argv[2:5], sys.argv[5].split(','))
    else: read(sys.argv[2], sys.argv[3], sys.argv[4:])
