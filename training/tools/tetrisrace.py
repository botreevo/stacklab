"""Does the app's race work when it's counted in Tetrises? RESULTS.md, same title. Run in a folder with src/tetrisrace.c built as ./tetrisrace.
  python3 tetrisrace.py play APP GAMES CORES     games of every kind of player and what both networks forecast; APP: the folder with nes-value.weights and record-value.weights
  python3 tetrisrace.py read APP [SECONDS HOLD [below]]     the table; with SECONDS and HOLD, for the Tetris version by those; below: the gap counts what's below 0 too
The rule is server/match.wac's: seconds ahead = time x (a - b) / (the leader's count + one Tetris), counts being what's scored and forecast for 100 pieces less an empty board's, never below 0."""
import os, subprocess, sys, itertools, numpy as np
from concurrent.futures import ThreadPoolExecutor
N, END, STEP = 600, 1200, .5
R = np.dtype([('rows', '<u2', 20), ('score', '<u4'), ('tet', '<u2'), ('over', 'u1'), ('piece', 'u1')])
PLAYERS = dict(ai=('tetris', '0'), strong=('tetris', '.01'), good=('tetris', '.02'), middling=('tetris', '.05'), weak=('tetris', '.1'), novice=('tetris', '.2'), beginner=('low', '.1'), careful=('low', '.02'))
PACE = dict(ai=3, strong=2, good=2.5, middling=3, weak=3.5, novice=4, beginner=5, careful=4) # seconds a piece
def play(app, games, cores):
    def one(k):
        (kind, slip), twin = k; f = f'{kind}{slip}-{twin}'
        if os.path.exists(f + '.t'): return
        def run(net, a, i, o): subprocess.run(['nice', './tetrisrace', *a], stdin=open(i) if i else None, stdout=open(o, 'wb'), env={**os.environ, 'TWIN': str(twin), 'NES': f'{app}/{net}-value.weights'}, check=True)
        run('record', ['play', kind, slip, '700000001', games, str(N)], None, f + '.g'); run('nes', ['judge'], f + '.g', f + '.n'); run('record', ['judge'], f + '.g', f + '.part'); os.rename(f + '.part', f + '.t')
    with ThreadPoolExecutor(cores) as x: list(x.map(one, [(k, w) for k in dict.fromkeys(PLAYERS.values()) for w in ((0, 1) if k[1] != '0' else (0,))]))
curve = lambda x: .5 * (x + np.sqrt(x * x + .01)) # thousands
EMPTY = {}
def load(p, twin=0, _c={}):
    k = PLAYERS[p], twin
    if k not in _c:
        f = f'{k[0][0]}{k[0][1]}-{twin}'; g = np.fromfile(f + '.g', R).reshape(-1, N); z = {}
        for v, c in (('n', g['score'] / 1000), ('t', g['tet'] * 1.2)):
            x = np.fromfile(f'{f}.{v}', '<f4').reshape(-1, N); e = EMPTY[v]
            s = np.where(g['over'] > 0, c, c + curve(x)) - e; z[v] = np.c_[np.zeros(len(s)), s] / 1.2 # in Tetrises, or 1,200 points
        z.update(over=np.c_[np.zeros(len(g)), g['over']].astype(bool), piece=np.c_[np.full(len(g), 7), g['piece']], made=np.c_[np.zeros(len(g)), np.diff(g['tet'].astype(int), axis=1, prepend=0)] > 0, tet=np.c_[np.zeros(len(g)), g['tet']])
        _c[k] = z
    return _c[k]
def race(p, q, sp, sq, v, L=20, H=10, seed=0, below=False):
    A, B = load(p), load(q, int(p == q)); G = len(A['tet']); r = I = np.arange(G)
    t = np.arange(STEP, END + 1e-9, STEP); rng = np.random.default_rng(1000 + seed)
    def at(s): # pieces landed by each moment: times spread by 40% around the pace
        d = np.cumsum(s * rng.lognormal(-.08, .4, (G, N)), 1); return np.stack([np.searchsorted(d[i], t, 'right') for i in range(G)])
    na, nb = at(sp), at(sq); w = int(H / STEP)
    a, b = A[v][r[:, None], na], B[v][I[:, None], nb]; oa, ob = A['over'][r[:, None], na], B['over'][I[:, None], nb]
    x, y = np.maximum(a, 0), np.maximum(b, 0); lead = t * ((a - b) if below else (x - y)) / (np.maximum(x, y) + 1); side = np.where(lead >= L, 1, np.where(lead <= -L, -1, 0))
    placed = lambda n, z, i: np.diff(n, axis=1, prepend=0) > 0
    pa, pb = placed(na, A, r), placed(nb, B, I); Ia = pa & (A['piece'][r[:, None], na] == 0); Ib = pb & (B['piece'][I[:, None], nb] == 0); Ta = pa & A['made'][r[:, None], na]; Tb = pb & B['made'][I[:, None], nb]
    run = np.zeros(G, int); last = np.zeros(G, int); won = np.zeros(G); when = np.full(G, float(END)); going = np.ones(G, bool); how = np.zeros(G, int); began = np.zeros(G, int)
    better = lambda i, m: np.where(x[m, i] != y[m, i], np.sign(x[m, i] - y[m, i]), np.sign(a[m, i] - b[m, i]))
    ahead = np.zeros(G); flips = np.zeros(G); onI = np.zeros(G); big = np.zeros(G)
    for i in range(len(t)):
        s = side[:, i]; same = (s == last) & (s != 0); began = np.where(~same, i, began); run = np.where(same, run + 1, 0); last = s
        now = np.sign(x[:, i] - y[:, i]); f = going & (now != 0) & (ahead != 0) & (now != ahead); flips += f; onI += f & (np.where(now > 0, Ia[:, i], Ib[:, i])); ahead = np.where(now != 0, now, ahead)
        stop = going & ((oa[:, i] & ob[:, i]) | (oa[:, i] & (b[:, i] < 0)) | (ob[:, i] & (a[:, i] < 0))); held = going & (run >= w) & ~stop
        won[held] = s[held]; when[held] = t[i]; how[held] = 1; won[stop] = better(i, stop); when[stop] = t[i]; how[stop] = 2; going &= ~(held | stop)
        if not going.any(): break
    m = how == 1; k = began; win = np.where(won > 0, Ta[r, k], Tb[r, k]) & m # the winning hold began as the winner made a Tetris
    e = np.minimum((when / STEP).astype(int) - 1, len(t) - 1); hi = np.maximum(x[r, e], y[r, e]); less = t[e] * (np.abs(x[r, e] - y[r, e]) - 1) / np.maximum(hi, 1e-9) < L # one Tetris fewer and it wouldn't be 20 s
    return dict(won=won, when=when, how=how, lucky=win, thin=less & m, flips=flips, onI=onI, tets=(A['tet'][r, na[r, e]], B['tet'][I, nb[r, e]]))
