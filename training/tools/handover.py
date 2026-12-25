"""Where the endless page's slider should change networks, and the top against the page's present network (PLAN.md, "Two networks behind one slider"). usage: python3 tools/handover.py
From results/two-networks. A line through each network's log life against the rate it really played, 55 to 60%; the seeds' own errors are drawn again for the ranges."""
import csv, math, os
import numpy as np
R = os.path.dirname(os.path.abspath(__file__))+'/../results/two-networks/'; rng = np.random.default_rng(1); N = 20000
def rows(k):
    if not os.path.exists(R+k+'.csv'): return []
    return [(float(r['tetris_rate_pct']), math.log(float(r['tetrises_per_life'])), float(r['rel_se'])) for r in csv.DictReader(open(R+k+'.csv'))]
def line(d, draws=N):
    x, y, e = map(np.array, zip(*d)); A = np.stack([np.ones_like(x), x-57.5], 1)/e[:, None]; F = np.linalg.pinv(A)/e
    return F@y, (y+e*rng.standard_normal((draws, len(y))))@F.T
span = lambda v: np.quantile(v, [.025, .975])
sides = {n: [d for k in ks for d in rows(k) if 55-.5 <= d[0] <= 60.5] for n, ks in (('steady40-61-long', ('L55', 'L56', 'L57', 'L58')), ('high-dial-1', ('H56', 'H57', 'H58', 'H60')))}
(a, da), (b, db) = (line(d) for d in sides.values())
cross = lambda p, q: 57.5+(p[..., 0]-q[..., 0])/(q[..., 1]-p[..., 1])
print('crossing at %.2f%%, 95%% range %.2f to %.2f' % (cross(a, b), *span(cross(da, db))))
at = lambda p, t: p[..., 0]+p[..., 1]*(t-57.5)
for t in range(54, 61): print('%d%%: steady40-61-long %.0f, high-dial-1 %.0f, ratio %.2f (%.2f to %.2f)' % (t, math.exp(at(a, t)), math.exp(at(b, t)), math.exp(at(b, t)-at(a, t)), *np.exp(span(at(db, t)-at(da, t)))))
if rows('H64') and rows('P64') and rows('P60'):
    (h, dh), (p, dp) = (line(rows(k+'60')+rows(k+'64')) for k in 'HP')
    for t in (60, 64): print('%d%%: high-dial-1 over the present network %.2f (%.2f to %.2f)' % (t, math.exp(at(h, t)-at(p, t)), *np.exp(span(at(dh, t)-at(dp, t)))))
