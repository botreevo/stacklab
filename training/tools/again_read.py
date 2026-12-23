"""The first look's result: python3 tools/again_read.py DIR...   DIRs have KIND-SEED-RACE.csv from again_test.sh, every kind with seeds 1 and 2.
Gain over C in Tetrises a race after 10 and 30 pieces; a kind is the mean of its two seeds, race by race on the same pieces. Errors are over races.
It refuses to print anything until all 60 files of every fit are there."""
import csv, glob, itertools, sys
import numpy as np
F = {}
for d in sys.argv[1:]:
    for f in glob.glob(d + '/*.csv'):
        k, s, a = f.split('/')[-1][:-4].rsplit('-', 2); assert (k, s, int(a)) not in F; F[k, s, int(a)] = f
kinds = sorted({k for k, _, _ in F}); want = {(k, s, a) for k in kinds for s in '12' for a in range(0, 1500, 25)}
if set(F) != want: sys.exit(f'not complete: {len(want - set(F))} files missing')
G = {(k, s): np.zeros((1500, 3)) for k in kinds for s in '12'}
for (k, s, _), f in F.items():
    for r in csv.reader(open(f)): G[k, s][int(r[1])] += [1, (float(r[13]) + float(r[14])) / 2400, (float(r[15]) + float(r[16])) / 2400]
def show(n, g): m, e = g.mean(0), g.std(0, ddof=1) / 1500 ** .5; print(f'{n:28} changes a race {m[0]:+6.2f}   after 10 {m[1]:+.4f} +/- {e[1]:.4f}   after 30 {m[2]:+.4f} +/- {e[2]:.4f}  ({m[2] / e[2] if e[2] else 0:+.1f} errors)')
K = {k: (G[k, '1'] + G[k, '2']) / 2 for k in kinds}
for k in kinds:
    show(k, K[k])
    for s in '12': show(f'  seed {s}', G[k, s])
for a, b in itertools.combinations(kinds, 2): show(f'{a} less {b}', K[a] - K[b])
