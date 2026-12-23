#!/usr/bin/env python3
"""Boards in trouble: does the player overrate them, and what would other choices there win? From tools/trouble.sh; the rule is in PLAN.md.

  python3 tools/trouble.py OUT     every OUT/SEED.csv with its .log (races, how many got into trouble)

Tetrises throughout. Errors are from resampling chunks' races 4,000 times; the share of races in trouble is held at its estimate."""
import csv, glob, re, sys, numpy as np
B = {}; races = found = died = 0
for f in sorted(glob.glob(sys.argv[1] + '/[0-9]*.csv')):
    a = re.search(r'races (\d+) in trouble (\d+) topped out (\d+)', open(f[:-3] + 'log').read()); races += int(a[1]); found += int(a[2]); died += int(a[3])
    for r in csv.reader(open(f)): B.setdefault((int(r[0]), int(r[1]), int(r[2])), []).append([int(r[8]), int(r[9]), int(r[10]), float(r[11]), int(r[12]), int(r[13]), float(r[7]), int(r[3])])
share = found / races; print(f'{races} races, {100 * share:.1f}% in trouble with 60 or more left, {100 * died / races:.1f}% topped out')
rng = np.random.default_rng(1)
def table(bad):
    K = [k for k in sorted(B) if k[2] == bad]; ways = 6 if bad else 1; M = max(r[1] for r in B[K[0]]) + 1
    A = np.full((len(K), 6, M, 6), np.nan)
    for i, k in enumerate(K):
        for w, p, pts, luck, lived, inn, v, left in B[k]: A[i, w, p] = pts / 1200, luck / 1200, lived <= left, inn, v / 1200, left
    return A
T, O = table(1), table(0)
def boot(x): x = x[~np.isnan(x)]; return x.mean(), x.mean(0) * 0 + x.std(ddof=1) / len(x) ** .5
def line(name, x, scale=1): m, e = boot(x); print(f'{name:58} {scale * m:+.3f} +/- {scale * e:.3f}'); return m, e
print(f'{len(T)} boards in trouble, {len(O)} ordinary, pieces left {T[:, 0, 0, 5].mean():.0f} and {O[:, 0, 0, 5].mean():.0f}')
line('average luck, trouble, player', T[:, 0, :, 1].mean(1)); line('average luck, ordinary, player', O[:, 0, :, 1].mean(1))
print('\n1. Result less value, Tetrises a board')
for w, n in ((0, 'with search'), (4, 'without search')):
    t = (T[:, w, :, 0] - T[:, w, :, 1] - T[:, w, :, 4]).mean(1); o = (O[:, w, :, 0] - O[:, w, :, 1] - O[:, w, :, 4]).mean(1)
    line(n + ': in trouble', t); line(n + ': ordinary', o); a, ea = boot(t); b, eb = boot(o); d, e = a - b, (ea * ea + eb * eb) ** .5
    print(f'{n + ": overrated by, a board":58} {-d:+.3f} +/- {e:.3f}\n{n + ": overrated by, A RACE":58} {-d * share:+.3f} +/- {e * share:.3f}')
print('\n2. Other choices in trouble, less the same player without them, Tetrises A RACE')
for w, z, n in ((1, 0, 'a 10th of the price'), (2, 0, 'a 100th of the price'), (3, 0, 'NES-trained network with search'), (5, 4, 'without search: NES-trained network')):
    d = T[:, w] - T[:, z]; m, e = line(n + ', luck out', (d[:, :, 0] - d[:, :, 1]).mean(1), share); line(n + ', plain', d[:, :, 0].mean(1), share)
print('\nway: Tetrises from a board in trouble (luck out), topped out before the last piece, with 20+ left as pieces lived, moves in trouble a game')
for w in range(6): print(w, f'{np.nanmean(T[:, w, :, 0] - T[:, w, :, 1]):.3f}  {100 * np.nanmean(T[:, w, :, 2]):.1f}%  {np.nanmean(T[:, w, :, 3]):.1f}')
