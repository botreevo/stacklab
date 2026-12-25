"""Ways of dealing luck in hunts, compared on paper, and the best one for a given push: python3 tools/bestdeal.py WORK [NAME...]     from hunts kept with DUMPS=1 by tools/pushluck.sh (WORK/NAME_*.deals7)
A deal is its seven chances of a ten (level 0, by the network). Going back from the last piece, three things are fitted as smooth curves of the chance the dealt piece left, for each number of pieces to come: tens, push spent (sum of mean squares) and deals still to come, under the rule in question.
What comes after a piece is learned from what came after it in the hunts, whatever rule dealt them. So one set of hunts does for every rule. A board is taken for its chance and the pieces to come, nothing else.
TABLE=file, with LEVELS=one level: keeps the best rule for src/pushten.c (WORTH=table). First line: the price, then y for 1, 2 and 3 types that work third from last. Then a line for each number of pieces to come before the deal, 4 to 100: what a piece that leaves chance e^u is worth, u = -24, -23.9, ... 0.
Best rule: at every deal the x that makes most of  tens - price x (push spent - P^2 x deals), all that's to come included. The price is set so that the push is P."""
import sys, os, glob, numpy as np
W = sys.argv[1]; names = sys.argv[2:]
def load():
    out = []
    for f in sorted(glob.glob(f'{W}/*.deals7')):
        if not glob.glob(f[:-6] + 'csv') or names and f.split('/')[-1].rsplit('_', 1)[0] not in names: continue
        a = np.fromfile(f, np.int32).reshape(-1, 10); g, h, k = a[:, 0], a[:, 1], a[:, 2]; q = a[:, 3:].copy().view(np.float32).astype(float); nxt = np.r_[(g[1:] == g[:-1]) & (h[1:] == h[:-1] - 1), False]; out.append((h, k, q, nxt))
    return out
D = load(); H = {}
base = 0; allh = np.concatenate([d[0] for d in D]); allk = np.concatenate([d[1] for d in D]); Q = np.concatenate([d[2] for d in D]); nxt = np.concatenate([d[3] for d in D])
rows = {h: np.flatnonzero(allh == h) for h in range(3, 101)}; pos = np.zeros(len(allh), int)
for h in rows: pos[rows[h]] = np.arange(len(rows[h]))
def softmax(x): e = np.exp(x - x.max(1, keepdims=True)); return e / e.sum(1, keepdims=True)
DEG = 3
def fit(lq, y): # y about exp(cubic in ln q), by Poisson regression; y may be 0
    m, s = lq.mean(), lq.std() + 1e-9; X = np.vander((lq - m) / s, DEG + 1); w = np.zeros(DEG + 1); w[-1] = np.log(y.mean() + 1e-12); w[-2] = 0; pen = np.diag([1e-3] * DEG + [0.]) * max(y.sum(), 1e-9) / 50
    lik = lambda w: (np.exp(np.clip(X @ w, -40, 10)) - y * (X @ w)).sum() + w @ pen @ w / 2; now = lik(w)
    for _ in range(60):
        mu = np.exp(np.clip(X @ w, -40, 10)); g = X.T @ (mu - y) + pen @ w; d = np.linalg.solve((X * mu[:, None]).T @ X + pen + 1e-12 * np.eye(DEG + 1), g); t = 1.
        while t > 1e-7 and not lik(w - t * d) < now: t /= 2
        if t <= 1e-7: break
        new = lik(w - t * d); w -= t * d
        if now - new < 1e-9 * abs(now): break
        now = new
    lo, hi = lq.min(), lq.max(); return lambda q: np.where(q > 0, np.exp(np.clip(np.vander(((np.clip(np.log(np.maximum(q, 1e-30)), lo, hi)) - m).ravel() / s, DEG + 1) @ w, -40, 10)).reshape(np.shape(q)), 0.)
def last(y, w): # third from last: worths y apart, w of four work. tens, mean square
    a = w * np.exp(y); z = 4 - w; return np.where(w > 0, a / (a + z), 0), y * y * w / 4 * (1 - w / 4)
def run(rule, third, keep=False): # rule(q, W3, h) -> x; third(w) -> y
    out = {}; w = Q[rows[3]].sum(1); y = third(w); p, ms = last(y, w); val = {3: (p, ms, np.ones(len(w)))}; G = {}; share = {}
    for h in range(4, 101):
        r = rows[h]; q = Q[r]; k = allk[r]; qk = q[np.arange(len(r)), k]; n = nxt[r]; use = qk > 0; to = pos[np.minimum(r + 1, len(allh) - 1)]
        cur = []
        for j in range(3): v = np.where(n, val[h - 1][j][np.where(n, to, 0)], 0.); cur.append(fit(np.log(qk[use]), v[use]))
        after = [f(q) for f in cur]; after[0] = np.minimum(after[0], 1); after[2] = np.minimum(after[2], h - 3); x = rule(q, after, h); p = softmax(x); ms = (x * x).mean(1); val[h] = ((p * after[0]).sum(1), (p * after[1]).sum(1) + ms, (p * after[2]).sum(1) + 1); G[h] = cur
        if keep: share[h] = x
    v = [val[100][j].mean() for j in range(3)]; res = (v[0], np.sqrt(v[1] / v[2]), v[2]); return (*res, G, share) if keep else res
