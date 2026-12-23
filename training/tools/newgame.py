"""When to suggest a new game: the most hits of a target per piece played (PLAN.md, "The chance of each final count, shown live", part 3).
usage: python3 tools/newgame.py DIR [OUT.csv]     games from tools/levelgames.sh and forecasts from tools/level.py fit, both in DIR
       python3 tools/newgame.py paths FIT.f32 TEST.f32 [OUT.csv]     any player and goal: 102 float32 a game, described at paths()
       python3 tools/newgame.py levels DIR OUT.csv     players of every level, all with the one forecast of browser/luck.js set to their average
The measure is pieces a hit, restarts allowed and every piece counted. OUT-cutoffs.csv has the chance to go on from, for each number of pieces left.

A game stops when it hits (n or more Tetrises), tops out, ends or is quit. With r the best rate, going on from a board is worth the chance
of a hit less r for every piece still played, and quitting is worth 0. Found backwards over one half of the games: what the next board is worth is regressed on the
chance, for boards with as many pieces left, and a board is given up when that comes out under 0. r is where a new game is worth
exactly 0. Everything is then scored on the other half."""
import csv, os, sys
import numpy as np
def many(seeds, *a): return [np.concatenate(v) for v in zip(*[games(s, *a) for s in seeds])]
EPS = 1e-6
def games(seed, name='qW', net='ownW', t=0):
    from level import boards, judge, D
    b = boards(f'{name}-{seed}'); f = f"{D}/n/newgame-{'' if name == 'qW' else name + '-'}{seed}.npy"
    if not os.path.exists(f): np.save(f, judge(net, b, t).astype('f4'))
    p = np.load(f); g, i = b['game'].astype(int), 100 - b['left'].astype(int); n = g.max() + 1; P = np.zeros((n, 101, 11), 'f4'); P[g, i] = p; made = np.full((n, 101), -1); made[g, i] = b['made']
    H = np.zeros((n, 101), 'f4'); H[g, i] = 20 - (b['rows'] > 0).argmax(1) * (b['rows'].any(1)) - 20 * ~b['rows'].any(1)
    length = np.bincount(g, minlength=n); final = np.zeros(n, int); final[g] = b['final']; return P, made, length, final, H
def target(G, n): # chance of n or more at each board, the pieces until the game stops by itself, and whether that's a hit
    P, made, length, final, H = G; hit = final >= n; first = np.where(hit, 101, 0); alive = made >= 0
    done = (made >= n); at = np.where(done.any(1), done.argmax(1), length); return P[:, :, n:].sum(2), np.where(hit, at, length), hit, H
def basis(p, left, h, rich):
    q = np.log(p + EPS); k = np.linspace(np.quantile(q, .02), np.quantile(q, .995) + 1e-6, 10); x = [np.ones_like(q), q, p] + [np.maximum(q - v, 0) for v in k[1:-1]]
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
    p, stop, hit, h = T; worth = np.zeros(len(p)); keep = {} # worth: of the board each game reached next, by its own fit
    for i in range(99, -1, -1):
        on = stop > i; y = np.where(on, np.where(stop == i + 1, hit * 1., worth) - r, 0.); worth = y
        if i and on.sum() > 100:
            q = p[on, i]; x, k = basis(q, 100 - i, h[on, i], rich); c = np.linalg.lstsq(x, y[on], rcond=1e-8)[0]; keep[i] = (c, k); worth = np.zeros(len(p)); worth[on] = np.where(q > 0, np.maximum(x @ c, 0), 0)
    return keep, y
def play(T, rule): # pieces played and hits when rule(i, chance, height) says whether to go on; the first piece is always played
    p, stop, hit, h = T; n = len(p); on = np.ones(n, bool); end = stop.copy(); got = hit.copy()
    for i in range(1, 100):
        q = on & (stop > i); bad = q.copy(); bad[q] = ~rule(i, p[q, i], h[q, i]); end[bad] = i; got[bad] = False; on &= ~bad
    return got, end
