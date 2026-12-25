"""Is search time better spent where the ten is alive and the choice is close? (PLAN.md)   python3 tools/tenshares.py OUT.csv SCORES...
SCORES are `tentime scores` with MORE=1, settings none wide1 near3 today fourth12 fourth40. Learns each split on even boards. READ=1 reads the odd ones too, SWAP=1 the other way round."""
import csv, os, sys
import numpy as np
names = 'none wide1 near3 today fourth12 fourth40'.split(); whole = np.array([0, 1.2, 2.5, 4.6, 10, 39]); NOW = 3; Moves = 89
rows = [r for f in sys.argv[2:] for r in csv.DictReader(open(f))]; x = lambda k: np.array([float(r[k]) for r in rows])
count, take, chance, look, left = x('count'), x('take'), x('chance'), x('look_gap'), x('left'); start = np.median(chance[left == 100]) if (left == 100).any() else np.average(chance, weights=1 / take)
loss = np.array([1 - x(n) for n in names]).T; ms = np.array([x(n + '_ms') for n in names]).T; move = 1 / take
for i in range(1, 6): ms[:, i] *= whole[i] / np.average(ms[:, i], weights=move)
ms[:, 0] = 0
half = np.arange(len(rows)) % 2 == int(os.environ.get('SWAP', 0))
R = np.digitize(chance / start, [.01, .3, 1, 2]); G = np.digitize(look, [.003, .01, .03, .1]); H = np.digitize(left, [31, 61])
splits = {'chance': (R,), 'gap': (G,), 'to come': (H,), 'chance and gap': (R, G), 'all three': (R, G, H)}
def lost(w, pick): return 100 * Moves * (w * count * loss[np.arange(len(rows)), pick]).sum() / (w * count).sum()  # % of the tens, a game
def time(w, pick): return (w * move * ms[np.arange(len(rows)), pick]).sum() / (w * move).sum()
def fixed(w): return np.array([lost(w, np.full(len(rows), i)) for i in range(6)]), np.array([time(w, np.full(len(rows), i)) for i in range(6)])
def even(w, t): L, T = fixed(w); return np.interp(np.log(max(t, .05)), np.log(np.maximum(T, .05)), L)
def picks(g, w, price, gap):  # the search of each group, learned on boards of weight w
    out = np.zeros(len(rows), int); c = w * count; m = w * move; C, M = c.sum(), m.sum()
    for k in np.unique(g):
        i = g == k; cost = [(c[i] * loss[i, j]).sum() / C * 100 * Moves + price * (m[i] * ms[i, j]).sum() / M for j in range(6)]
        if gap: cost[0] = np.inf  # the gap isn't known without a look
        out[i] = np.argmin(cost)
    return out
def tuned(g, w, gap):
    lo, hi = 1e-6, 1e3
    for _ in range(50):
        mid = (lo * hi) ** .5
        if time(w, picks(g, w, mid, gap)) > whole[NOW]: lo = mid
        else: hi = mid
    return picks(g, w, hi, gap)
def best(w):  # knows every result
    lo, hi = 1e-6, 1e6
    for _ in range(60):
        mid = (lo * hi) ** .5; p = np.argmin(count[:, None] / (w * count).sum() * loss * 100 * Moves + mid * move[:, None] / (w * move).sum() * ms, 1)
        if time(w, p) > whole[NOW]: lo = mid
        else: hi = mid
    return np.argmin(count[:, None] / (w * count).sum() * loss * 100 * Moves + hi * move[:, None] / (w * move).sum() * ms, 1)
def gain(w, p): return even(w, time(w, p)) - lost(w, p)
def scale(w): L, _ = fixed(w); return 6.4 / (L[3] - L[5])
rng = np.random.default_rng(1); draws = rng.poisson(1, (400, len(rows))); out = []
print(len(rows), 'boards, chance at the start', start)
for title, w in (('learned on', half * 1.),) + ((('read', ~half * 1.),) if os.environ.get('READ') else ()):
    L, T = fixed(w); print(title, 'boards', int(w.sum()), 'scale to games %.2f' % scale(w))
    for i in range(6): e = np.std([lost(w * d, np.full(len(rows), i)) for d in draws[:100]]); print('  %-9s %5.1f ms loses %.2f ± %.2f' % (names[i], T[i], L[i], e)); out.append((title, names[i], round(T[i], 3), round(L[i], 4), round(e, 4), '', '', ''))
    for name, p in [(n, tuned(sum(k * 5 ** i for i, k in enumerate(g)), half * 1., any(k is G for k in g))) for n, g in splits.items()] + [('ceiling', best(w))]:
        e = np.std([gain(w * d, p) for d in draws]); v = gain(w, p); f = scale(w)
        print('  %-15s %.2f ms loses %.2f, gains %+.3f ± %.3f on paper, %+.2f%% ± %.2f in games' % (name, time(w, p), lost(w, p), v, e, v * f, e * f)); out.append((title, name, round(time(w, p), 3), round(lost(w, p), 4), '', round(v, 4), round(e, 4), round(v * f, 3)))
        if name == 'chance and gap' and title == 'learned on': print('   ', [[names[p[(R == r) & (G == g)][0]] if ((R == r) & (G == g)).any() else '-' for g in range(5)] for r in range(5)])
if os.environ.get('READ'):
    with open(sys.argv[1], 'w', newline='') as f: c = csv.writer(f, lineterminator='\n'); c.writerow('boards,split,ms,tens_lost_pct,se,gain_paper_pct,se_gain,gain_in_games_pct'.split(',')); c.writerows(out)
