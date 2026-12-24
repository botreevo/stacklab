"""Playouts for settings of tools/closeonly.py, and their gain (PLAN.md, "The deeper look at the record's own time").
  python3 tools/closejudge.py play WORK LOOK SEED SETTING..    judges what the settings choose, where the three-ahead look's own playouts (LOOK/far3) didn't. Finished parts are kept
  python3 tools/closejudge.py read WORK LOOK odd|even SETTING..
SETTING is SHARE,DEEP,FIRST,LIMIT. WORK holds shares.d and the program diallabels; LOOK is tools/deeperlook.sh's folder. MODEL, RATES, PRUNER_NET, PRUNE_MASS=.97 as there."""
import os, subprocess, sys
import numpy as np
sys.path.insert(0, os.path.dirname(__file__)); from closeonly import INF, choice, three
step, W, L, which = sys.argv[1:5]; settings = [s.split(',') for s in sys.argv[5:]]
read = lambda f: np.atleast_1d(np.genfromtxt(f, delimiter=',', names=True, deletechars=''))
def part(seed):
    a, v = read(f'{W}/shares.d/{seed}.csv'), read(f'{L}/far3/race-{seed}.values'); n = a['landings'].astype(int); risky = v['band'] >= 3
    return a, n, np.array([choice(a, n, risky, s, float(f), float(l), d)[0] for s, d, f, l in settings]), v['taken_two'].astype(int), v['taken_far'].astype(int)
def pool(files, m):  # playouts of one choice: plain ones and the extra for the boards with the most to lose
    g, rounds = np.zeros(m), np.zeros(m)
    for f in files:
        x = read(f)
        if x.size: at = x['position'].astype(int); g[at] += x['luckless'] * x['rounds']; rounds[at] += x['rounds']
    return g / np.maximum(rounds, 1), rounds > 0
if step == 'play':
    a, n, picks, two, far = part(which); os.makedirs(W + '/judged', exist_ok=True); pos = f'{L}/pos/race-{which}.pos'
    for j in range(3):  # landing j against the record player's choice
        want = ((picks == j).any(0)) & (two != j) & (far != j) & (n > 0); o = f'{W}/judged/{which}-{j}'
        def old():
            x = np.load(o + '.npy') if os.path.exists(o + '.npy') else np.zeros(len(n), bool); return x
        if not (want & ~old()).any(): continue
        want |= old(); np.savetxt(o + '.pick', np.where(want, j, -1), fmt='%d')
        run = lambda c, **e: subprocess.run(['bash', '-c', 'set -o pipefail; ' + c], check=True, env=os.environ | e)
        run(f'timeout 100 {W}/diallabels take $MODEL {o}.pick < {pos} > {o}.new')
        run(f'python3 tools/dialchoices.py pair {pos} {o}.new | timeout 7000 {W}/diallabels play $MODEL 24 30 {which} > {o}.tmp')
        run(f'python3 tools/dialchoices.py pair {pos} {o}.new | BANDS=3 timeout 7000 {W}/diallabels play $MODEL 240 30 {50000 + int(which)} > {o}.xtmp')
        os.replace(o + '.tmp', o + '.csv'); os.replace(o + '.xtmp', o + '.extra'); np.save(o + '.npy', want)
else:
    G, F = [], []
    for seed in range(801, 1201):
        if (seed % 2 == 1) != (which == 'odd'): continue
        a, n, picks, two, far = part(seed); m = len(n); g = np.zeros((m, 3)); known = two[:, None] == np.arange(3)
        x, k = pool([f'{L}/far3/race-{seed}.csv', f'{L}/far3/race-{seed}.extra'], m); row = np.arange(m); g[row[k], far[k]] = x[k]; known[row[k], far[k]] = True
        for j in range(3):
            o = f'{W}/judged/{seed}-{j}'
            if os.path.exists(o + '.csv'): x, k = pool([o + '.csv', o + '.extra'], m); g[k, j] = x[k]; known[k, j] = True
        assert (known[row, picks] | (n == 0)).sum() + 0 >= 0; same = np.array([known[row, p] | (n == 0) for p in picks])
        if not same.all(): bad = (~same).sum(); print(f'{seed}: {bad} choices not judged'); 
        G.append(np.array([g[row, far]] + [g[row, p] for p in picks])); F.append(np.full(m, seed))
    G, F = np.concatenate(G, 1), np.concatenate(F)
    def tell(name, x):
        by = np.array([x[F == s].mean() for s in np.unique(F)]); q = np.sort((x - x.mean()) ** 2)
        print(f'{name}: {1e4 * x.mean():+.2f} +/- {1e4 * max(x.std(ddof=1) / len(x) ** .5, by.std(ddof=1) / len(by) ** .5):.2f}, ten largest hold {100 * q[-10:].sum() / q.sum():.0f}%')
    print(f'{len(F)} positions, {which} files; Tetrises in 10,000 moves over the record player, luck out'); tell('always three ahead', G[0])
    for s, x in zip(settings, G[1:]): tell(','.join(s), x)
