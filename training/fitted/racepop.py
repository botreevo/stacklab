"""Training boards from the student's own races, on streams the benchmark does not use, for fitted.py --data race.npz.
usage: racepop.py [K]     a second, separate set, race1.npz, for double.py
Two thirds have at most 60 pieces left, the rest any number. Disrupted boards had 1-4 random placements, then 0-6 by the student."""
from play import *
import sys

if __name__ == '__main__':
    tag = int(sys.argv[1]) if len(sys.argv) > 1 else 0; rng = np.random.default_rng(3 + tag); S = student(); races = 1200; L = 340
    p = np.empty((races, L), np.uint8)
    for i in range(races): S.lib.pieces(880000000 + 100000 * tag + i, L, ptr(p[i:i + 1]))
    b = np.zeros((races, 15), np.uint16); total = np.zeros(races); dead = np.zeros(races, bool); late, early, left = [], [], []
    for t in range(L):
        on = ~dead & (b.any(1))
        if L - t <= 60: late.append(b[on]); left.append(np.full(on.sum(), L - t))
        else: early.append(b[on][rng.random(on.sum()) < .1])
        step(S, b, total, dead, p[:, t], L - t)
    late, early, left = map(np.concatenate, (late, early, left)); print('races', total.mean(), dead.mean(), len(late), len(early))
    q = rng.permutation(len(late))
    normal = np.concatenate([late[q[:24000]], early[rng.permutation(len(early))[:12000]]])
    d = np.concatenate([late[q[24000:44000]], early[rng.permutation(len(early))[12000:22000]]]); n = np.r_[left[q[24000:44000]], np.full(len(d) - 20000, 60)]
    dead = np.zeros(len(d), bool); z = np.zeros(len(d)); r = rng.integers(1, 5, len(d)); g = rng.integers(0, 7, len(d))
    junk = lambda c, k: 1e6 * rng.random(len(c))
    for t in range(10):  # each board takes its random placements first, then its normal ones
        for wild in (True, False):
            i = np.flatnonzero(~dead & ((t < r) if wild else (t >= r) & (t < r + g)))
            for k in ([30] if wild else range(5, 61, 5)):  # the student plays as with about the pieces it has left
                j = i if wild else i[np.maximum(5, n[i] // 5 * 5) == k]
                if len(j):
                    x, y, w = d[j], z[j], dead[j]; step(junk if wild else S, x, y, w, rng.integers(0, 7, len(j)), k); d[j], dead[j] = x, w
    disrupted = d[~dead]; disrupted = disrupted[rng.permutation(len(disrupted))]
    fill = lambda b: np.array([bin(int.from_bytes(x.tobytes(), 'little')).count('1') for x in b[:2000]]).mean()
    print('normal', normal.shape, fill(normal), 'disrupted', disrupted.shape, fill(disrupted))
    np.savez(D / (f'race{tag}.npz' if tag else 'race.npz'), normal=normal, disrupted=disrupted)
