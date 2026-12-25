"""Picking a cheap look four ahead (PLAN.md): python3 tools/cheaplook.py BANKS DEEPS TIMED. BANKS has call31.. (src/farbank.c's banks of the judged calls), g3.31.. (its values), small33 and quiet.33 (one job at a time);
DEEPS has src/thinkbank.c's deep31.. with the judge. Gain in Tetrises a race over the record player, line fitted on other races (five folds), and ms a move added on a quiet core."""
import struct, sys, numpy as np
B, D = sys.argv[1:3]; S = (31, 32, 33, 34); BS = 100
def bank(f):
    d = open(f, 'rb').read(); o = 0; out = []
    while o < len(d):
        r, h, p, k = struct.unpack_from('4i', d, o); o += 16 + BS; L = []
        for i in range(k): L.append(struct.unpack_from('3f', d, o + BS)); o += BS + 12
        out.append((r, h, np.array(L)))
    return out
C = []; full = 0; V = {}
for s in S:
    d = open(f'{D}/deep{s}', 'rb').read(); o = 0; J = {}
    while o + 20 <= len(d):
        r0, l0, p, h, k = struct.unpack_from('5i', d, o)
        if o + 20 + k * 2576 > len(d): break # cut short
        r, l = r0, l0; o += 20 + k * 16 + k * 16 * 128; J[r, l] = np.frombuffer(d, 'f4', k * 128, o).reshape(k, 64, 2).mean((1, 2)); o += k * 512
    full += r + (340 - l) / 340
    for m, (r, h, L) in enumerate(bank(f'{B}/call{s}')):
        j = L[:, 2] - L[0, 2]; seen = np.zeros(len(L), bool); q = [0] + [i for i in range(1, len(L)) if j[i] > -35]; 
        if (r, h) not in J: continue
        assert len(q) == len(J[r, h]); g = J[r, h] - J[r, h][0]
        j = np.where(j > -35, 0, j).astype(float); j[q] = g; seen[q] = True; C.append((s, r, m, L[:, 0], j, seen))
    for l in open(f'{B}/g3.{s}'): n, m, i, v, t = l.split(','); V.setdefault(n, {})[s, int(m), int(i)] = float(v)
RATE = 8 / full / 1200; keys = sorted({c[:2] for c in C}); at = np.array([keys.index(c[:2]) for c in C]); n = len(keys); fold = (np.random.default_rng(1).permutation(n) % 5)[at]; W = np.random.default_rng(2).multinomial(n, [1 / n] * n, 4000)
Q = {}; Z = {}; small = bank(f'{B}/small33')
for l in open(f'{B}/quiet.33'): a, m, i, v, t = l.split(','); Q.setdefault(a, {})[int(m), int(i)] = float(t); Z.setdefault(a, {})[int(m), int(i)] = float(v)
def score(name, G, first=None, cut=0):
    v = V[name]; X = []; f = V[first] if first else None
    for s, r, m, own, j, seen in C: X.append([(i, own[i], v[s, m, i] - v[s, m, 0], *((f[s, m, i] - f[s, m, 0],) if first else ())) for i in range(1, len(own)) if own[i] > -G and (not first or f[s, m, i] - f[s, m, 0] > -cut)])
    F = []
    for g in range(5):
        a = [(*x[1:], 1, C[c][4][x[0]]) for c in range(len(C)) if fold[c] != g for x in X[c] if C[c][5][x[0]]]; a = np.array(a); F.append(np.linalg.lstsq(a[:, :-1], a[:, -1], rcond=None)[0])
    got = np.zeros(len(C)); ch = un = 0
    for c in range(len(C)):
        b = F[fold[c]]; w = [b @ (*x[1:], 1) for x in X[c]]
        if w and max(w) > 0: i = X[c][int(np.argmax(w))][0]; got[c] = C[c][4][i]; ch += 1; un += not C[c][5][i]
    e = (W @ np.bincount(at, got, n)).std() * RATE; ks = [k for k in Q[name] if k[1] and small[k[0]][2][k[1], 0] > -G]
    if first: ms0 = sum(Q[first][k] for k in ks) + sum(Q[first][m, 0] for m in {k[0] for k in ks}); ks = [k for k in ks if Z[first][k] - Z[first][k[0], 0] > -cut]
    else: ms0 = 0
    ms = ms0 / len(small) / 1000 + (sum(Q[name][k] for k in ks) + sum(Q[name][m, 0] for m in {k[0] for k in ks})) / len(small) / 1000
    return ms, got.sum() * RATE, e, ch * 8 / full, un * 8 / full, np.mean(F, 0), got * RATE
if __name__ == '__main__':
    print(len(C), 'calls,', f'{full:.1f} races'); two = '--two' in sys.argv # a cheap look three ahead first, dropping rivals more than cut behind by it
    R = {(a, G, f, c): score(a, G, f, c) for a in V for G in (60, 120) for f in ('t12', 't1') for c in (10, 20, 35) if a not in ('t12', 't1')} if two else {(a, G): score(a, G) for a in V for G in (25, 40, 60, 120)}
    for k, r in sorted(R.items(), key=lambda x: x[1][0]): print(f'{k[0]:6} within {k[1]:3}' + (f' first {k[2]} within {k[3]}' if two else ''), f'  +{r[0]:5.2f} ms  {r[1]:+.3f} +/- {r[2]:.3f}  changes {r[3]:.1f} a race, unjudged {r[4]:.2f}  line', r[5].round(2))
    for t in (2, 9, 19): k = max((k for k in R if R[k][0] <= t), key=lambda k: R[k][1]); print(f'at most +{t} ms:', *k, f'{R[k][1]:+.3f} +/- {R[k][2]:.3f} at +{R[k][0]:.2f} ms')
