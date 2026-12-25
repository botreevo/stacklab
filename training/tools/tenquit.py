"""For src/tenquit.c: python3 tools/tenquit.py OUT.cost NAME...    each NAME.f32 from PATHS and NAME.keep from KEEP, of games by the chance alone (or, with OLD=file.cost, of games by that file's rule: NAME.csv is read for who gave up).
What going on from a board will cost, in chance: the price of the pieces until its hunt is over, and the chance thrown away if it's given up. The price and the rule for giving up are worked out on half of the games, by the chance and the pieces to come.
Fitted twice, on all the board says (the network's last 64 sums) and on the chance and pieces to come alone. How much more the first explains, on games held out, is how much there is for different moves to use."""
import sys, os, numpy as np, torch
def curve(q, y):  # the mean of y by the chance q, in 40 groups of equal size, made to rise: (q's, y's) to go between
    o = np.argsort(q); parts = np.array_split(o, min(40, max(2, len(o) // 200))); x = [q[p].mean() for p in parts]; b = []
    for p in parts:
        b.append([y[p].mean(), len(p), 1])
        while len(b) > 1 and b[-2][0] > b[-1][0]: u, n, k = b.pop(); v = b[-1]; v[0] = (v[0] * v[1] + u * n) / (v[1] + n); v[1] += n; v[2] += k
    return np.array(x), np.concatenate([[v] * k for v, _, k in b])
def backwards(P, stop, hit, r):
    worth = np.zeros(len(P)); keep = {}
    for i in range(99, -1, -1):
        on = stop > i; worth = np.where(on, np.where(stop == i + 1, hit, worth) - r, 0.); s = on & (P[:, i] > 0)
        if not i: return keep, worth[on].mean()
        if s.sum() < 400: continue
        keep[i] = c = curve(P[s, i], worth[s]); worth[s] = np.where(np.interp(P[s, i], *c) > 0, worth[s], 0)  # given up, or as it went: past a chance known exactly there's no choice left
def solve(P, stop, hit):
    lo, hi = .5 * hit.sum() / stop.sum(), 4 * hit.sum() / stop.sum()
    for _ in range(12): m = (lo + hi) / 2; k, v = backwards(P, stop, hit, m); lo, hi = (m, hi) if v > 0 else (lo, m)
    return m, k
out, names = sys.argv[1], sys.argv[2:]; REAL = float(os.environ.get('REAL', 1)); torch.manual_seed(1); K = np.dtype([('game', '<i4'), ('n', '<i4'), ('q', '<f4'), ('h', '<f4', 64)])
a = np.concatenate([np.fromfile(n + '.f32', '<f4').reshape(-1, 102) for n in names]); z = np.concatenate([np.fromfile(n + '.keep', K) for n in names]); first = z['game'].min() // 10000 * 10000
P = np.concatenate([np.maximum(a[:, :100], 0) * 12.25 * REAL, np.zeros((len(a), 1), 'f4')], 1); z['q'] *= REAL; stop = a[:, 100].astype(int); hit = a[:, 101] * 12.25; half = np.arange(len(a)) % 2 == 0
r, keep = solve(P[half], stop[half], hit[half]); rule = lambda i, q: np.interp(q, *keep[i]) > 0 if i in keep else q > 0; up = np.zeros((len(a), 101), bool)
for i in range(1, 100): up[:, i] = ~rule(i, P[:, i]) & (P[:, i] > 0)
flat = lambda t, q: (t.sum() / q.sum(), t.sum() / q.sum() * np.std(t / t.mean() - q / q.mean()) / len(t) ** .5)
until = np.zeros((len(a), 101), int); until[:, 100] = stop; gave = np.zeros((len(a), 101), bool) # until[:, i]: when a hunt going on from board i ends, and whether by giving up
for i in range(99, -1, -1): u = up[:, i + 1] & (i + 1 < stop); until[:, i] = np.where(u, i + 1, until[:, i + 1]) if i < 99 else stop; gave[:, i] = u | gave[:, i + 1] if i < 99 else False
B = ~half; t, q = until[:, 0], np.where(gave[:, 0], 0, hit); print('games %d, price 1/%.0f; the other half: all to the end %.0f ± %.0f pieces a ten, best rule %.0f ± %.0f, %.1f pieces a hunt' % (len(a), 1 / r, *flat(stop[B], hit[B]), *flat(t[B], q[B]), t[B].mean()))
index = {g: k for k, g in enumerate(np.concatenate([np.arange(int(n.split('/')[-1]), int(n.split('/')[-1]) + len(np.fromfile(n + '.f32', '<f4')) // 102) for n in names]))}
g = np.array([index[k] for k in z['game']]); i = 100 - z['n']; e = until[g, i]; on = (i < stop[g]) & (z['q'] > 0); cost = r * (e - i) + np.where(gave[g, i], P[g, np.minimum(e, 100)], 0)
z, g, cost = z[on], g[on], cost[on]; y = torch.tensor((cost / (r * z['n'])).astype('f4')); x = torch.tensor(np.concatenate([z['h'], np.log(z['q'] + 1e-7)[:, None], z['n'][:, None] / 100], 1).astype('f4')); mean, sd = x.mean(0), x.std(0) + 1e-3; x = (x - mean) / sd; held = torch.tensor(g % 10 == 1); w = torch.tensor(z['n'] / 100.).float()
class Net(torch.nn.Module):
    def __init__(s): super().__init__(); s.a = torch.nn.Linear(66, 32); s.c = torch.nn.Linear(32, 32); s.e = torch.nn.Linear(32, 1)
    def forward(s, x): h = torch.nn.functional.softsign(s.a(x)); return torch.sigmoid(s.e(torch.nn.functional.softsign(s.c(h))))[:, 0]
def fit(x, epochs):
    net = Net(); opt = torch.optim.Adam(net.parameters(), .002); tr = (~held).nonzero()[:, 0]; B = 4096; total = epochs * (len(tr) // B); k = 0
    for _ in range(epochs):
        for j in tr[torch.randperm(len(tr))].split(B):
            for v in opt.param_groups: v['lr'] = .002 * (1 - .95 * min(1, k / total))
            loss = (w[j] ** 2 * (net(x[j]) - y[j]) ** 2).mean(); opt.zero_grad(); loss.backward(); opt.step(); k += 1
    return net
E = int(os.environ.get('EPOCHS', 6)); only = x.clone(); only[:, :64] = 0; full, bare = fit(x, E), fit(only, E); n = torch.tensor(z['n'])
with torch.no_grad(): u, v = full(x), bare(only)
yy = lambda p: ((w[held] * (p[held] - y[held])) ** 2).mean(); print('boards %d; what is left unexplained, held out: %.5f by chance and pieces, %.5f with the board: %.1f%% of it explained' % (len(y), yy(v), yy(u), 100 * (1 - yy(u) / yy(v))))
for lo, hi in ((80, 100), (60, 80), (40, 60), (20, 40), (8, 20)):
    m = held & (n >= lo) & (n < hi); d = ((u - v) * n)[m]; print(f'{lo}-{hi} to come: cost {float((y * n)[m].mean()):.1f} pieces, differs between boards alike in chance by {float(d.std()):.2f} pieces; median chance {float(np.median(z["q"][m.numpy()])) / r:.1f} pieces')
f = lambda t: t.numpy().astype('<f4').tobytes()
for net, name in ((full, out), (bare, out + '.chance')):  # the second plays by the chance alone, and gives up by it and the pieces to come
    s = net.state_dict(); m, k = mean, 1 / sd
    if net is bare: k = k.clone(); k[:64] = 0
    open(name, 'wb').write(np.float32(r).tobytes() + f(m) + f(k) + f(s['a.weight']) + f(s['a.bias']) + f(s['c.weight']) + f(s['c.bias']) + f(s['e.weight']) + f(s['e.bias']))
