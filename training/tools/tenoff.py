"""Do networks trained on searched games misjudge the landings a search has to turn down? (PLAN.md, "Perfect tens: training games that search")
  python3 tools/tenoff.py list WORK NAME=NET...    from training/: for 3 pieces on each of the 4,000 boards of strong play in results/tens/app-new/held-out-boards.csv, the favourite landing of all NETs together and another kept landing at random. Makes WORK/best.txt and off.txt for WORK/tenspots, both with the same FIRST so that they share their pieces, and WORK/words.npz
  python3 tools/tenoff.py read WORK A=NAME,NAME B=NAME,NAME    after WORK/tentime has played on from each (WORK/g/best-FIRST.csv, off-FIRST.csv and .trace, EACH=n): the gap between the two landings by the words of A and B against the gap in what was made, luck out. Errors by board
WORK holds tenoff, tenspots and tentime (built as src/tentime.c) and says (src/tensays.c)."""
import csv, glob, os, subprocess, sys, numpy as np
what, W = sys.argv[1:3]; H = list(csv.DictReader(open('results/tens/app-new/held-out-boards.csv'))); rows = lambda r: [int(r['rows'][i:i+3], 16) for i in range(0, 60, 3)]
low = lambda g, b: max([20 - y for y in range(20) if g[y] >> b & 1], default=0); turn = lambda g: [int(f'{x:010b}'[::-1], 2) for x in g] if low(g, 9) < low(g, 0) else g
env = dict(os.environ) | {'TEN_TABLE': os.path.abspath('build/table10.bin')}; line = lambda n, g: f'{n} ' + ' '.join(map(str, g)) + '\n'
def says(net, q): return np.array(subprocess.run([W + '/says', 'x', net], input=q, capture_output=True, text=True, check=True, env=env | {'OWN': '1'}).stdout.split(), float)
SLOPE = 1.25
bands = lambda L: np.digitize(L, [15, 20, 25, 30, 40, 50, 60, 70, 80, 90])
if what == 'list':
    S = [r for r in H if r['kind'] == 'strong']; N = [int(r['to_come']) for r in S]; nets = dict(a.split('=') for a in sys.argv[3:])
    o = subprocess.run([W + '/tenoff', next(iter(nets.values()))], input=''.join(line(n, turn(rows(r))) for n, r in zip(N, S)), capture_output=True, text=True, check=True, env=env | {'SEED': '27', 'PIECES': '3'}).stdout
    A = np.array([l.split(',') for l in o.split()], int); left = np.array(N)[A[:, 0]] - 1; q = ''.join(line(n, g) for n, g in zip(left, A[:, 3:])); V = {k: says(f, q) for k, f in nets.items()}
    s = sum(np.log(np.maximum(v, 1e-9)) for v in V.values()); key = A[:, 0] * 7 + A[:, 1]; rng = np.random.default_rng(27); pick = []; best = []
    for k in np.unique(key):
        i = np.flatnonzero(key == k); f = i[s[i].argmax()]; rest = i[i != f]; rest = rest[left[rest] >= 9]
        if len(rest): pick.append(rng.choice(rest)); best.append(f)
    pick = np.array(pick); best = np.array(best); [open(f'{W}/{n}.txt', 'w').writelines(line(left[i], A[i, 3:]) for i in x) for n, x in (('off', pick), ('best', best))]
    np.savez(W + '/words.npz', left=left[pick], board=A[pick, 0], **{k: v[pick] for k, v in V.items()}, **{'best_' + k: v[best] for k, v in V.items()}); print(len(pick), 'landings', len(np.unique(key)), 'moves', len(A), 'kept')
else:
    D = dict(np.load(W + '/words.npz')); L, board = D['left'], D['board']; n = len(L); y = {}
    for kind in ('best', 'off'):
        c = np.zeros(n); l = np.zeros(n); k = np.zeros(n)
        for f in glob.glob(f'{W}/g/{kind}-*.csv'):
            t = np.fromfile(f[:-3] + 'trace', '<f4').reshape(-1, 4); ends = np.flatnonzero(t[:, 0] == 0); a = 0; R = list(csv.DictReader(open(f))); assert len(R) == len(ends)
            for r, e in zip(R, ends):
                m = t[a:e]; a = e + 1; i = int(r['game']) // 1000; assert m[0, 0] == L[i]; q = np.flatnonzero((m[:, 0] > 12) & ((m[:, 1] < 1e-5) | (m[:, 1] > .02))); c[i] += float(r['chance']); l[i] += m[:q[0] if len(q) else None, 2].sum(dtype=float); k[i] += 1
        assert k.min() == k.max() > 0, (kind, k.min(), k.max()); y[kind] = 1225 * (c - SLOPE * l) / k
    g = [a.split('=') for a in sys.argv[3:]]; gm = np.array([y['best'][bands(L) == i].mean() if (bands(L) == i).any() else 1 for i in range(11)])[bands(L)]; u, at = np.unique(board, return_inverse=True); rng = np.random.default_rng(1); draws = [np.bincount(rng.integers(0, len(u), len(u)), minlength=len(u))[at] for _ in range(2000)]
    def show(what, f): print(f'{what}: {f(np.ones(n)):.4f} +- {np.std([f(w) for w in draws]):.4f}')
    M = lambda x, w: (x * w).sum() / w.sum(); P = {}
    for k, names in g: # each kind's words scaled by pieces to come, right on the favourites
        P[k] = {kind: 1225 / 12.25 * np.mean([D[('best_' if kind == 'best' else '') + x] for x in names.split(',')], 0) for kind in y}; s = np.array([y['best'][bands(L) == i].mean() / P[k]['best'][bands(L) == i].mean() if (bands(L) == i).any() else 1 for i in range(11)])[bands(L)]; print(k, 'said over made on the favourites, own word: %.3f' % (P[k]['best'].mean() / y['best'].mean())); P[k] = {x: v * s for x, v in P[k].items()}
    print(n, 'pairs,', len(u), 'boards'); show('made, favourite, %', lambda w: M(y['best'], w)); show('made, turned down, %', lambda w: M(y['off'], w)); show('made, turned down over favourite', lambda w: M(y['off'], w) / M(y['best'], w))
    for k in P: show(f'{k} says turned down over favourite', lambda w: M(P[k]['off'], w) / M(P[k]['best'], w)); show(f'  less what was made', lambda w: M(P[k]['off'], w) / M(P[k]['best'], w) - M(y['off'], w) / M(y['best'], w))
    A, B = P; gap = lambda x: x['best'] - x['off']; e = {k: (gap(y) - gap(P[k])) ** 2 / gm for k in P}; show(f'squared error of the gap, {A} less {B}', lambda w: M(e[A] - e[B], w))
    d = gap(P[A]) / gm - gap(P[B]) / gm; o = np.argsort(d)
    for i, q in enumerate(np.array_split(o, 4)): print(f'quarter {i+1}, {A} sees the gap ' + ('smaller' if d[q].mean() < 0 else 'larger') + f' than {B}: made {gap(y)[q].mean():+.3f} +- {gap(y)[q].std()/len(q)**.5:.3f}, ' + ', '.join(f'{k} {gap(P[k])[q].mean():+.3f}' for k in P))
    for lo, hi in ((9, 30), (30, 50), (50, 70), (70, 101)): q = (L >= lo) & (L < hi); print(f'{lo}-{hi-1} to come: off/best made {y["off"][q].mean()/y["best"][q].mean():.3f}, ' + ', '.join(f'{k} {P[k]["off"][q].mean()/P[k]["best"][q].mean():.3f}' for k in P))
