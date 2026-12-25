"""How luck feels in a hunt, from every deal's odds (FEELS=1 in tools/pushluck.sh): python3 tools/feelluck.py WORK NAME...
Deals a hunt where the best-placed piece comes 1 time in 4 or more, where some piece all but never comes (under 1 in 70, a tenth of fair), and either; the largest odds a piece got; how unlikely the pieces dealt were, as 1 in N against a fair deal. The third from last isn't in the deals, only in 1 in N."""
import sys, glob, numpy as np
W, *names = sys.argv[1:]
print('name,hunts,tens_percent,tens_se,luck_1_in_median,luck_1_in_p95,luck_1_in_most,strong_single_deal_push_median,strong_single_deal_push_p99,best_1_in_4_median,best_1_in_4_p90,piece_gone_median,piece_gone_p90,either_median,either_p90,deals_median,either_percent_of_deals,largest_odds_median,largest_odds_p99,likeliest_piece_ratio_most')
for n in names:
    T = []; L = []; R = []
    for f in sorted(glob.glob(f'{W}/{n}_[0-9]*.csv')):
        a = np.loadtxt(f, delimiter=',', ndmin=2); T.append(a[:, 12] * 100); L.append(a[:, 5] + a[:, 13]); d = np.fromfile(f[:-3] + 'feel', np.int32).reshape(-1, 10); g = d[:, 0] - int(a[0, 0]); p = d[:, 3:].copy().view(np.float32); k = d[:, 2]; N = len(a)
        x = np.log(np.maximum(p, 1e-30)); x -= x.mean(1, keepdims=True); push = np.sqrt((x * x).mean(1)); top = p.max(1); best = top >= .25; gone = p.min(1) < 1 / 70; b = lambda m: np.bincount(g, m, N)
        most = np.zeros(N); np.maximum.at(most, g, top); pm = np.zeros(N); np.maximum.at(pm, g, push); third = np.sqrt(a[:, 11]); R.append(np.c_[b(best * 1.), b(gone * 1.), b((best | gone) * 1.), b(np.ones(len(g))), most, np.maximum(pm, third)])
    t = np.concatenate(T); l = np.concatenate(L); r = np.vstack(R); q = np.percentile
    print(f'{n},{len(t)},{t.mean():.2f},{t.std(ddof=1) / len(t) ** .5:.2f},{np.exp(q(l, 50)):.3g},{np.exp(q(l, 95)):.3g},{np.exp(l.max()):.3g},{q(r[:, 5], 50):.2f},{q(r[:, 5], 99):.2f},' + ','.join(f'{q(r[:, i], 50):g},{q(r[:, i], 90):g}' for i in range(3)) + f',{q(r[:, 3], 50):g},{100 * r[:, 2].sum() / r[:, 3].sum():.1f},{q(r[:, 4], 50):.2f},{q(r[:, 4], 99):.2f},{7 * r[:, 4].max():.2f}', flush=True)
