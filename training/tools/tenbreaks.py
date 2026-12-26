"""Breakdowns in a training log of perfect tens: blocks of 1,000 updates, from update 5,000 on, with under three quarters of the run's median of live endings (PLAN.md).
usage: python3 tools/tenbreaks.py LAST TRAINING.csv [...]"""
import sys, numpy as np
last = int(sys.argv[1]); print('log,blocks,median_live_endings,breakdowns,worst_share_of_median,at_updates')
for p in sys.argv[2:]:
    n = np.zeros(last + 1)
    for l in open(p).read().split('\n')[1:-1]:
        r = l.split(',')
        if int(r[0]) <= last: n[int(r[0])] = float(r[4])
    end = int(r[0]) if int(r[0]) < last else last; b = n[5001:end // 1000 * 1000 + 1].reshape(-1, 1000).sum(1); m = np.median(b); low = np.where(b < .75 * m)[0]
    print(p, len(b), f'{m:g}', len(low), f'{b.min() / m:.2f}', ' '.join(str(5000 + 1000 * i) for i in low), sep=',')
