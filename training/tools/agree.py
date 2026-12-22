"""Do search and longer training fix the same mistakes? Sums over src/agree.c's judge files.

  python3 tools/agree.py JUDGED ...      judged with two choice files: the shorter-trained network, then the longer

Each position counts one move. Values are the judge's, in points, times 340 / 40,800 to read as % of the maximum score.
Errors are over races. --no-best leaves out the two 'loses' columns: with noisy values, such as playouts, the best of
several is biased upward and they mean nothing. Differences between players are still fair.
"""
import gzip, sys, numpy as np
S = ['no search', 'one ahead', '.01 two ahead', '.002 two ahead', '.001 three ahead']; PC = 340 / 408
race, C, V = [], [], []; files = [f for f in sys.argv[1:] if f != '--no-best']; best_too = len(files) == len(sys.argv) - 1
for f in files:
    for l in (gzip.open(f, "rt") if f.endswith(".gz") else open(f)):
        a, b, v = l.split('|'); w = l.split('|')
        head = a.split(); race.append((f, head[0])); c = list(map(int, head[3:] + b.split())); x = list(map(float, v.split()))
        x = [0.0] if len(x) == 1 else x; C.append(c); V.append([x[k] for k in c])
C, V = np.array(C), np.array(V); n = len(S); assert C.shape[1] == 2 * n
ids = {r: i for i, r in enumerate(dict.fromkeys(race))}; g = np.array([ids[r] for r in race]); N = len(C); G = len(ids)
def mean(x):
    x = np.asarray(x, float); t = np.bincount(g, x - x.mean(), G); return f'{x.mean() * PC:+.2f} ± {np.sqrt((t ** 2).sum() * G / (G - 1)) / N * PC:.2f}'
A, B, a, b = V[:, :n], V[:, n:], C[:, :n], C[:, n:]
print(N, 'positions,', G, 'races'); best = V.max(1)
print('setting | they differ | longer minus shorter' + (' | shorter loses against the best landing picked by anyone | longer loses' if best_too else ''))
for s in range(n): print(f'{S[s]} | {100 * (a[:, s] != b[:, s]).mean():.1f}% | {mean(B[:, s] - A[:, s])}' + (f' | {mean(best - A[:, s])} | {mean(best - B[:, s])}' if best_too else ''))
r = n - 1; d = a[:, 0] != b[:, 0]; same = d & (a[:, r] == b[:, 0]); keeps = d & (a[:, r] == a[:, 0]); other = d & ~same & ~keeps; gain = B[:, 0] - A[:, 0]
print(f'\nWhere training changed the choice without search ({100 * d.mean():.1f}% of moves), the record search of the shorter network:')
for name, m in (('makes the same change', same), ('keeps its old choice', keeps), ('picks a third landing', other)): print(f'  {name}: {100 * m.sum() / d.sum():.0f}% of them, training gained {mean(gain * m)}, search gained {mean((A[:, r] - A[:, 0]) * m)}')
fix = A[:, r] - A[:, 0]; e = a[:, r] != a[:, 0]
print(f'Search changes {100 * e.mean():.1f}% of the shorter network\'s moves, worth {mean(fix)}. The longer network makes the same change without search in {100 * (b[:, 0] == a[:, r])[e].mean():.0f}% of them, worth {mean(fix * (e & (b[:, 0] == a[:, r])))}.')
