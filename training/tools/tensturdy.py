"""One player less another on the same deals, with the luck of the pieces counted so that no single game can upset it (PLAN.md): python3 tools/tensturdy.py OUT FIRST GAMES RIVAL PICK   from tools/tentime.sh's files.
A game's luck stops being counted before the first move with over 12 to come whose board the network gives a chance under LOW or over HIGH (plain chances; the defaults are 1e-5 and .02): lost, or beyond belief. When to stop is known before the piece is dealt, so the luck's mean is still nothing and the difference stays right on average.
STRETCHES=1 counts each stretch of the game's luck by itself, both players' in every line, with slopes from the other half of the games: errors 3 to 14% smaller between networks (3% on the two largest matches; PLAN.md, "What's left for target A"). Each stretch's luck still averages nothing, so it leans no way.
LOW=0 HIGH=9 counts all of it, as tools/tentime.py does. ERRORS=1 prints only the errors, for choosing between such rules without seeing who leads."""
import csv, os, sys, numpy as np
O, F, N, A, B = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), *sys.argv[4:6]; low, high = float(os.environ.get("LOW", 1e-5)), float(os.environ.get('HIGH', .02))
ST = ((1, 12), (13, 25), (26, 45), (46, 65), (66, 85), (86, 100)) if os.environ.get('STRETCHES') else ((0, 999),)
def load(n):
    C = []; L = []
    for f in range(F, F + N, 250):
        t = np.fromfile(f'{O}/{n}-{f}.trace', '<f4').reshape(-1, 4); ends = np.flatnonzero(t[:, 0] == 0); R = list(csv.DictReader(open(f'{O}/{n}-{f}.csv'))); assert len(R) == len(ends) == 250; a = 0
        for r, e in zip(R, ends):
            m = t[a:e]; a = e + 1; q = np.flatnonzero((m[:, 0] > 12) & ((m[:, 1] < low) | (m[:, 1] > high)))
            C.append(float(r['chance']) * 1225); m = m[:q[0] if len(q) else None]; L.append([m[(m[:, 0] >= lo) & (m[:, 0] <= hi), 2].sum(dtype=float) * 1225 for lo, hi in ST])
    return np.array(C), np.array(L)
slope = lambda l, c: np.linalg.lstsq(np.c_[np.ones(len(l)), l], c, rcond=None)[0][1:]
def less(c, l): e = np.arange(len(c)) % 2 == 0; return np.where(e, c - l @ slope(l[~e], c[~e]), c - l @ slope(l[e], c[e]))
(ca, la), (cb, lb) = load(A), load(B); both = np.c_[la, lb]
if not os.environ.get('ERRORS'): print('what,percent_points,se,ci95,errors')
for t, c, l in ((A, ca, la), (B, cb, lb), (f'{B} less {A}', cb - ca, lb - la)):
    v = less(c, both if len(ST) > 1 else l); m, s = v.mean(), v.std(ddof=1) / len(v) ** .5; print(f'{t},se {s:.5f}' if os.environ.get('ERRORS') else f'{t},{m:.4f},{s:.4f},{1.96 * s:.4f},{m / s:.2f}')
