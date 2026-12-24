"""python3 tools/holelook_read.py WORK : what holelook.sh found. PLAN.md, "More thinking on boards with holes"."""
import sys, numpy as np
W = sys.argv[1] + '/'; N = [int(x) for x in open(W + 'counts').read().split()]; RACES = 2048
NAMES = 'record .0001 .00003 .00001 .000003 .00003,95% .00001,95% .000003,95%,6 four:2,2 four:4,2 four:4,3'.split(); S = len(NAMES)
P = []
for i in range(100):
    def values(k, n):
        d = {}
        for l in open(f'{W}p{i}.v{k}'):
            x = l.split(); m = int(x[3]); d[tuple(x[:2])] = np.array(x[4:], float).reshape(m, 2, n)
        return d
    v1, v2 = values(1, 64), values(2, 1024)
    for l in open(f'{W}p{i}.look'):
        x = l.split()
        if x[0] != 'C': continue
        k = (x[1], x[2]); pick = np.array(x[7::2], int); ms = np.array(x[8::2], float) / 1e3
        g = np.zeros(S)
        if pick.any(): m = v2[k][:, 1].mean(1); g = m[pick] - m[0]
        P.append(dict(race=int(x[1]), left=int(x[2]), holes=int(x[3]), height=int(x[4]), gap=float(x[6]), pick=pick, ms=ms, g=g, v=v1.get(k), two=i < 75))
assert len(P) >= 7900; print(len(P), 'positions; a race has', [round(n / RACES, 1) for n in N], 'with 2+, no and 1 hole')
race = np.array([p['race'] for p in P]); two = np.array([p['two'] for p in P]); G = np.array([p['g'] for p in P]); T = np.array([p['ms'] for p in P]); C = np.array([(p['pick'] != 0) for p in P])
gap = np.array([p['gap'] for p in P]); hi = np.array([p['height'] for p in P]); ho = np.array([p['holes'] for p in P])
def err(x, r): # of the mean, by race
    _, i = np.unique(r, return_inverse=True); s = np.bincount(i, x - x.mean()); return np.sqrt((s ** 2).sum()) / len(x)
def table(title, m, a_race): # m: positions; a_race: how many such in a race
    if m.sum() < 50: return
    print(f'\n{title}: {m.sum()} positions, {a_race:.1f} a race\n  {"":16}{"changed":>8}{"ms":>8}{"points":>16}{"Tetrises a race":>20}{"extra time":>12}{"odd":>8}{"even":>17}')
    for s in range(S):
        g = G[m, s]; k = a_race / 1200; r = race[m]; o = r % 2 == 1
        print(f'  {NAMES[s]:16}{100 * C[m, s].mean():7.1f}%{T[m, s].mean():8.1f}{g.mean():+9.2f} ± {err(g, r):4.2f}{g.mean() * k:+12.4f} ± {err(g, r) * k:.4f}{(T[m, s].mean() - (T[m, 0].mean() if s else T[m, 0].mean())) * a_race / 1e3 / BASE:+10.2f}x{g[o].mean() * k:+9.4f}{g[~o].mean() * k:+9.4f} ± {err(g[~o], r[~o]) * k:.4f}')
BASE = .82e-3 * 340 # seconds a race, the record player with SWIFT=2
rate = {True: N[0] / RACES, False: N[1] / RACES}
for t, n in ((True, 'Two or more holes'), (False, 'No holes')):
    m = two == t; table(n, m, rate[t])
    for a, b in ((0, 3), (3, 10), (10, 30), (30, 1e9)): q = m & (gap >= a) & (gap < b); table(f'{n}, gap {a} to {b:g}', q, rate[t] * q.sum() / m.sum())
    for a, b in ((0, 8), (8, 11), (11, 21)): q = m & (hi >= a) & (hi < b); table(f'{n}, height {a} to {b - 1}', q, rate[t] * q.sum() / m.sum())
for a, b in ((2, 4), (4, 8), (8, 99)): q = two & (ho >= a) & (ho < b); table(f'{a} to {b - 1} holes', q, rate[True] * q.sum() / two.sum())
print('\nChoosing by playouts while playing, judged by the other half of 64 (30 pieces); weighted against no change as playrace.c does, spread 27, noise as measured')
for t in (True, False):
    for within in (0, 1):
        for n in (8, 16, 32):
            g = np.zeros(len(P)); m = two == t; ch = 0; noise = []
            for i in np.flatnonzero(m):
                v = P[i]['v']
                if v is None: continue
                d = v - v[0]; 
                for a, b in ((slice(0, n), slice(32, 64)), (slice(32, 32 + n), slice(0, 32))):
                    x = d[:, within, a]; e = x[1:].std(1, ddof=1).mean(); noise.append(e); w = 27 ** 2 / (27 ** 2 + e ** 2 / n)
                    y = w * x.mean(1); y[1:] -= (1 - w) * min(P[i]['gap'], 60); j = y.argmax(); g[i] += d[j, 1, b].mean() / 2; ch += (j != 0) / 2
            k = rate[t] / 1200; print(f"  {'2+ holes' if t else 'no holes'} {n:3} playouts of {(10, 30)[within]} pieces: noise {np.mean(noise):4.0f}, changed {100 * ch / m.sum():4.1f}%, {g[m].mean():+.2f} points, {g[m].mean() * k:+.4f} ± {err(g[m], race[m]) * k:.4f} Tetrises a race")
