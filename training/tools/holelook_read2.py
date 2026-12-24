"""python3 tools/holelook_read2.py WORK : the second look of holelook.sh, which chooses what is raced. PLAN.md, "More thinking on boards with holes"."""
import sys, numpy as np
W = sys.argv[1] + '/'; N = [int(x) for x in open(W + 'counts').read().split()]; RACES = 2048
NAMES = '.00028,80% .00028,90% .00028,95% .00028,98% .0001,95% .0001,98% .00003,98% .0006,95% .0006,80% .0005,80% .0004,80%'.split(); S = len(NAMES)
R, H, G, T, C = [], [], [], [], []
for i in range(120):
    v = {tuple(x[:2]): np.array(x[4:], float).reshape(int(x[3]), 2, 1024)[:, 1].mean(1) for x in (l.split() for l in open(f'{W}p{i}.v3'))}
    for x in (l.split() for l in open(f'{W}p{i}.look2')):
        if x[0] != 'C': continue
        pick = np.array(x[7::2], int); m = v.get((x[1], x[2])); assert (m is None) == (not pick.any())
        R.append(int(x[1])); H.append(int(x[3])); T.append([float(y) / 1e3 for y in x[8::2]]); C.append(pick != 0); G.append(np.zeros(S) if m is None else m[pick] - m[0])
R, H, G, T, C = map(np.array, (R, H, G, T, C)); kinds = dict(zip(('2+', '0', '1'), ((H > 1, N[0]), (H == 0, N[1]), (H == 1, N[2]))))
def err(x, r): _, i = np.unique(r, return_inverse=True); s = np.bincount(i, x - x.mean()); return np.sqrt((s ** 2).sum()) / len(x)
gain, e, ms = {}, {}, {}
for k, (m, n) in kinds.items():
    a = n / RACES; print(f'\n{k} holes: {m.sum()} positions, {a:.1f} a race')
    for s in range(S):
        gain[k, s] = G[m, s].mean() * a / 1200; e[k, s] = err(G[m, s], R[m]) * a / 1200; ms[k, s] = T[m, s].mean() * a
        print(f'  {NAMES[s]:12} changed {100 * C[m, s].mean():4.1f}%  {T[m, s].mean():6.2f} ms  {gain[k, s]:+.4f} ± {e[k, s]:.4f} Tetrises a race   odd {G[m & (R % 2 == 1), s].mean() * a / 1200:+.4f} even {G[m & (R % 2 == 0), s].mean() * a / 1200:+.4f}')
base = sum(ms[k, 0] for k in kinds); print(f'\nThe record player here: {base:.0f} ms a race, each position from an empty memory')
for name, on in (('2+ holes', ['2+']), ('1+ holes', ['2+', '1']), ('every board', list(kinds))):
    off = [k for k in kinds if k not in on]
    for s in range(1, 8):
        g = sum(gain[k, s] for k in on); q = sum(e[k, s] ** 2 for k in on) ** .5; t = sum(ms[k, s] for k in on) + sum(ms[k, 0] for k in off); out = ''
        if off: # the price elsewhere that pays for it: between .00028 and .0006
            x = [(sum(ms[k, u] for k in on for u in [s]) + sum(ms[k, u] for k in off), sum(gain[k, u] for k in off), p) for u, p in ((0, .00028), (10, .0004), (9, .0005), (8, .0006))]
            for (t0, g0, p0), (t1, g1, p1) in zip(x, x[1:]):
                if t0 >= base >= t1: w = (t0 - base) / (t0 - t1); out = f'  paid for at {p0 + w * (p1 - p0):.5f} elsewhere: {g + g0 + w * (g1 - g0):+.4f}'; break
            else: out = '  can\'t be paid for by .0006'
        print(f'  {name:12}{NAMES[s]:12} {t / base:5.2f} times the time  {g:+.4f} ± {q:.4f}{out}')
