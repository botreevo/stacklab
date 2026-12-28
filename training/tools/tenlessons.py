"""Which lesson is nearest the truth (PLAN.md, "Would a deeper lesson teach the perfect-ten network more?"): python3 tools/tenlessons.py DIR FIRST LAST [KIND/TRACE [BASE]]    from src/tenlessons.c's files, LOT.csv and LOT.truth, 100 games a lot.
Without a fifth argument: every lesson's error less today's, by both judges. With one: that lesson against today's and BASE's, by the plan's marks: none/.5 (what the plan named) or ordinary/.5 (what ordinary training really teaches, in files made with ORDINARY=1). Errors are squared, as shares of today's lesson for the board, each board
counting by that chance; every lesson is scaled to the truth's average in four bands of pieces to come ("plain" leaves them as they are). Games are resampled 1,000 times."""
import sys, numpy as np
D, F, L = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]); kinds = ['none', 'two', 'three', 'two-wide', 'two-replies']; traces = ['.5', '.8', '.95']; names = [f'{k}/{t}' for k in kinds for t in traces]
A = []; T = []
for lot in range(F, L, 100):
    a = np.loadtxt(f'{D}/{lot}.csv', delimiter=',', ndmin=2); t = np.loadtxt(f'{D}/{lot}.truth', delimiter=',', ndmin=2); assert (a[:, :2] == t[:, :2]).all(); A.append(a); T.append(t)
A = np.concatenate(A); T = np.concatenate(T); game = A[:, 0].astype(int); n = A[:, 1]; Y = A[:, 22:]; near = T[:, 2::2].mean(1); full = T[:, 3::2].mean(1); names += [f'ordinary/{t}' for t in traces][:Y.shape[1] - len(names)]; base = sys.argv[5] if len(sys.argv) > 5 else 'none/.5'; assert Y.shape[1] == len(names) and T.shape[1] == 18
today = Y[:, names.index('two/.5')]; band = np.digitize(n, (30, 50, 75)); _, g = np.unique(game, return_inverse=True); G = g.max() + 1; rng = np.random.default_rng(5); R = rng.multinomial(G, np.full(G, 1 / G), 1000).astype(float)
def errors(t, scale=True):  # by game: each lesson's squared error less the truth's own square, times the board's chance over the square of it, and the weight
    E = np.empty((G, len(names)))
    for j in range(len(names)):
        y = Y[:, j].copy()
        if scale:
            for b in range(4): y[band == b] *= t[band == b].sum() / y[band == b].sum()
        E[:, j] = np.bincount(g, (y * y - 2 * y * t) / today, G)
    return E
W = np.bincount(g, today, G); say = lambda c, w=W: (c.sum(0) / w.sum(), (R @ c / (R @ w)).std())
print(f'{len(n)} boards, {G} games; the chance on average: today\'s lesson {1e2 * today.mean():.4f}%, near judge {1e2 * near.mean():.4f}, full {1e2 * full.mean():.4f}')
for what, t, scale in (('near', near, 1), ('full', full, 1), ('near, plain', near, 0), ('full, plain', full, 0)):
    E = errors(t, scale); now = E[:, names.index('two/.5')]; none = E[:, names.index(base)]; print(f'{what}: today\'s took {1e4 * say(none - now)[0]:.1f} +- {1e4 * say(none - now)[1]:.1f} squared % off {base}\'s error')
    for j, x in enumerate(names):
        if len(sys.argv) < 5 or x == sys.argv[4]:
            m, s = say(now - E[:, j]); c = (now - E[:, j], none - now); q = (R @ c[0]) / (R @ c[1]); print(f'  {x}: today\'s error less its own {1e4 * m:+.1f} +- {1e4 * s:.1f} squared %' + (f', {m / s:+.1f} errors, {c[0].sum() / c[1].sum():.2f} ({np.quantile(q, .025):.2f} to {np.quantile(q, .975):.2f}) of what today\'s took off' if s else ''))
