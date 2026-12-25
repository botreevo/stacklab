"""How luck feels in a points game, as tools/feelluck.py does for hunts: python3 tools/feelpoints.py WORK NAME...    reads WORK/NAME_FIRST.csv and .feel, by src/price.c, src/pushapp.c or src/pointpurse.c with FEEL set"""
import sys, glob, numpy as np
W, *names = sys.argv[1:]
q = np.percentile
print('name,games,push,push_without_wildest_percent,average_luck_a_game,tetrises,tetrises_se,points,points_se,ended_early_percent,pieces,luck_1_in_median,luck_1_in_p95,strongest_deal_push_median,strongest_deal_push_p99,best_1_in_4_median,piece_gone_median,either_median,either_p90,either_percent_of_deals,largest_odds_median,largest_odds_p99')
for n in names:
    A = []; R = []
    for f in sorted(glob.glob(f'{W}/{n}_[0-9]*.csv')):
        a = np.loadtxt(f, delimiter=',', ndmin=2); d = np.fromfile(f[:-3] + 'feel', np.int32).reshape(-1, 10); g = d[:, 0] - d[0, 0]; p = d[:, 3:].copy().view(np.float32); N = len(a); assert (np.bincount(g, minlength=N) == a[:, 4]).all()
        x = np.log(np.maximum(p, 1e-30)); x -= x.mean(1, keepdims=True); push = np.sqrt((x * x).mean(1)); top = p.max(1); best = top >= .25; gone = p.min(1) < 1 / 70; b = lambda m: np.bincount(g, m, N)
        most = np.zeros(N); np.maximum.at(most, g, top); pm = np.zeros(N); np.maximum.at(pm, g, push); A.append(a); R.append(np.c_[b(best * 1.), b(gone * 1.), b((best | gone) * 1.), most, pm])
    a = np.vstack(A); r = np.vstack(R); N = len(a); se = lambda v: v.std(ddof=1) / N ** .5; tame = np.argsort(a[:, 7] / a[:, 6])[:N - N // 100]
    print(f'{n},{N},{(a[:, 7].sum() / a[:, 6].sum()) ** .5:.4f},{(a[tame, 7].sum() / a[tame, 6].sum()) ** .5:.4f},{a[:, 9].mean():.3f},{a[:, 2].mean():.3f},{se(a[:, 2]):.3f},{a[:, 1].mean():.0f},{se(a[:, 1]):.0f},{100 * (a[:, 5] > 0).mean():.2f},{a[:, 4].mean():.1f},{np.exp(q(a[:, 8], 50)):.3g},{np.exp(q(a[:, 8], 95)):.3g},{q(r[:, 4], 50):.2f},{q(r[:, 4], 99):.2f},{q(r[:, 0], 50):g},{q(r[:, 1], 50):g},{q(r[:, 2], 50):g},{q(r[:, 2], 90):g},{100 * r[:, 2].sum() / a[:, 4].sum():.1f},{q(r[:, 3], 50):.2f},{q(r[:, 3], 99):.2f}', flush=True)