def byKeep(keep, rich):
    def rule(i, q, h):
        if i not in keep: return q > 0
        c, k = keep[i]; l = np.log(q + EPS); x = [np.ones_like(l), l, q] + [np.maximum(l - v, 0) for v in k[1:-1]] + ([h, h * h / 10, h * l] if rich else []); return (np.stack(x, 1) @ c > 0) & (q > 0)
    return rule
def rate(got, end): # per 1,000 pieces, and its error
    r = got.sum() / end.sum(); return 1000 * r, 1000 * np.std(got - r * end) * len(end) ** .5 / end.sum()
def paths(name): # 102 float32 a game: the chance with 100, 99, ... 1 pieces to come, before the piece is seen, -1 once decided; pieces played until then; hit or not, or the chance of one if that is known exactly by then (the pieces it still takes count too, on average)
    a = np.fromfile(name, '<f4').reshape(-1, 102); p = np.concatenate([a[:, :100], np.zeros((len(a), 1), 'f4')], 1); assert a[:, 100].min() >= 1 and a[:, 100].max() <= 100; return np.maximum(p, 0), a[:, 100].astype(int), a[:, 101], np.zeros_like(p)
def report(name, TA, TB, rich):
    r, keep = solve(TA); start = float(np.median(TA[0][:, 0])); rows = []
    flat = max(np.geomspace(.2, 5, 60), key=lambda m: rate(*play(TA, lambda i, q, h: q >= m * start * (100 - i) / 100))[0])
    rules = {'never quit': lambda i, q, h: q > -1, 'quit when hopeless': lambda i, q, h: q > 0, 'chance / start < pieces left / 100': lambda i, q, h: q >= start * (100 - i) / 100, 'the same with the best multiple': lambda i, q, h: q >= flat * start * (100 - i) / 100, 'best rule': byKeep(keep, False)}
    if rich: rules['best rule, height known too'] = byKeep(solve(TA, True)[1], True)
    got = {k: play(TB, f) for k, f in rules.items()}; top = rate(*got['best rule'])[0]
    for k, (g, e) in got.items():
        v, s = rate(g, e)
        if not v: continue
        rows.append(dict(target=name, games_that_reach_it_pct=f'{100 * TB[2].mean():.3f}', rule=k, multiple=f'{flat:.2f}' if 'multiple' in k else '', pieces_a_hit=f'{1000 / v:.1f}', error=f'{1000 / v * s / v:.1f}', pieces_a_hit_over_best=f'{top / v:.3f}', over_best_error=f"{top / v * 1000 * np.std((g - v / 1000 * e) / e.sum() / v - (got['best rule'][0] - top / 1000 * got['best rule'][1]) / got['best rule'][1].sum() / top) * len(e) ** .5:.3f}", quit_pct=f'{100 * (e < TB[1]).mean():.0f}', pieces_a_game=f'{e.mean():.1f}', price_a_piece=f'{r:.6g}', price_times_100_over_start=f'{100 * r / start:.2f}')); print(*rows[-1].values(), sep=' | ', flush=True)
    f = byKeep(keep, False); q = np.geomspace(1e-7, 1, 20000); cut = []
    for left in range(99, 0, -1): ok = f(100 - left, q, None); cut.append([name, left, f'{q[ok].min():.3g}' if ok.any() else '1', f'{q[ok].min() / start:.3f}' if ok.any() else ''])
    print('   goes on above, as a multiple of the starting chance:', ' '.join(f'{c[1]} left {c[3]}' for c in cut if c[1] in (90, 80, 70, 60, 50, 40, 30, 20, 10, 5, 2))); return rows, cut