centre = lambda x: x - x.mean(1, keepdims=True)
def logrule(s): return lambda q, W3, h: centre(s * np.log(np.maximum(q, .001 * q.max(1, keepdims=True)))), lambda w: np.full(len(w), 6.9078 * s)
def chance(s): return lambda q, W3, h: centre(s * q), lambda w: np.full(len(w), float(s))
def tilt(K): return lambda q, W3, h: centre(np.log1p(K * q)), lambda w: np.full(len(w), np.log1p(K))
def climb(V, price): # the x that makes most of sum p V - price x mean x^2
    best = None
    for start in (0., 2.5):
        x = np.zeros_like(V); x[np.arange(len(V)), V.argmax(1)] = start; x = centre(x); step = .5
        for i in range(80):
            p = softmax(x); new = 7 * p * (V - (p * V).sum(1, keepdims=True)) / (2 * price); x = x + (.6 if i < 50 else .3) * (np.clip(new, -12, 12) - x)
        x = centre(x); J = (softmax(x) * V).sum(1) - price * (x * x).mean(1)
        if best is None: best, bJ = x, J
        else: t = J > bJ; best = np.where(t[:, None], x, best); bJ = np.maximum(J, bJ)
    return best
grid = np.linspace(0, 12, 2401)
def bestrule(price, P):
    def third(w): y = np.zeros(len(w)); return np.choose(w.astype(int), [0, *(grid[np.argmax(last(grid, np.full(len(grid), float(k)))[0] - price * last(grid, np.full(len(grid), float(k)))[1])] for k in (1, 2, 3)), 0]).astype(float)
    return lambda q, A, h: climb(A[0] - price * (A[1] - P * P * A[2]), price), third
def even(P): # the same push at every deal
    def rule(q, A, h):
        V = A[0]; x = centre(V); f = lambda x: P * x / np.maximum(np.sqrt((x * x).mean(1, keepdims=True)), 1e-30); x = f(x)
        for _ in range(60): p = softmax(x); x = f(p * (V - (p * V).sum(1, keepdims=True)) * 7)
        return np.where((V.max(1) - V.min(1) > 0)[:, None], x, 0)
    return rule, lambda w: np.where((w > 0) & (w < 4), P / np.sqrt(np.maximum(w / 4 * (1 - w / 4), 1e-9)), 0)
def solve(make, P, lo, hi, up=True, it=22): # the setting whose push is P
    for _ in range(it):
        m = np.sqrt(lo * hi); r = run(*make(m))
        if abs(r[1] / P - 1) < .002: break
        if (r[1] < P) == up: lo = m
        else: hi = m
    return m, r
if __name__ == '__main__':
    print(len(allh), 'deals; at 100 to come', len(rows[100]), 'at 20', len(rows[20]), 'at 3', len(rows[3]), flush=True)
    print('level 0: %.3f%%' % (100 * run(*logrule(0.))[0]))
    if 'LEVELS' not in os.environ:
     for l, s, t in ((1, .061626, 2.34), (2, .11957, 4.76), (5, .27657, 24.45), (10, .5608, 80.22), (20, 1.4691, 99.44)): r = run(*logrule(s)); print(f'check, today at {l}: {100 * r[0]:.2f}% (played {t}), push {r[1]:.4f} for {.0425 * l:.4f}, deals {r[2]:.1f}', flush=True)
    for l in map(int, os.environ.get('LEVELS', '1 2 5 10').split()):
        P = .0425 * l
        for n, make, lo, hi, up in (('chance', chance, .1, 300, True), ('1 + K q', tilt, .1, 1e6, True), ('best', lambda c: bestrule(c, P), .0003, 2, False)):
            if n != 'best' and 'TABLE' in os.environ: continue
            m, r = solve(make, P, lo, hi, up); print(f'{l:3d} {n:8s} setting {m:.4g}: {100 * r[0]:.2f}%, push {r[1]:.4f}, deals {r[2]:.1f}', flush=True)
        if 'TABLE' in os.environ:
            _, _, _, G, _ = run(*bestrule(m, P), keep=True); y = bestrule(m, P)[1](np.array([1., 2, 3])); u = np.exp(np.linspace(-24, 0, 241))
            with open(os.environ['TABLE'], 'w') as f:
                print(f'{m:.6g}', *(f'{v:.4f}' for v in y), file=f)
                for h in range(4, 101): a, b, c = (g(u) for g in G[h]); print(*(f'{v:.7g}' for v in np.minimum(a, 1) - m * (b - P * P * np.minimum(c, h - 3))), file=f)
            continue
        r = run(*even(P)); print(f'{l:3d} same push every deal: {100 * r[0]:.2f}%, push {r[1]:.4f}, deals {r[2]:.1f}', flush=True)
