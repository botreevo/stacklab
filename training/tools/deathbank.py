"""How much could better choices win on boards at risk in 1,000-piece races, and in what time? Reads src/deathbank.c's files.
  python3 tools/deathbank.py PLAYOUTS FILE...
Half of a landing's playouts choose and the other half judge, then the other way round, so no choice is judged by the pieces it was made on.
Errors are by race, or by move if that is larger. big10 is the ten largest moves' share of the summed squares: near 1, the error itself isn't to be trusted."""
import sys, numpy as np
N = int(sys.argv[1]); P = []; races = 0; early = 0; moves = 0
for f, name in enumerate(sys.argv[2:]):
    d = open(name, 'rb').read(); i = 0
    while i + 20 <= len(d):
        h = np.frombuffer(d, np.int32, 5, i); i += 20
        if h[1] == -1: races += 1; early += h[3]; moves += h[2]; continue
        w, risk, us, l3, l4 = np.frombuffer(d, np.float32, 5, i); i += 20; k = h[4]
        if k > 1: x = np.frombuffer(d, np.float32, k * (3 + 2 * N), i).reshape(k, -1); i += 4 * x.size; P.append((f * 1000000 + h[0], w, risk, us, k, x[:, 3:3 + N], x[:, 3 + N:], h[3], h[1], x[:, :3], l3, l4))
        else: P.append((f * 1000000 + h[0], w, risk, us, 1, None, None, h[3], h[1], None, 0, 0))
race = np.array([p[0] for p in P]); _, race = np.unique(race, return_inverse=True); w = np.array([p[1] for p in P]); risk = np.array([p[2] for p in P]); us = np.array([p[3] for p in P]); k = np.array([p[4] for p in P])
print(f'{races} races, {early} died early ({100 * early / races:.1f}%), {len(P)} boards taken standing for {w.sum():.0f} of {moves} moves; {us.sum() / 1e6 / 3600:.2f} core-hours of playouts')
def pick(n, only=None): # gain in points of a choice by n playouts a landing, judged by the other half; and the part of it that is deaths, at what they cost
    G = np.zeros(len(P)); D = np.zeros(len(P)); C = np.zeros(len(P))
    for j, p in enumerate(P):
        if p[4] < 2 or (only is not None and not only[j]): continue
        v, d = p[5], p[6]; H = N // 2
        for a in (0, H):
            b = H - a; m = v[:, a:a + n].mean(1); m = m - m[0]; se = (v[:, a:a + n] - v[0, a:a + n]).std(1, ddof=1) / n ** .5; m = np.where(np.arange(p[4]) > 0, m - Z * se, 0); c = int(np.argmax(m))
            if c: G[j] += (v[c, b:b + H] - v[0, b:b + H]).mean() / 2; D[j] += (d[c, b:b + H] - d[0, b:b + H]).mean() / 2; C[j] += .5
    return G, D, C
def err(x): s = np.bincount(race, x, minlength=races); return max(s.std(ddof=1) * races ** .5, (x ** 2).sum() ** .5) / races
edges = [0, .007, .01, .015, .02, .03, .05, .1, 1.01]; H = N // 2
for Z in (0, 1):
    print(f'\nchange only if ahead by {Z} errors, {H} playouts a landing. big10 over .5: not to be trusted'); G, D, C = pick(H); x = G * w / 1200; t = us / 2 * w / moves / 1e6
    def line(name, m, x=x, D=D, C=C, t=t):
        if m.any(): print(f'{name:22} {m.sum():6} boards, {100 * w[m].sum() / moves:6.2f}% of moves, {x[m].sum() / races:+.3f} ± {err(x * m):.3f} a race, big10 {np.sort((x * m) ** 2)[-10:].sum() / max(1e-9, (x[m] ** 2).sum()):.2f}, deaths {100 * (D * w * m).sum() / races:+.2f} ± {100 * err(D * w * m):.2f} points, changes {(C * w * m).sum() / races:.2f} a race, {t[m].sum():.4f} s a move')
    for a, b in zip(edges, edges[1:]): line(f'risk {a:.3f} to {b:.3f}', (risk >= a) & (risk < b))
    print()
    for a in edges[:-1]: line(f'all at {a:.3f} or more', risk >= a)
    print(); n = H // 2
    while n >= 8:
        G, D, C = pick(n)
        for a in (.015, .02, .03): line(f'{n} playouts, {a} up', risk >= a, G * w / 1200, D, C, us * n / N * w / moves / 1e6)
        n //= 2
print('\nno playouts: the best landing by a deeper look, judged by all the playouts')
for name, column, cost in (('three ahead', 1, [10]), ('four ahead', 2, [11]), ('weighted', 3, [10, 11])): # weighted: Turbo3's line in the three gaps, fitted at 340 pieces
    G = np.zeros(len(P)); D = np.zeros(len(P)); C = np.zeros(len(P))
    for j, p in enumerate(P):
        if p[4] < 2: continue
        v = p[9] - p[9][0]; v = np.c_[v, np.where(np.arange(p[4]) > 0, v @ [.13, -1.27, 1.90] - 2.24, 0)]; c = int(np.argmax(v[:, column]))
        if c: G[j] = (p[5][c] - p[5][0]).mean(); D[j] = (p[6][c] - p[6][0]).mean(); C[j] = 1
    t = np.array([sum(p[q] for q in cost) for p in P]) * w / moves / 1e6
    for a in (0, .01, .015, .02, .03, .05): line(f'{name}, {a} up', risk >= a, G * w / 1200, D, C, t)
