"""Where a deeper search gains, from tools/tenwhere.sh's folders: python3 tools/tenwhere.py BASE TIMED FOLDER...   TIMED is how many of the folders, from the first, have times worth using.
For each setting, and BASE with each from 25, 35 or 50 to come: ms a move, and the gain over BASE, % of the chance a game (a move's gain times 89 moves, boards counted by the chance at stake). Then each by pieces to come: the share of what's at stake whose landing it changes, the gain, and the share of its extra time."""
import csv, sys, numpy as np
B, timed, F = sys.argv[1], int(sys.argv[2]), sys.argv[3:]; rows = []; T = []
for k, f in enumerate(F):
    J = {}; A = []
    for i in range(4):
        A += list(csv.DictReader(open(f'{f}/all{i}.csv')))
        for x in csv.DictReader(open(f'{f}/judged{i}.csv')): J[x['board']] = x
    N = [n for n in list(A[0])[4:] if not n.endswith('_ms')]
    for a in A:
        j = J.get(a['board']); v = np.array([float(j[n]) for n in N]) if j else np.ones(len(N))
        if v.max() <= 0: continue
        c = float(a['count']); at = np.array([int(a[n]) for n in N])
        rows.append((int(a['left']), c, c / float(a['chance']), *((v - v[N.index(B)]) / v.max()), *(at != at[N.index(B)]), *([float(a[n + '_ms']) for n in N] if k < timed else [np.nan] * len(N))))
D = np.array(rows); n = len(N); L, c, w = D[:, :3].T; G, C, M = D[:, 3:3 + n], D[:, 3 + n:3 + 2 * n], D[:, 3 + 2 * n:]; t = ~np.isnan(M[:, 0]); b = N.index(B)
print(f'{len(D)} boards, times from {t.sum()}\nsetting,ms_a_move,gain_percent_a_game,se'); out = []
def row(name, g, m): x = 8900 * (c * g).sum() / c.sum(); out.append((( w[t] * m[t]).sum() / w[t].sum(), name, x, 8900 * np.sqrt((c * c * (g - x / 8900) ** 2).sum()) / c.sum()))
for i, s in enumerate(N):
    row(s, G[:, i], M[:, i])
    if s != B:
        for h in 25, 35, 50: row(f'{s}<={h}', np.where(L <= h, G[:, i], 0), np.where(L <= h, M[:, i], M[:, b]))
for m, s, x, e in sorted(out): print(f'{s},{m:.2f},{x:.2f},{e:.2f}')
for i, s in enumerate(N):
    if s == B: continue
    print(f'\n{s}: to come, boards, % of stake, % changed, gain, se, % of extra time'); X = (w[t] * (M[t, i] - M[t, b])).sum()
    for lo, hi in (11, 15), (16, 20), (21, 25), (26, 35), (36, 50), (51, 70), (71, 85), (86, 100):
        q = (L >= lo) & (L <= hi); u = q & t
        print(f'{lo}-{hi},{q.sum()},{100 * c[q].sum() / c.sum():.1f},{100 * (c * C[:, i])[q].sum() / c[q].sum():.2f},{8900 * (c * G[:, i])[q].sum() / c.sum():.2f},{8900 * np.sqrt(((c * G[:, i])[q] ** 2).sum()) / c.sum():.2f},{100 * (w[u] * (M[u, i] - M[u, b])).sum() / X:.0f}')
