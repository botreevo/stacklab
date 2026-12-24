"""Can the record network be taught to play fast? PLAN.md: python3 tools/fast_teach.py WORK pick | judge KIND [OUT.csv.gz]     WORK as tools/fast_teach.sh fills it. Prints nothing until every race is there."""
import csv, gzip, os, sys
import numpy as np
d, step = sys.argv[1:3]; e = lambda v: f'{v.mean():+.3f} ± {v.std(ddof=1) / len(v) ** .5:.3f}'; T, S, rows = {}, {}, []
if step == 'pick': N, P, blocks = ['rec', '1e-3-2', '1e-3-3', '3e-4-2', '3e-4-3'], ['1', '.1', '.03', '.01'], range(16)
else: k = sys.argv[3]; N, P, blocks = ['rec', k + '-2', k + '-3', 'more'], '1e9 1 .3 .1 .06 .03 .01 .003 .001 .00028'.split(), range(16, 32)
K = [(n, p) for n in N for p in P if (n, p) != ('more', '.00028')]
if any(not os.path.exists(f'{d}/race/{n}_{p}_{b}.csv') for n, p in K for b in blocks): sys.exit('not complete')
for n, p in K:
    r = [x for b in blocks for x in csv.DictReader(open(f'{d}/race/{n}_{p}_{b}.csv'))]; luck = [c for c in r[0] if 'luck' in c][0]; assert len(r) == 256 * len(blocks) and [int(x['race']) for x in r[:256]] == list(range(256))
    t, l, c, x, s = (np.array([float(q[f]) for q in r]) for f in ('tetrises', luck, 'lines', 'topped', 'nes')); T[n, p] = t - l / 1200; S[n, p] = (t.mean(), 400 * t.sum() / c.sum(), s.mean() / 408, 100 * x.mean()) # NES score, % of 40,800
    rows += [(n, p, q['block'], q['race'], q['tetrises'], q['lines'], q['topped'], q['nes'], q[luck]) for q in r]
if step == 'pick':
    for n, p in K: print(f'{n:7} {p:>5}  luck out {T[n, p].mean():.3f}  plain {S[n, p][0]:.3f}  rate {S[n, p][1]:.1f}%  topped {S[n, p][3]:.1f}%  less untaught {e(T[n, p] - T["rec", p])}')
    for r in ('1e-3', '3e-4'): print(r, 'less untaught, both seeds and all prices', e(np.mean([T[f'{r}-{s}', p] - T['rec', p] for s in '23' for p in P], axis=0)))
    print('1e-3 less 3e-4', e(np.mean([T['1e-3-' + s, p] - T['3e-4-' + s, p] for s in '23' for p in P], axis=0)))
else:
    U = {}
    for l in open(d + '/times'): n, p, *x = l.split(); U.setdefault((n, p), []).append([float(v) for v in x])
    how = os.environ.get('TIME', 'clean'); U = {q: np.median(v, axis=0) if how == 'all' else min(v) if how == 'fastest' else np.median([x for x in v if x[0] < 1.3 * min(v)[0]], axis=0) for q, v in U.items()} # the machine has two speeds, 1.6 times apart: only runs at the faster one count
    for q in K: print(f'{q[0]:7} {q[1]:>6} {" ".join(f"{v:.1f}" for v in U[q]):>16} us, networks   luck out {T[q].mean():.3f}  plain {S[q][0]:.3f}  rate {S[q][1]:.1f}%  NES {S[q][2]:.1f}%  topped {S[q][3]:.1f}%')
    def at(n, u):
        q = [p for p in P if (n, p) in U]; x = [np.log(U[n, p][0]) for p in q]; v = np.log(u)
        if not x[0] - .01 <= v <= x[-1] + .06: return None
        i = min(max(np.searchsorted(x, v), 1), len(q) - 1); a = (v - x[i - 1]) / (x[i] - x[i - 1]); return (1 - a) * T[n, q[i - 1]] + a * T[n, q[i]]
    print('us: untaught, more-2, taught mean of two | taught less untaught, less more-2, less the better of the two')
    for u in (20, 30, 40, 60, 100, 200, 400, 800):
        a = {n: at(n, u) for n in N}; t = None if a[N[1]] is None or a[N[2]] is None else (a[N[1]] + a[N[2]]) / 2; o = [a[n] for n in ('rec', 'more') if a[n] is not None]; b = max(o, key=np.mean) if o else None
        f = lambda v: '   -  ' if v is None else f'{v.mean():.3f}'; g = lambda x, y: '       -       ' if x is None or y is None else e(x - y); print(f'{u:4}: {f(a["rec"])} {f(a["more"])} {f(t)} | {g(t, a["rec"])}  {g(t, a["more"])}  {g(t, b)}', '  TEST' if u in (40, 100) else '')
if sys.argv[-1].endswith('.gz'): f = gzip.open(sys.argv[-1], 'wt', newline=''); w = csv.writer(f); w.writerow('player,price,block,race,tetrises,lines,topped,nes,luck'.split(',')); w.writerows(rows); f.close()