PAIRS = [('strong', 'strong', 2, 2), ('middling', 'middling', 3, 3), ('novice', 'novice', 4, 4), ('beginner', 'beginner', 5, 5), ('careful', 'careful', 4, 4), ('careful', 'careful', 3, 4), ('careful', 'beginner', 4, 5), ('middling', 'careful', 3, 4), ('strong', 'good', 2, 2.5), ('good', 'middling', 2.5, 3), ('middling', 'weak', 3, 3.5), ('weak', 'novice', 3.5, 4), ('novice', 'beginner', 4, 5), ('strong', 'middling', 2, 3), ('good', 'novice', 2.5, 4), ('strong', 'ai', 2.5, 3), ('ai', 'good', 3, 3), ('ai', 'middling', 3, 3), ('ai', 'novice', 3, 4), ('ai', 'beginner', 3, 5)]
def show(L=20, H=10, vs='nt', pairs=PAIRS, below=False):
    print(f"{'pair, seconds a piece':34}{'counts':>7}{'median':>8}{'10-90%':>14}{'over 20m':>9}{'by death':>9}{'first wins':>11}{'changes':>8}{'on an I':>8}{'any on I':>9}{'began on Tetris':>16}{'one T short':>12}{'Tetrises':>12}")
    tot = {v: [] for v in vs}
    for n, (p, q, a, b) in enumerate(pairs):
        for v in vs:
            z = race(p, q, a, b, v, L, H, n, below); m = z['how'] == 1; w = z['when'] / 60
            row = [np.median(w), *np.percentile(w, [10, 90]), 100 * np.mean(z['how'] == 0), 100 * np.mean(z['how'] == 2), 100 * np.mean((z['won'] + 1) / 2), z['flips'].mean(), z['onI'].mean(), 100 * np.mean(z['onI'] > 0), 100 * z['lucky'][m].mean() if m.any() else np.nan, 100 * z['thin'][m].mean() if m.any() else np.nan]; tot[v].append(row)
            print(f"{f'{p} {a} - {q} {b}':34}{'NES' if v == 'n' else 'Tetris':>7}{row[0]:7.1f}m{row[1]:7.1f}-{row[2]:4.1f}m{row[3]:8.1f}%{row[4]:8.1f}%{row[5]:10.1f}%{row[6]:8.1f}{row[7]:8.1f}{row[8]:8.0f}%{row[9]:15.0f}%{row[10]:11.0f}%{z['tets'][0].mean():7.1f}{z['tets'][1].mean():5.1f}")
    for v in vs: print('mean', 'NES' if v == 'n' else 'Tetris', np.nanmean(tot[v], 0).round(1))
    return tot
if __name__ == '__main__':
    if sys.argv[1] == 'play': play(sys.argv[2], sys.argv[3], int(sys.argv[4])); sys.exit()
    for v, net in (('n', 'nes'), ('t', 'record')):
        o = subprocess.run(['./tetrisrace', 'judge'], input=np.zeros(1, R).tobytes(), capture_output=True, env={**os.environ, 'NES': f'{sys.argv[2]}/{net}-value.weights'}, check=True).stdout; EMPTY[v] = float(curve(np.frombuffer(o, '<f4')[0].astype(float)))
    print('empty board, thousands:', EMPTY)
    if len(sys.argv) > 3: show(float(sys.argv[3]), float(sys.argv[4]), 't', below='below' in sys.argv)
    else:
        for p in PLAYERS: z = load(p); n = int(600 / PACE[p]); print(f"{p:9} {PACE[p]} s a piece: Tetrises in 10 minutes {z['tet'][:, n].mean():5.1f}, out by then {100 * z['over'][:, n].mean():3.0f}%")
        show()