RA = [('strong, slips 12.6%', 'rA'), ('strong, slips 6%', 'rB'), ('strong, slips 2.5%', 'rC'), ('strong', 'rD'), ('1,003 weights, slips 5%', 'rF'), ('1,003 weights', 'rE'), ('4,178 weights', 'rG')]
SHAPES = [(m, a) for a in (.5, .75, 1, 1.25, 1.5, 2) for m in np.round(np.arange(.3, 1.25, .1), 2)] # go on while chance / start >= m (left / 100)^a
def linear(m, a, start): return lambda i, q, h: q >= m * start * ((100 - i) / 100) ** a
def levels(out):
    from level import counts, table
    said = np.maximum.accumulate(table('level') @ np.arange(11)); rows = []; score = {}
    for title, name in RA:
        average = np.concatenate([counts(f'{name}-{s}')[:, 1] for s in (601, 602)]).mean(); t = np.interp(average, said, np.arange(201) / 200); A, B = games(601, name, 'level', t), games(602, name, 'level', t)
        for n in range(1, 11):
            TA, TB = target(A, n), target(B, n); hits = min(TA[2].sum(), TB[2].sum())
            if hits < 60: continue
            keep = solve(TA)[1]; start = float(np.median(TB[0][:, 0])); best = rate(*play(TB, byKeep(keep, False))); never = rate(*play(TB, lambda i, q, h: q > -1))[0]
            for s in SHAPES: score[title, n, s] = best[0] / rate(*play(TB, linear(*s, start)))[0]
            rows.append(dict(player=title, average=f'{average:.2f}', goal=n, games_that_reach_it_pct=f'{100 * TB[2].mean():.2f}', said_at_the_start_pct=f'{100 * start:.2f}', never_quit=f'{1000 / never:.1f}', best=f'{1000 / best[0]:.1f}', best_error=f'{1000 / best[0] * best[1] / best[0]:.1f}', simple_rule_quits_pct=f'{100 * (play(TB, linear(.6, 1, start))[1] < TB[1]).mean():.0f}', **{f'over best: {m} x (left/100)^{a}': f'{score[title, n, (m, a)]:.3f}' for m, a in ((.6, 1), (.8, 1), (1., 1))})); print(*rows[-1].values(), sep=' | ', flush=True)
    keys = sorted({k[:2] for k in score}); common = [k for k in keys if float(next(r for r in rows if (r['player'], r['goal']) == k)['games_that_reach_it_pct']) >= 2]
    for what, K in (('all goals', keys), ('goals made in 2% of games or more', common)):
        rank = sorted(SHAPES, key=lambda s: np.mean([score[(*k, s)] for k in K])); print(what, 'mean and worst over best:', *(f'{m} x (left/100)^{a}: {np.mean([score[(*k, (m, a))] for k in K]):.3f} {max(score[(*k, (m, a))] for k in K):.3f};' for m, a in rank[:6] + [(.6, 1), (.8, 1), (1., 1)]))
    w = csv.DictWriter(open(out, 'w', newline=''), list(rows[0]), lineterminator='\n'); w.writeheader(); w.writerows(rows)
if __name__ == '__main__':
    if sys.argv[1] == 'levels': sys.argv = [sys.argv[0], *sys.argv[2:]]; levels(sys.argv[2]); sys.exit()
    if sys.argv[1] == 'paths': jobs = [('goal', paths(sys.argv[2]), paths(sys.argv[3]), False)]; out = sys.argv[4:]
    else: A, B = many((501, 503, 504)), many((502, 505, 506)); jobs = [(f'{n} or more', target(A, n), target(B, n), True) for n in range(1, 9)]; out = sys.argv[2:]
    R = []; C = []
    for name, a, b, rich in jobs:
        if a[2].sum() >= 40: r, c = report(name, a, b, rich); R += r; C += c
    if out:
        w = csv.DictWriter(open(out[0], 'w', newline=''), list(R[0]), lineterminator='\n'); w.writeheader(); w.writerows(R)
        w = csv.writer(open(out[0][:-4] + '-cutoffs.csv', 'w', newline=''), lineterminator='\n'); w.writerows([['target', 'pieces_left', 'go_on_from_chance', 'over_the_starting_chance']] + C)
