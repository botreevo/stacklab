"""How much of what playouts know a network's search captures: python3 tools/learnable.py START.csv [NAME=NEW.csv ...]
The files are the same held-out landings valued by src/revalue.c with each network, the starting network first. Each half of a landing's playouts is a mean.
Worth: the playouts' points gained by the network's choices over the starting network's, a position, unbiased as no choice saw the playouts.
100% is a perfect learner: it knows every landing's true mean, but not the playouts' noise. That can't be measured directly, so a model gives it:
true gap = line in the search's gap + a landing's own error, spread as a scaled Student t. Line and spread come from products of the two halves, so noise isn't in
them. Choosing by one half, shrunk to the line, and valuing by the other half can be measured. The model only says how many times more a perfect learner gets.
RATE is positions with a rival a race (142.8 = 42% of 340). HOLES=n keeps only boards with n holes or more, and still counts by the race.
ERRORS=1 also prints the error left in the search's gaps."""
import csv, os, sys, numpy as np
RATE = float(os.environ.get('RATE', 142.8)) / 1200; rng = np.random.default_rng(1)
def load(f):
    P = {}
    for r in csv.reader(open(f)): P.setdefault((int(r[0]), int(r[1]), int(r[2])), []).append([float(r[6]), float(r[11]), float(r[12])])
    return P
def table(P, keys): # positions x 4 landings: search value, halves; absent landings nan
    A = np.full((len(keys), 4, 3), np.nan)
    for i, k in enumerate(keys): A[i, :len(P[k])] = P[k]
    return A
def rows(A): # gaps to the search's own first choice, that one put first
    o = np.argsort(-np.where(np.isnan(A[..., 0]), -np.inf, A[..., 0]), axis=1, kind='stable'); B = np.take_along_axis(A, o[..., None], 1); return B - B[:, :1]
EDGE = [0, 5, 10, 20, 35, 1e9] # the error grows with the gap, so it's measured apart in each of these ranges of it
def model(G):
    s, a, b = np.moveaxis(G[:, 1:], -1, 0); m = ~np.isnan(s); z = (a + b) / 2; slope, c = np.polyfit(s[m], z[m], 1); line = slope * s + c
    ra, rb = a - line, b - line; bin_ = np.digitize(-np.where(m, s, 0), EDGE[1:-1]); gap = np.zeros(s.shape); noise = np.zeros(s.shape); V = []
    for x in range(len(EDGE) - 1):
        u = m & (bin_ == x); gap[u] = max((ra[u] * rb[u]).mean(), 1); noise[u] = ((ra[u] - rb[u]) ** 2).mean() / 2; V.append((u.sum(), gap[u][0] ** .5, noise[u][0] ** .5))
    p = m[:, :2].all(1); shared = (ra[p, 0] * rb[p, 1] + rb[p, 0] * ra[p, 1]).mean() / 2 / np.sqrt(gap[p, 0] * gap[p, 1]).mean() # two rivals share the choice's own error
    return dict(slope=slope, c=c, line=line, gap=gap, noise=noise, shared=min(max(shared, 0), 1), s=s, m=m, bins=V, w=gap / np.maximum(gap + noise, 1e-9))
def gain(x, m, y): # choose by x (choice at 0), value by y
    x = np.where(m, x, -np.inf); q = x.argmax(1); return np.where(x.max(1) > 0, y[np.arange(len(y)), q], 0)
def left(T): # a position's sum of what the search's gaps to landing 0 miss of the playouts', after their best line, one half times the other, so without noise; and its rivals
    g, a, b = [(t - t[:, :1])[:, 1:] for t in (T[..., 0], T[..., 1], T[..., 2])]; m = ~np.isnan(g); slope, c = np.polyfit(g[m], ((a + b) / 2)[m], 1)
    return np.where(m, (a - slope * g - c) * (b - slope * g - c), 0).sum(1), m.sum(1)
def simulate(M, df, reps=40): # the model's perfect gain and its gain by choosing with one half's noise
    m = M['m']; k = np.sqrt((df - 2) / df); h = M['shared']; perfect = []; noisy = []
    for _ in range(reps):
        e = (np.sqrt(1 - h) * rng.standard_t(df, m.shape) - np.sqrt(h) * rng.standard_t(df, len(m))[:, None]) * k * np.sqrt(M['gap']); t = M['line'] + e
        y = t + (rng.normal(0, 1, m.shape) - rng.normal(0, 1, len(m))[:, None]) * np.sqrt(M['noise'] / 2)
        perfect.append(gain(t, m, t).mean()); noisy.append(gain(M['line'] + M['w'] * (y - M['line']), m, t).mean())
    return np.mean(perfect), np.mean(noisy)
