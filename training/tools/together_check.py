"""Are races in a block independent? The lead's standard error by race, and from means of groups of races.  python3 tools/together_check.py RACES.csv.gz PLAYER [PLAYER..]     Groups: 32 neighbours (a file), a block, and a race number across blocks."""
import csv, gzip, sys, numpy as np
D = {}
for r in csv.DictReader(gzip.open(sys.argv[1], 'rt')): D.setdefault(r['player'], {})[int(r['block']), int(r['race'])] = (float(r['tetrises']) - float(r['luck']) / 1200, float(r['tetrises']))
rng = np.random.default_rng(1)
for p in sys.argv[2:]:
    k = sorted(D[p]); d = np.array([np.subtract(D[p][x], D['record'][x]) for x in k])[:, 0]; b = np.array([x[0] for x in k]); a = np.array([x[1] for x in k]); G = {'32 races': b * 8 + a // 32, 'block': b, 'race number': a}
    print(f'{p}: {d.mean():+.4f} ± {d.std(ddof=1) / len(d) ** .5:.4f} by race')
    for name, g in G.items():
        _, i = np.unique(g, return_inverse=True); n = i.max() + 1; se = lambda x: np.std(np.bincount(i, x) / np.bincount(i), ddof=1) / n ** .5; s = se(d); z = np.array([se(rng.permutation(d)) for _ in range(4000)]); print(f'  by {name:11} ± {s:.4f}, {n} groups; shuffled races give {z.mean():.4f}, as much or more in {100 * np.mean(z >= s):.1f}%')
