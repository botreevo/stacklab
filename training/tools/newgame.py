"""When to suggest a new game: the most hits of a target per piece played (PLAN.md, "The chance of each final count, shown live", part 3).
usage: python3 tools/newgame.py DIR [OUT.csv]     games from tools/levelgames.sh and forecasts from tools/level.py fit, both in DIR

A game stops when it hits (n or more Tetrises), tops out, ends or is quit. With r the best rate, going on from a board is worth the chance
of a hit less r for every piece still played, and quitting is worth 0. Found backwards over one half of the games: what followed is regressed on the
chance, for boards with about as many pieces left, and a board is given up when that comes out under 0. r is where a new game is worth
exactly 0. Everything is then scored on the other half."""
import csv, os, sys
import numpy as np
from level import boards, judge, D
def games(seed):
    b = boards(f'qW-{seed}'); f = f'{D}/n/newgame-{seed}.npy'
    if not os.path.exists(f): np.save(f, judge('ownW', b, 0).astype('f4'))
    p = np.load(f); g, i = b['game'].astype(int), 100 - b['left'].astype(int); n = g.max() + 1; P = np.zeros((n, 101, 11), 'f4'); P[g, i] = p; made = np.full((n, 101), -1); made[g, i] = b['made']
    H = np.zeros((n, 101), 'f4'); H[g, i] = 20 - (b['rows'] > 0).argmax(1) * (b['rows'].any(1)) - 20 * ~b['rows'].any(1)
    length = np.bincount(g, minlength=n); final = np.zeros(n, int); final[g] = b['final']; return P, made, length, final, H
def target(G, n): # chance of n or more at each board, the pieces until the game stops by itself, and whether that's a hit
    P, made, length, final, H = G; hit = final >= n; first = np.where(hit, 101, 0); alive = made >= 0
    done = (made >= n); at = np.where(done.any(1), done.argmax(1), length); return P[:, :, n:].sum(2), np.where(hit, at, length), hit, H
def basis(p, left, h, rich):
    q = np.log(p + 1e-4); k = np.linspace(np.quantile(q, .01), np.quantile(q, .99) + 1e-6, 10); x = [np.ones_like(q), q, p] + [np.maximum(q - v, 0) for v in k[1:-1]]
    if rich: x += [h, h * h / 10, h * q]
    return np.stack(x, 1), k
def solve(T, rich=False, iterations=14):
    p, stop, hit, h = T; n = len(p); lo, hi = 0., .5; mean = hit.sum() / stop.sum(); lo, hi = mean * .8, mean * 30
    for _ in range(iterations):
        r = (lo + hi) / 2; keep, y = backwards(T, r, rich)
        if y.mean() > 0: lo = r
        else: hi = r
    return r, keep
def backwards(T, r, rich): # keep[i]: whether to go on at board i, as a function of the chance (and height)
    p, stop, hit, h = T; y = np.zeros(len(p)); keep = {}
    for i in range(99, -1, -1):
        on = stop > i; last = stop == i + 1; y = np.where(on, np.where(last, hit * 1., y) - r, 0.)
        if i and on.sum() > 100:
            q = p[on, i]; x, k = basis(q, 100 - i, h[on, i], rich); c = np.linalg.lstsq(x, y[on], rcond=1e-8)[0]; go = (x @ c > 0) & (q > 0); keep[i] = (c, k); z = y[on]; z[~go] = 0; y[on] = z
    return keep, y
def play(T, rule): # pieces played and hits when rule(i, chance, height) says whether to go on; the first piece is always played
    p, stop, hit, h = T; n = len(p); on = np.ones(n, bool); end = stop.copy(); got = hit.copy()
    for i in range(1, 100):
        q = on & (stop > i); bad = q.copy(); bad[q] = ~rule(i, p[q, i], h[q, i]); end[bad] = i; got[bad] = False; on &= ~bad
    return got, end
def byKeep(keep, rich):
    def rule(i, q, h):
        if i not in keep: return q > 0
        c, k = keep[i]; l = np.log(q + 1e-4); x = [np.ones_like(l), l, q] + [np.maximum(l - v, 0) for v in k[1:-1]] + ([h, h * h / 10, h * l] if rich else []); return (np.stack(x, 1) @ c > 0) & (q > 0)
    return rule
def rate(got, end): # per 1,000 pieces, and its error
    r = got.sum() / end.sum(); return 1000 * r, 1000 * np.std(got - r * end) * len(end) ** .5 / end.sum()
if __name__ == '__main__':
    A, B = games(501), games(502); rows = []
    for n in range(1, 11):
        TA, TB = target(A, n), target(B, n); chance = TA[2].mean()
        if TA[2].sum() < 40: continue
        r, keep = solve(TA); r2, keep2 = solve(TA, True); start = float(np.median(TA[0][:, 0]))
        flat = max(np.geomspace(.2, 5, 60), key=lambda m: rate(*play(TA, lambda i, q, h: q >= m * start * (100 - i) / 100))[0])
        rules = {'never quit': lambda i, q, h: q > -1, 'quit when hopeless': lambda i, q, h: q > 0, 'chance / start < pieces left / 100': lambda i, q, h: q >= start * (100 - i) / 100, 'the same with the best multiple': lambda i, q, h: q >= flat * start * (100 - i) / 100, 'best rule': byKeep(keep, False), 'best rule, height known too': byKeep(keep2, True)}
        got = {k: play(TB, f) for k, f in rules.items()}; top = rate(*got['best rule'])[0]
        for k, (g, e) in got.items():
            v, s = rate(g, e); d = g - top / 1000 * e; rows.append(dict(target=f'{n} or more', games_that_reach_it_pct=f'{100 * TB[2].mean():.2f}', rule=k, multiple=f'{flat:.2f}' if 'multiple' in k else '', hits_per_1000_pieces=f'{v:.4f}', error=f'{s:.4f}', share_of_best_pct=f'{100 * v / top:.1f}', share_error=f"{100 * 1000 * np.std((g - v / 1000 * e) / e.sum() - (got['best rule'][0] - top / 1000 * got['best rule'][1]) / got['best rule'][1].sum()) * len(e) ** .5 / top:.1f}", pieces_a_game=f'{e.mean():.1f}', pieces_a_hit=f'{1000 / v:.0f}', best_r_times_100_over_start=f'{100 * r / start:.2f}')); print(*rows[-1].values(), sep=' | ', flush=True)
        for m in (90, 70, 50, 30, 20, 10): # the chance, over the starting chance, where the best rule gives up
            f = byKeep(keep, False); q = np.geomspace(1e-4, 1, 4000); ok = f(100 - m, q, None); print(f'   {m} left: goes on above {q[ok].min() / start if ok.any() else float("nan"):.2f} of the start')
    if len(sys.argv) > 2: w = csv.DictWriter(open(sys.argv[2], 'w', newline=''), list(rows[0]), lineterminator='\n'); w.writeheader(); w.writerows(rows)
