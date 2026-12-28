"""Does a network's F price a careless player's moves truly, and which grade limits match another network's? From src/endlessapp.c's `careless` and `review`.
usage: python3 tools/appreview.py true COST.csv...        what F said the moves cost, and what came, with errors by lots of 50 moves
       python3 tools/appreview.py limits OLD.csv NEW.csv PLAYERS OUT.csv      the two reviews of the same moves (PLAYERS files' moves one after another), boards both ways round"""
import sys
import numpy as np
def lots(x, n=50): k = len(x) // n; return np.add.reduceat(x[:k * n], np.arange(0, k * n, n))
def ratio(said, came, w=None):
    a, b = lots(said), lots(came); r = b.sum() / a.sum(); return r, np.sqrt(((b - r * a) ** 2).sum()) / a.sum()
if sys.argv[1] == 'true':
    S, C = [], []; print('file,moves,not the best,said a 100 moves,came a 100 moves,error,came over said,error')
    def row(n, s, c, k): r, e = ratio(s, c); print(f'{n},{len(s)},{k},{100 * s.mean():.2f},{100 * c.mean():.2f},{100 * np.sqrt(lots(c).var() * (len(c) // 50)) / len(c):.2f},{r:.3f},{e:.3f}')
    N = 0
    for f in sys.argv[2:]:
        d = np.loadtxt(f, delimiter=','); other = d[:, 2] == 0; s = np.where(other, np.maximum(d[:, 7] - d[:, 8], 0), 0); c = np.where(other, d[:, 9] - d[:, 10], 0); S.append(s); C.append(c); N += other.sum(); row(f.split('/')[-1], s, c, other.sum())
    s, c = np.concatenate(S), np.concatenate(C); row('all', s, c, N); o = s > 0
    for lo, hi in ((1e-9, .015), (.015, .04), (.04, .09), (.09, .24), (.24, 9)):
        k = (s >= lo) & (s < hi); print(f'said {lo:.3g} to {hi}: {k.sum()} moves, {s[k].mean():.3f} said, {c[k].mean():.3f} +- {c[k].std() / k.sum() ** .5:.3f} came')
else:
    a, b = (np.loadtxt(f, delimiter=',')[:, 2] for f in sys.argv[2:4]); assert len(a) == len(b); print(len(a), 'moves; not found by either', ((a < 0) | (b < 0)).sum()); k = (a >= 0) & (b >= 0); a, b = a[k], b[k]
    B = lambda x, l: lots((x >= l).astype(float)); m = len(a) // 50 * 50; out = ['limit_now,share_now_pct,share_new_same_limit_pct,relative,error,matching_limit']
    for l in (.005, .01, .015, .02, .03, .04, .05, .07, .09, .12, .16, .2, .24, .3, .4, .5, .7):
        p, q = B(a, l), B(b, l); r = q.sum() / p.sum(); e = np.sqrt(((q - r * p) ** 2).sum()) / p.sum(); out.append(f'{l},{100 * p.sum() / m:.3f},{100 * q.sum() / m:.3f},{r:.3f},{e:.3f},{np.sort(b)[::-1][int((a >= l).sum()) - 1]:.4f}')
    print(*out, sep='\n'); open(sys.argv[5], 'w').write('\n'.join(out) + '\n'); L = [.015, .04, .09, .24]; g, h = np.searchsorted(L, a, 'right'), np.searchsorted(L, b, 'right')
    print('same grade', (g == h).mean(), 'more than one apart', (abs(g - h) > 1).mean()); print(np.histogram2d(g, h, bins=(range(6), range(6)))[0].astype(int))
    n = int(sys.argv[4])
    for i in range(n): j = slice(i * len(a) // n, (i + 1) * len(a) // n); print('part', i, [(l, round(100 * (a[j] >= l).mean(), 2), round(100 * (b[j] >= l).mean(), 2)) for l in L])
