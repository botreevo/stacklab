# The `test` step of tools/predictor.py, run inside it: the five tests of PLAN.md, "The network that predicts a weakened player", once, on the final games.
# Writes loss.csv, true.csv, first.csv, onwards.csv and best.csv, and prints a summary
net = at(open(at('best')).read()); n = C['test']; games('test', n, 5000); z, f = load('test', n), files('test', n); big = max(C['learn']); tr = load('learn', big); trf = files('learn', big); rng = np.random.default_rng(5)
def write(name, head, rows): w = csv.writer(open(at(name), 'w'), lineterminator='\n'); w.writerow(head.split(',')); w.writerows([[f'{v:.5f}' if isinstance(v, float) else v for v in r] for r in rows])
# the rivals learn from the same games, and their settings are chosen on the games to choose by
zc = load('choose', C['choose']); options = [(a, b, c, d) for a in (10, 20) for b in (5, 10) for c in (3, 30) for d in (10, 40)]; o = min(options, key=lambda o: loss(Table(tr, o)(zc), zc).mean()); table = Table(tr, o); print('table', o)
some = np.sort(rng.permutation(len(trf))[:24]); fixed = Corrected(*(lambda p: (np.concatenate([np.fromfile(trf[i], T) for i in some])[p], full([trf[i] for i in some])[p]))(rng.permutation(sum(os.path.getsize(trf[i]) for i in some) // 56)))
P = {'network': say(net, f), 'table': table(z), 'step 1 corrected': fixed(z, full(f))}; L = {k: loss(p, z) for k, p in P.items()}; g = Games(z)
fifth = np.minimum((z['setting'] * 5).astype(int), 4); groups = {'all': np.zeros(len(z), int), 'setting': fifth, 'stage': np.where(z['left'] == 100, 10, z['left'] // 10), 'aim': z['aim'].astype(int)}
names = {'all': lambda i: 'all', 'setting': lambda i: f'setting {i / 5:.1f} to {(i + 1) / 5:.1f}', 'stage': lambda i: 'first board' if i == 10 else f'{i * 10} to {i * 10 + 9} left', 'aim': lambda i: f'going for {i}'}
rows = []
for k, v in groups.items():
    for i in np.unique(v): q = v == i; rows.append([names[k](i), int(q.sum()), *[float(x) for x in (*g.mean(L['network'], q), *g.mean(L['table'] - L['network'], q), *g.mean(L['step 1 corrected'] - L['network'], q))]])
write('loss.csv', 'which,boards,network,error,table loses more by,error,step 1 corrected loses more by,error', rows)
for r in rows: print('loss', *[f'{v:.4f}' if isinstance(v, float) else v for v in r], sep='\t')
# do its chances come true: n or more, for every n the cells allow, in ten bins of what was said. A game counts once a bin, by its first board there.
# Not by a random one: games that linger in a bin would weigh too little, and how long they linger depends on how they end. That finds gaps in chances that are exactly right
rows = []; c = cap(z); m = more(z); summary = {}
for name, p in P.items():
    a = orMore(p)
    for k, v in groups.items():
        for i in np.unique(v):
            idx = np.sort(rng.permutation(np.flatnonzero(v == i))); gaps, var, w = [], [], []
            for t in range(1, 11):
                j = idx[c[idx] >= t]; b = np.minimum((a[j, t] * 10).astype(int), 9); _, u = np.unique(b.astype(np.int64) << 32 | z['game'][j], return_index=True); j, b = j[u], b[u]; q, y = a[j, t], m[j] >= t
                for h in np.unique(b):
                    e = b == h; N = int(e.sum()); s_, h_ = float(q[e].mean()), float(y[e].mean()); se = float((q[e] * (1 - q[e])).sum() ** .5 / N); rows.append([name, names[k](i), t, int(h), N, s_, h_, se])
                    if N >= 1000: gaps.append(s_ - h_); var.append(se ** 2); w.append(N)
            if gaps: gaps, var = np.array(gaps), np.array(var); beyond = np.abs(gaps) - 2 * var ** .5; summary[name, names[k](i)] = r = [len(gaps), int((beyond > .03).sum()), float(np.abs(gaps).max() * 100), float(np.abs(gaps).mean() * 100), float(np.sqrt(2 / np.pi) * (var ** .5).mean() * 100), float(noise(gaps, var) * 100)]; print('true', name, names[k](i), *[f'{x:.2f}' if isinstance(x, float) else x for x in r], sep='\t')
write('true.csv', 'forecast,which,n or more,bin,games,said,happened,luck', rows)
write('true-summary.csv', 'forecast,which,bins of 1000 games,over 3 points beyond twice their error,largest gap,average gap,average gap from luck alone,root mean square less luck', [[*k, *v] for k, v in summary.items()])
# the first board alone
k = C['first']; cells = [(s_, a) for s_ in np.linspace(0, 1, 11) for a in range(1, 11)]; F = S['first']; r = play('first', [(F + i * k + j, F + i * k + j, f'{s_:.6f}', f'{share(s_):.6f}', a, 0, 100, 0, '-') for i, (s_, a) in enumerate(cells) for j in range(k)], 500)
e = np.zeros(110, T); e['left'] = 100; e['setting'] = [c[0] for c in cells]; e['aim'] = [c[1] for c in cells]; e['goal'] = e['aim']; e.tofile(at('empty.boards')); E = {'network': say(net, [at('empty.boards')]), 'table': table(e), 'step 1 corrected': fixed(e, full([at('empty.boards')]))}
hap = np.stack([(r[:, 1].reshape(110, k) >= t).mean(1) for t in range(1, 11)], 1); rows = []; own = np.arange(110), e['aim'].astype(int) - 1
for name, p in E.items():
    a = orMore(p)[:, 1:]; v = a * (1 - a) / k; gap = a - hap; print('first', name, f'its goal: average gap {np.abs(gap[own]).mean() * 100:.2f}, from luck alone {(v[own] ** .5).mean() * 79.8:.2f}, less luck {noise(gap[own], v[own]) * 100:.2f}, largest {np.abs(gap[own]).max() * 100:.1f}; every n: less luck {noise(gap, v) * 100:.2f}', sep='\t')
    rows += [[name, f'{c[0]:.1f}', c[1], t + 1, float(a[i, t]), float(hap[i, t])] for i, c in enumerate(cells) for t in range(10)]
write('first.csv', 'forecast,setting,goal,n or more,said,happened', rows)
# 200 boards played on 500 times
j = np.sort(rng.permutation(np.flatnonzero((z['left'] >= 10) & (z['left'] <= 90)))[:200]); b = z[j]; b.tofile(at('on.boards')); F = S['on']; hexes = [''.join(f'{v:03x}' for v in x) for x in b['rows']]
r = play('on', [(F + i * 500 + q, F + i * 500 + q, f"{x['setting']:.6f}", f"{share(x['setting']):.6f}", x['made'] + x['aim'], 0, x['left'], x['made'], hexes[i]) for i, x in enumerate(b) for q in range(500)], 1000)
gain = (r[:, 1].reshape(200, 500) - b['made'][:, None]).astype(int); hap = np.stack([(gain >= t).mean(1) for t in range(1, 11)], 1); freq = np.stack([(gain == t).mean(1) for t in range(11)], 1); Q = {'network': say(net, [at('on.boards')]), 'table': table(b), 'step 1 corrected': fixed(b, full([at('on.boards')]))}; rows = []; open_ = np.arange(1, 11)[None] <= cap(b)[:, None]
luck = -(freq * np.log(np.maximum(freq, 1e-9))).sum(1) + ((freq > 0).sum(1) - 1) / 1000
for name, p in Q.items():
    a = orMore(p)[:, 1:]; v = hap * (1 - hap) / 499; gap = a - hap; ownk = np.arange(200), np.minimum(b['aim'], 10) - 1; l = -(freq * np.log(np.maximum(p, 1e-9))).sum(1); print('onwards', name, f'chance of what it goes for off by {noise(gap[ownk], v[ownk]) * 100:.2f} points (root mean square less luck), of any n possible {noise(gap[open_], v[open_]) * 100:.2f}; loss above the pieces\' own luck {(l - luck).mean():.4f} of {l.mean():.4f}', sep='\t')
    rows += [[name, i, int(b['left'][i]), float(b['setting'][i]), int(b['aim'][i]), t + 1, float(a[i, t]), float(hap[i, t])] for i in range(200) for t in range(10) if open_[i, t]]
write('onwards.csv', 'forecast,board,left,setting,aim,n or more,said,happened', rows)
# the best goal, chosen anew: is the highest of ten chances too high?
k = C['best']; F = S['best']; s_, w = drawn(F, k); p_ = share(s_); e = np.zeros(k, T); e['left'] = 100; e['setting'] = s_.astype('f4'); e['aim'] = e['goal'] = w; e.tofile(at('best.boards')); rows = []; res = {}
for kind in ('n itself', 'best at first', 'best anew'):
    t_ = {'n itself': 0 * w, 'best at first': -w, 'best anew': w}[kind]; r = play('best-' + kind.replace(' ', '-'), [(F + i, F + i, f'{s_[i]:.6f}', f'{p_[i]:.6f}', w[i], t_[i], 100, 0, '-') for i in range(k)], 500, PREDICTOR=f'{at("predict.so")}:{net}')
    q = orMore(say(net, [at('best.boards')]))[np.arange(k), w] if kind == 'n itself' else r[:, 4]; res[kind] = q, r[:, 1] >= w
for kind, (q, y) in res.items():
    for name, x in [('all', q >= 0), ('5% to 95%', (q > .05) & (q < .95))] + [(f'{i * 10}% to {i * 10 + 10}%', np.minimum((q * 10).astype(int), 9) == i) for i in range(10)]:
        if x.sum(): N = int(x.sum()); rows.append([kind, name, N, float(q[x].mean()), float(y[x].mean()), float((q[x] - y[x]).mean() * 100), float((q[x] - y[x]).std() / N ** .5 * 100)])
write('best.csv', 'goal,said,games,mean said,happened,points too high,error', rows)
for r in rows: print('best', *[f'{v:.4f}' if isinstance(v, float) else v for v in r], sep='\t')
for kind in ('best at first', 'best anew'): d = res[kind][1].astype(float) - res['n itself'][1]; print('best', kind, f'makes n more often than going for n itself by {d.mean() * 100:.2f} ± {d.std() / k ** .5 * 100:.2f} points', sep='\t')
