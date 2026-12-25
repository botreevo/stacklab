"""The average of four networks as a teacher, beside the same boards by d1: python3 tools/tenteachers2.py VALUES.csv MIXED.csv [OUT.csv]     PLAN.md, "Which teacher, for equal computing?"
VALUES and MIXED: src/tenteachers.c's `values` and `mixed`. Truth, weights and errors as tools/tenteachers.py, which does the reading."""
import sys, io, csv, contextlib, numpy as np
files = sys.argv[1:3]; out = sys.argv[3] if len(sys.argv) > 3 else None; T = {}
for who, f in zip(('d1', 'average'), files):
    sys.argv = ['', f]; g = {'__name__': who}; exec(compile(open('tools/tenteachers.py').read().replace('\nmain()\n', '\n'), f, 'exec'), g)
    P, K = g['P'], g['K']
    if who == 'average':  # the cheap one takes the place of three pieces on in the reader's names, on a second pass
        T[who] = (g['rows']('SF'), P, K, g)
        for p in P: p['v'] = p['v'].copy(); p['v'][:, [4, 8]] = p['v'][:, -2:]
        cheap = {t: g['rows'](t)['three on', t] for t in 'SF'}; cheapms = 1000 * np.mean(np.concatenate([p['v'][:, 8] for p in P]))
    else: T[who] = (g['rows']('SF'), P, K, g)
g = T['d1'][3]; w, d = g['w'], g['d']; assert (w == T['average'][3]['w']).all()
R, ms = {}, {}
for who, (o, P, K, _) in T.items():
    for h, n in enumerate(('value', 'one piece on', 'two on')):
        ms[who, n] = 1000 * np.mean(np.concatenate([p['v'][:, 5 + h] for p in P]))
        for t in 'SF': R[(who, n), t] = o[n, t]
    for h, n in enumerate((3, 6, 12)):
        ms[who, f'{n}-piece playouts'] = 1000 * np.mean(np.concatenate([p['v'][:, 9 + h * (1 + 2 * K)] for p in P]))
        for t in 'SF': R[(who, f'{n}-piece playouts'), t] = o[f'{n} pieces, endless', t]
        R[(who, f'{n}-piece playouts'), 'noise'] = 64 * 8 / 56 * (o[f'{n} pieces, 8 times', 'S'] - o[f'{n} pieces, 64 times', 'S'])
c = ('average', 'one piece on, 3 replies'); ms[c] = cheapms
for t in 'SF': R[c, t] = cheap[t]
rng = np.random.default_rng(3); B = rng.integers(0, len(w), (1000, len(w))); m = lambda r, i=slice(None): (w[i] @ r[i]) / (w[i] @ d[i]); root = lambda x: 100 * np.sign(x) * abs(x) ** .5
base = ('d1', 'one piece on'); rows = [['by', 'values', 'ms', 'error % by the judge', 'error of that', 'by the full judge', 'error of that', 'noise of one %', 'errors nearer than d1 one piece on, judge', 'full judge']]
def errors(a, b, t): f = lambda i=slice(None): m(R[b, t], i) - m(R[a, t], i); return f() / np.std([f(i) for i in B]) if a != b else 0
for n in ms:
    r = [*n, '%.3f' % ms[n]]
    for t in 'SF': r += ['%.2f' % root(m(R[n, t])), '%.2f' % np.std([root(m(R[n, t], i)) for i in B])]
    rows.append(r + ['%.1f' % root(m(R[n, 'noise'])) if (n, 'noise') in R else '', *['%+.1f' % errors(n, base, t) for t in 'SF']])
for r in rows: print(*r, sep=' | ')
ok = [n for n in ms if ms[n] <= 1.3 and not ((n, 'noise') in R and root(m(R[n, 'noise'])) >= 5.7)]; pick = min(ok, key=lambda n: m(R[n, 'S'])); print('allowed:', *ok, '\npick by the judge:', pick)
for n in ok: print(*n, '| full judge, errors nearer than the pick: %+.1f' % errors(n, pick, 'F'), '| judge: %+.1f' % errors(n, pick, 'S'))
if out: csv.writer(open(out, 'w'), lineterminator='\n').writerows(rows)
