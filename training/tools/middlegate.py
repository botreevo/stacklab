"""What a network's choices in the long middle of 1,000-piece races are worth, by playouts: PLAN.md, "A network for the long middle of 1,000 pieces". Run by tools/middlegate.sh.
  positions WORK N       from WORK/BLOCK-*.times: 2,500 moves with over 340 pieces left to set prices by (price.pos), and N others at random, or all the others if N is 0 (all.pos)
  price OLD PRICE=FILE.. the price at which as many boards are valued as by the record's player, from choices.c's answers
  ask WORK NAME MOST     where NAME's answers differ from the record's: at most MOST at random, in 40 parts, for playout.c; with CALM set, the calm boards go in 40 more, to be played on that many times
  read WORK NAME..       Tetrises a race, each network and the mean of each two; the error is the larger of by race and by move, as two dangerous moves of one race can cancel by chance"""
import csv, glob, json, os, random, sys
import numpy as np
random.seed(20261224); do = sys.argv[1]
def risky(*boards):  # 13 rows high or 5 covered gaps after either landing: known before any playout
    for b in boards:
        r = [int(b[i:i + 3], 16) for i in range(0, 60, 3)]; seen = gaps = high = 0
        for y, x in enumerate(r): gaps += (seen & ~x).bit_count(); seen |= x; high = high or (20 - y if x else 0)
        if high >= 13 or gaps >= 5: return True
    return False
if do == 'positions':
    W = sys.argv[2] + '/'; l = []; n = 0
    for f in sorted(glob.glob(W + '*.times')):
        for r in csv.DictReader(open(f)):
            if int(r['left']) > 340: n += 1; l.append(f"{int(r['block']) * 256 + int(r['race'])} {r['left']} {r['rows'].rjust(60, '0')} {r['piece']}\n")
    m = int(sys.argv[3]) or len(l) - 2500; s = random.sample(l, 2500 + m); open(W + 'price.pos', 'w').writelines(s[:2500]); open(W + 'all.pos', 'w').writelines(s[2500:]); json.dump(dict(moves=n, races=1024, asked=m), open(W + 'counts.json', 'w')); print(n / 1024, 'such moves a race')
elif do == 'price':
    e = lambda f: np.loadtxt(f, usecols=4).mean(); old = e(sys.argv[2]); p, x = zip(*sorted((float(a.split('=')[0]), e(a.split('=')[1])) for a in sys.argv[3:])); assert min(x) <= old <= max(x), (old, x); print(f'{np.exp(np.interp(-old, -np.array(x), np.log(p))):.6f}')
elif do == 'ask':
    W, name, most = sys.argv[2] + '/', sys.argv[3], int(sys.argv[4]); d = []; cost = np.zeros(2); n = 0
    for a, b in zip(open(W + 'record.all'), open(f'{W}{name}.all')):
        a, b = a.split(), b.split(); assert a[:4] == b[:4]; n += 1; cost += int(a[4]), int(b[4])
        if a[8] != b[8]: d.append(' '.join(a[:3] + a[6:] + b[6:]) + '\n')
    s = random.sample(d, min(most, len(d))); json.dump(dict(positions=n, differ=len(d), asked=len(s), boards=list(cost / n)), open(f'{W}{name}.json', 'w')); print(name, open(f'{W}{name}.json').read())
    parts = [s]
    if os.environ.get('CALM'): parts = [[l for l in s if risky(l.split()[5], l.split()[8]) == x] for x in (True, False)]; print('risky and calm:', *map(len, parts))
    for i, l in enumerate(parts):
        for k in range(40): open(f'{W}{name}.{40 * i + k}.ask', 'w').writelines(l[k::40])
else:
    W = sys.argv[2] + '/'; c = json.load(open(W + 'counts.json')); T = {}; first = None
    def show(name, t):
        r = t.reshape(1024, 1001).sum(1); a, b = r.std(ddof=1) * 32, (t ** 2).sum() ** .5; top = np.sort(abs(t))[::-1]
        print(f'{name}: {t.sum():+.4f} ± {max(a, b):.4f} Tetrises a race (by race {a:.4f}, by move {b:.4f}; the ten largest moves have {(top[:10] ** 2).sum() / b ** 2:.0%} of the variance)')
    for name in sys.argv[3:]:
        a = json.load(open(f'{W}{name}.json')); move, gain, noise = [], [], []
        for f in sorted(glob.glob(f'{W}{name}.*.ask')):
            for l in open(f[:-3] + 'v'): x = l.split(); v = np.array(x[4:], float).reshape(2, 2, -1)[:, 1]; e = v[1] - v[0]; move.append((int(x[0]) - 5200 * 256) * 1001 + int(x[1])); gain.append(e.mean()); noise.append(e.var(ddof=1) / len(e))
        assert len(gain) == a['asked']; gain = np.array(gain); w = c['moves'] / c['races'] * a['differ'] / a['positions'] / a['asked'] / 1200
        T[name] = np.bincount(move, gain * w, minlength=1024 * 1001); show(name, T[name]); print(f"   choices changed {100 * a['differ'] / a['positions']:.1f}%, {len(gain)} played out, {gain.mean():+.2f} ± {gain.std() / len(gain) ** .5:.2f} points each, spread {gain.std():.0f}, of which playouts {np.mean(noise) ** .5:.0f}; boards a move {a['boards'][1]:.0f} against {a['boards'][0]:.0f}")
    n = sys.argv[3:]
    for i in range(0, len(n) - 1, 2): show(f'mean of {n[i]} and {n[i + 1]}', (T[n[i]] + T[n[i + 1]]) / 2)
    if len(n) == 4: show('first two less the others', (T[n[0]] + T[n[1]] - T[n[2]] - T[n[3]]) / 2)
