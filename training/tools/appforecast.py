"""F, the Tetrises to come in 100 pieces, as a third output on a player's body: fits it, and tests it on other boards. Records are src/endlessapp.c forecast's.
usage: python3 tools/appforecast.py HEAD.bin FIT.bin,... TEST.bin,... TABLE.csv"""
import csv, sys
import numpy as np
def load(names):
    out = []
    for i, name in enumerate(names.split(',')): a = np.fromfile(name, '<f4'); a = a[:len(a) // 73 * 73].reshape(-1, 73).copy(); a[:, 0] += 1e6 * i; out.append(a)
    return np.concatenate(out)
def fit(x, y): x = np.c_[x, np.ones(len(x))]; s = x.std(0); s[-1] = 1; x = x / s; return np.linalg.solve(x.T @ x + 1e-3 * np.eye(len(s)), x.T @ y) / s
def error(d, episode): _, i = np.unique(episode, return_inverse=True); return np.sqrt((np.bincount(i, d - d.mean()) ** 2).sum()) / len(d)  # boards of an episode go together
if __name__ == '__main__':
    out, a, t, table = sys.argv[1], load(sys.argv[2]), load(sys.argv[3]), sys.argv[4]; w = fit(a[:, 9:], a[:, 7]); w.astype('<f4').tofile(out)
    F = np.maximum(np.c_[t[:, 9:], np.ones(len(t))] @ w, 0); y = t[:, 7]; rows = []
    def row(what, lo, hi, k): rows.append((what, lo, hi, k.sum(), round(100 * t[k, 8].mean(), 2), round(F[k].mean(), 4), round(y[k].mean(), 4), round((F - y)[k].mean(), 4), round(error((F - y)[k], t[k, 0]), 4)))
    row('all', '', '', y > -1)
    for what, c, bins in (('height', 2, ((0, 0), (1, 3), (4, 6), (7, 9), (10, 11), (12, 12), (13, 13), (14, 14), (15, 15))), ('covered cells', 4, ((0, 0), (1, 2), (3, 5), (6, 9), (10, 15), (16, 200))), ('pieces since the random ones', 1, ((0, 0), (1, 4), (7, 20), (30, 60), (80, 100)))):
        for lo, hi in bins: row(what, lo, hi, (t[:, c] >= lo) & (t[:, c] <= hi))
    q = np.quantile(F, np.linspace(0, 1, 11)); i = np.clip(np.searchsorted(q, F) - 1, 0, 9)
    for j in range(10): row('forecast tenth', round(q[j], 3), round(q[j + 1], 3), i == j)
    with open(table, 'w', newline='') as f: x = csv.writer(f, lineterminator='\n'); x.writerow('by,from,to,boards,died_pct,forecast,came,error,se'.split(',')); x.writerows(rows)
    e = a[(a[:, 1] == 0) & (a[:, 3] == 0)]; print(len(a), len(t), 'empty', np.r_[e[0, 9:], 1] @ w, 'came', e[:, 7].mean(), rows[0])