if __name__ == '__main__':
    names = ['start'] + [a.split('=')[0] for a in sys.argv[2:]]; F = [load(sys.argv[1])] + [load(a.split('=', 1)[1]) for a in sys.argv[2:]]; keys = sorted(F[0])
    if least := int(os.environ.get('HOLES', 0)):
        H = {}
        for r in csv.reader(open(sys.argv[1])):
            if r[4] == '0': g = [int(r[7][3 * y:3 * y + 3], 16) for y in range(20)]; H[tuple(map(int, r[:3]))] = sum(bool(any(g[k] >> x & 1 for k in range(y))) and not g[y] >> x & 1 for y in range(20) for x in range(10))
        n = len(keys); keys = [k for k in keys if H[k] >= least]; RATE *= len(keys) / n
    T = [table(f, keys) for f in F]; race = {r: i for i, r in enumerate(dict.fromkeys(k[:2] for k in keys))}; at = np.array([race[k[:2]] for k in keys]); n = len(race)
    W = rng.multinomial(n, [1 / n] * n, 2000); N = np.bincount(at, minlength=n)
    boot = lambda v: (W @ np.bincount(at, v, n) / (W @ N))
    y = T[0][..., 1:].mean(2); pick = [np.nanargmax(t[..., 0], 1) for t in T]; I = np.arange(len(keys)); base = y[I, pick[0]]
    M = model(rows(T[0])); G = rows(T[0]); line, w = M['line'], M['w']
    got = (gain(line + w * (G[:, 1:, 1] - line), M['m'], G[:, 1:, 2]) + gain(line + w * (G[:, 1:, 2] - line), M['m'], G[:, 1:, 1])) / 2
    print(f"{len(keys)} positions, {n} races. True gap = {M['slope']:.2f} x search's {M['c']:+.1f}, share of error that is the choice's own {M['shared']:.2f}")
    for lo, hi, v in zip(EDGE, EDGE[1:], M['bins']): print(f"  gap {lo:2.0f} to {'more' if hi > 1e8 else int(hi)}: {v[0]:6} landings, true error sd {v[1]:5.1f}, one half's noise {v[2]:5.1f}")
    print(f"chosen by one half, valued by the other: {got.mean():+.2f} +/- {boot(got).std():.2f} points a position")
    R = [np.divide(*simulate(M, df)) for df in (3, 6, 100)]; top = got.mean() * R[1]
    print(f"perfect learner (100%): {top:.2f} +/- {boot(got).std() * R[1]:.2f} points a position = {top * RATE:.3f} Tetrises a race; {R[1]:.2f} times the line above, {min(R):.2f} to {max(R):.2f} by the spread's shape")
    for x, q in list(zip(names, pick))[1:]:
        v = y[I, q] - base; d = boot(v); print(f"{x:22} changes {100 * (q != pick[0]).mean():4.1f}%  worth {v.mean():+.2f} +/- {d.std():.2f} points a position = {v.mean() * RATE:+.3f} +/- {d.std() * RATE:.3f} Tetrises a race, {100 * v.mean() / top:.0f} +/- {100 * d.std() / top:.0f}%")
    # networks named KIND-EIGHTHS-SEED: seeds averaged, and the plan's paired steps. The error is over held-out races; the seeds' own spread is shown beside it
    V = {}
    for x, q in list(zip(names, pick))[1:]:
        p = x.split('-')
        if len(p) == 3 and p[1].isdigit(): V.setdefault((p[0], int(p[1])), []).append(boot(y[I, q] - base) * RATE); V[p[0], int(p[1])][-1] = ((y[I, q] - base).mean() * RATE, V[p[0], int(p[1])][-1])
    if V:
        m = {k: np.mean([a for a, _ in v]) for k, v in V.items()}; B = {k: np.mean([b for _, b in v], 0) for k, v in V.items()}; full = top * RATE; kinds = list(dict.fromkeys(k for k, _ in V))
        show = lambda t, a, b: print(f"{t:44} {a:+.3f} +/- {b.std():.3f} Tetrises a race, {a / b.std():+.1f} errors, {100 * a / full:+.0f} points of share")
        print("seeds averaged:")
        for (k, e), v in sorted(V.items()): show(f"{k}, {e} eighths (seeds {', '.join(f'{a:+.3f}' for a, _ in v)})", m[k, e], B[k, e])
        for k in kinds:
            E = sorted(e for j, e in V if j == k); L = np.log2(E)
            for a, b in zip(E, E[1:]): show(f"{k}, {b} eighths less {a}", m[k, b] - m[k, a], B[k, b] - B[k, a])
            if len(E) > 2: show(f"{k}, mean of the last two doublings", (m[k, E[-1]] - m[k, E[-3]]) / 2, (B[k, E[-1]] - B[k, E[-3]]) / 2)
            if len(E) > 2:
                s, c = np.polyfit(L, [m[k, e] for e in E], 1); S = np.polyfit(L, np.array([B[k, e] for e in E]), 1); show(f"{k}, line's gain a doubling", s, S[0])
                for f in (2, 4, 8, 16): u = np.log2(E[-1] * f); d = S[0] * u + S[1]; print(f"  line at {f:2} times the labels: {s * u + c:+.3f} ({np.quantile(d, .025):+.3f} to {np.quantile(d, .975):+.3f}), {100 * (s * u + c) / full:.0f}%")
        for e in sorted({e for _, e in V}):
            for k in kinds:
                if k != 'same' and (k, e) in V and ('same', e) in V: show(f"{k} less same, {e} eighths", m[k, e] - m['same', e], B[k, e] - B['same', e])
    if os.environ.get('ERRORS'): # error variance left in the search's gaps, points squared; each less the first network named
        E = [left(t) for t in T]; k = W @ np.bincount(at, E[0][1], n); S = [(e.sum() / m.sum(), W @ np.bincount(at, e, n) / k) for e, m in E]
        for x, (v, b) in zip(names, S): print(f"{x:22} error left {v:.0f} +/- {b.std():.0f}")
        K = {}
        for x, z in list(zip(names, S))[1:]: K.setdefault(x.rsplit('-', 1)[0], []).append(z)
        K = {x: (np.mean([a for a, _ in z]), np.mean([b for _, b in z], 0)) for x, z in K.items()}; first = next(iter(K))
        for x in list(K)[1:]: d = K[x][0] - K[first][0]; print(f"{x} less {first}: error left {d:+.1f} +/- {(K[x][1] - K[first][1]).std():.1f}, {100 * d / K[first][0]:+.1f}%")
