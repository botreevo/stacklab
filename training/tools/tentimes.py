"""Time a move of each setting from tools/tentime.sh with TIMING=1, over folders of turns: python3 tools/tentimes.py FOLDER...   Folders hold NAME.timing: four float32 a move, the last its seconds.
Prints average and median ms over all the moves, 99 of 100 moves, the longest, each turn's average, and all moves but the counted end (over 10 to come)."""
import sys, glob, os, numpy as np
D = sys.argv[1:]; names = [os.path.basename(p)[:-7] for p in glob.glob(D[0] + '/*.timing')]; rows = []
for n in names:
    t = [np.fromfile(f'{d}/{n}.timing', '<f4').reshape(-1, 4) for d in D]; t = [x[x[:, 0] > 0] for x in t]; a = np.concatenate(t); s = a[:, 3] * 1e3
    rows.append((s.mean(), n, len(s), np.median(s), np.quantile(s, .99), s.max(), s[a[:, 0] > 10].mean(), [x[:, 3].mean() * 1e3 for x in t]))
print('setting,moves,average_ms,median_ms,p99_ms,longest_ms,average_over_10_to_come,' + ','.join(f'turn_{i + 1}' for i in range(len(D))))
for m, n, k, md, q, x, o, t in sorted(rows): print(n, k, *(f'{v:.3f}' for v in (m, md, q, x, o, *t)), sep=',')
