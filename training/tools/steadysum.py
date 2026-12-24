"""The dealer that knows a player's steadiness against the present one at equal departure.
python3 tools/steadysum.py GAMES_DIR OUT.csv   (GAMES_DIR holds NAME_NOISE_POWER_0.csv from tenluck)"""
import csv, glob, math, os, random, sys

D = {}
for f in sorted(glob.glob(sys.argv[1] + '/*_*_*_0.csv')):
    name, noise, power, _ = os.path.basename(f)[:-4].rsplit('_', 3)
    g = [l.strip().split(',') for l in open(f)][:1000]
    if len(g) == 1000:
        D.setdefault((noise, name), {})[float(power)] = [
            (r[1] == '1', int(r[2]), float(r[4]) * int(r[2]), r[6][:97]) for r in g]

def summary(games):
    won = sum(g[0] for g in games); pieces = sum(g[1] for g in games); nats = sum(g[2] for g in games)
    return won / len(games), nats / pieces, nats / len(games)

def at(points, col, x):
    """Share of tens at departure x: straight lines on the logarithm of the tens."""
    points = sorted(points, key=lambda p: p[col])
    for a, b in zip(points, points[1:]):
        if a[col] <= x <= b[col]:
            t = (x - a[col]) / (b[col] - a[col])
            return math.exp((1 - t) * math.log(max(a[0], .0005)) + t * math.log(max(b[0], .0005)))
    return float('nan')

with open(sys.argv[2], 'w') as o:
    w = csv.writer(o, lineterminator='\n')
    w.writerow('noise dealer power games tens made_percent nats_a_piece nats_a_game repeat_percent median_longest_wait_for_I'.split())
    for (noise, name), powers in sorted(D.items()):
        for p, g in sorted(powers.items()):
            m, k, n = summary(g)
            rep = sum(a == b for x in g for a, b in zip(x[3], x[3][1:])) / sum(len(x[3]) - 1 for x in g)
            full = sorted(max(map(len, x[3].split('I'))) for x in g if len(x[3]) == 97)
            w.writerow([noise, name, p, len(g), sum(x[0] for x in g), round(100 * m, 1), round(k, 4), round(n, 2),
                        round(100 * rep, 1), full[len(full) // 2] if len(full) > 20 else ''])

rng = random.Random(1)
picks = [[rng.randrange(1000) for _ in range(1000)] for _ in range(200)]   # same seeds for every dealer
for noise, col, xs in (('.4', 1, (.096, .166, .2)), ('.4', 2, (5, 9.8)), ('.2', 1, (.054, .096, .125)), ('.2', 2, (3.35, 9.8))):
    names = [n for z, n in D if z == noise]
    boots = {n: [] for n in names}
    for pick in picks:
        for n in names:
            boots[n].append([summary([g[i] for i in pick]) for g in D[noise, n].values()])
    for x in xs:
        real = {n: at([summary(g) for g in D[noise, n].values()], col, x) for n in names}
        for n in names:
            d = [at(b, col, x) - at(c, col, x) for b, c in zip(boots[n], boots['now'])]
            d = [v for v in d if v == v]; mean = sum(d) / max(1, len(d))
            se = (sum((v - mean) ** 2 for v in d) / max(1, len(d) - 1)) ** .5
            print(noise, 'a piece' if col == 1 else 'a game', x, n, '%.1f%%' % (100 * real[n]),
                  'less now %.1f +- %.1f' % (100 * (real[n] - real['now']), 100 * se), len(d))
