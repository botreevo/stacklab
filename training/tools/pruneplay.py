"""What a new pruner's choices are worth in play, by playouts (PLAN.md, "A pruner that knows boards with holes").
  python3 tools/pruneplay.py positions WORK     from the races' WORK/BLOCK.times: every position with two or more holes and as many others, in parts; and 4,000 as they come, to set the share by
  python3 tools/pruneplay.py share WORK FILE... FILE: choices.c's answers on those 4,000, today's first, then NAME@SHARE. Prints the share that values as many boards
  python3 tools/pruneplay.py ask WORK MOST      from WORK/pN.old and .new: where they differ, for playout.c, at most MOST a kind, in 100 parts
  python3 tools/pruneplay.py read WORK OUT.csv  the gain in Tetrises a race, errors by race"""
import csv, glob, random, sys, os, json
import numpy as np
W = sys.argv[2] + '/'; RACES = 2048; random.seed(20261224)
def holes(rows):
    n = up = 0
    for i in range(0, 60, 3): x = int(rows[i:i + 3], 16); n += bin(up & ~x).count('1'); up |= x
    return n
if sys.argv[1] == 'positions':
    kind = [[], []]
    for f in sorted(glob.glob(W + '*.times')):
        for r in csv.DictReader(open(f)): w = r['rows'].rjust(60, '0'); kind[holes(w) >= 2].append(f"{int(r['block']) * 256 + int(r['race'])} {r['left']} {w} {r['piece']}\n")
    count = [len(kind[0]), len(kind[1])]; open(W + 'share.pos', 'w').writelines(random.sample(kind[0] + kind[1], 4000)); other = random.sample(kind[0], min(count)); json.dump([count[0], count[1], len(other)], open(W + 'counts.json', 'w'))
    l = other + kind[1]; random.shuffle(l); print(count, 'without and with two holes');
    for k in range(100): open(f'{W}p{k}.pos', 'w').writelines(l[k::100])
elif sys.argv[1] == 'share':
    e = [np.loadtxt(f, usecols=4).mean() for f in sys.argv[3:]]; s = [float(f.split('@')[1]) for f in sys.argv[4:]]; print(f'{np.interp(e[0], e[1:], s):.4f}'); print(e, file=sys.stderr); assert min(e[1:]) <= e[0] <= max(e[1:])
elif sys.argv[1] == 'ask':
    d = [[], []]; n = [0, 0]; cost = np.zeros((2, 2, 2)) # kind, player: boards valued and microseconds
    for k in range(100):
        for a, b in zip(open(f'{W}p{k}.old'), open(f'{W}p{k}.new')):
            a, b = a.split(), b.split(); assert a[:4] == b[:4]; h = int(int(a[3]) >= 2); n[h] += 1; cost[h] += [[int(a[4]), int(a[5])], [int(b[4]), int(b[5])]]
            if a[8] != b[8]: d[h].append(' '.join(a[:3] + a[6:] + b[6:]) + '\n')
    most = int(sys.argv[3]); s = [random.sample(x, min(most, len(x))) for x in d]; json.dump(dict(positions=n, differ=[len(x) for x in d], asked=[len(x) for x in s], cost=(cost / np.array(n)[:, None, None]).tolist()), open(W + 'asked.json', 'w')); print(open(W + 'asked.json').read())
    l = [(h, x) for h in (0, 1) for x in s[h]]; random.shuffle(l)
    for k in range(100): open(f'{W}p{k}.ask', 'w').writelines(x for _, x in l[k::100]); open(f'{W}p{k}.kind', 'w').writelines(f'{h}\n' for h, _ in l[k::100])
else:
    c, a = json.load(open(W + 'counts.json')), json.load(open(W + 'asked.json')); G, R, K, N = [], [], [], []
    for k in range(100):
        for h, l in zip(open(f'{W}p{k}.kind'), open(f'{W}p{k}.v')): x = l.split(); v = np.array(x[4:], float).reshape(2, 2, -1)[:, 1]; e = v[1] - v[0]; G.append(e.mean()); R.append(int(x[0])); K.append(int(h)); N.append(e.std(ddof=1) / len(e) ** .5)
    G, R, K, N = map(np.array, (G, R, K, N)); assert len(G) == sum(a['asked']); w = np.array([c[h] / RACES * a['differ'][h] / a['positions'][h] / a['asked'][h] / 1200 for h in (0, 1)]) # Tetrises a race for each point on an asked position
    def show(name, m): s = np.bincount(R[m] - R.min(), G[m] * w[K[m]], minlength=1); n = RACES; t = s.sum(); s = np.r_[s, np.zeros(max(0, n - len(s)))]; e = (s.std(ddof=1) * n ** .5); print(name, f'{m.sum()} positions, {G[m].mean():+.2f} points each, {t:+.4f} ± {e:.4f} Tetrises a race, playouts alone {((N[m] * w[K[m]]) ** 2).sum() ** .5:.4f}'); return [name, int(m.sum()), f'{G[m].mean():.3f}', f'{t:.4f}', f'{e:.4f}']
    out = csv.writer(open(sys.argv[3], 'w'), lineterminator='\n'); out.writerow('boards,positions judged,points each,Tetrises a race,error'.split(',')); out.writerows([show('two or more holes', K == 1), show('fewer than two', K == 0), show('all', K >= 0)])
