"""Trains and tests the network that predicts a weakened player, whichever player it is (PLAN.md, "The network that predicts a weakened player").
  python3 tools/predictor.py CONFIG.json STEP...     steps, in order: build mark learn train choose test. Each picks up where it stopped
CONFIG: dir (where everything goes), model (step 1's network), env (what src/listplay.c needs: TEN_TABLE, OPINION), range [strongest, weakest share],
  seeds {mark, learn, choose, test, first, on, best}, learn [games, ...], and how many games: mark, choose, test, first (a cell), best.
The slider: a setting from 0 (strongest) to 1 (weakest), equal steps being equal steps in average Tetrises going for 5."""
import numpy as np, sys, os, json, subprocess, glob, csv, time
from concurrent.futures import ThreadPoolExecutor
C = json.load(open(sys.argv[1])); D = C['dir']; os.makedirs(D, exist_ok=True); HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
T = np.dtype([('rows','<u2',20),('left','u1'),('made','u1'),('final','u1'),('topped','u1'),('goal','u1'),('aim','u1'),('none','u1',2),('setting','<f4'),('game','<u4')])
ENV = {**os.environ, **C['env']}; CORES = os.cpu_count(); S = C['seeds']; at = lambda *a: os.path.join(D, *a)
def pool(f, items):
    with ThreadPoolExecutor(CORES) as p: return list(p.map(f, items))
def build():
    g = subprocess.run("printf 'include Makefile\nshow:\n\t@echo $(GOALS)\n' | make -s -f - show ARCH=native", shell=True, cwd=HERE, capture_output=True, text=True, check=True).stdout.strip() + ' -DKNOWNI=1'
    p = g.replace('-DDELTA=2', '') + ' -DDELTA=0 -DINPUTS=48'
    for c in (f'{g} src/listplay.c -ldl -lm -o {at("listplay")}', f'{p} src/predict.c -lm -o {at("predict")}', f'{p} -shared -fPIC -Wl,-Bsymbolic -DFORECAST src/predict.c -lm -o {at("predict.so")}'): subprocess.run('gcc ' + c, shell=True, cwd=HERE, check=True)
def play(name, games, chunk, **env): # games: columns id seed setting share goal target left made rows. Returns id,final,topped,aim,said. With BOARDS=1 the boards go beside
    os.makedirs(at(name), exist_ok=True)
    def one(i):
        o = at(name, str(i))
        if not os.path.exists(o + '.csv'):
            e = {**ENV, **{k: str(v) for k, v in env.items()}}
            if 'BOARDS' in env: e['BOARDS'] = o + '.part'
            r = subprocess.run([at('listplay'), 'play', C['model']], input='\n'.join(' '.join(map(str, x)) for x in games[i * chunk:(i + 1) * chunk]) + '\n', env=e, capture_output=True, text=True); assert r.returncode == 0, r.stderr
            if 'BOARDS' in env: os.replace(o + '.part', o + '.boards')
            open(o + '.tmp', 'w').write(r.stdout); os.replace(o + '.tmp', o + '.csv')
        return np.loadtxt(o + '.csv', delimiter=',', ndmin=2)
    r = np.concatenate(pool(one, range((len(games) + chunk - 1) // chunk))); assert len(r) == len(games); return r
def mark():
    n = C['mark']; raw = np.linspace(*C['range'], 21); r = play('mark', [(S['mark'] + i * n + j, S['mark'] + i * n + j, 0, x, 5, 0, 100, 0, '-') for i, x in enumerate(raw) for j in range(n)], 1000)
    a = r[:, 1].reshape(21, n).mean(1); w = [[v, 1] for v in a]; i = 0
    while i < len(w) - 1: # never stronger further on
        if w[i][0] < w[i + 1][0]: b = w.pop(i + 1); w[i] = [(w[i][0] * w[i][1] + b[0] * b[1]) / (w[i][1] + b[1]), w[i][1] + b[1]]; i = max(i - 1, 0)
        else: i += 1
    m = np.concatenate([[v] * k for v, k in w]); s = (m[0] - m) / (m[0] - m[-1]); np.savetxt(at('marks.csv'), np.c_[s, raw, m, a], delimiter=',', header='setting,share,average,as played', comments='', fmt='%.5f')
def marks(): return np.loadtxt(at('marks.csv'), delimiter=',', skiprows=1)
def share(s): m = marks(); return np.interp(s, m[:, 0] + np.arange(len(m)) * 1e-9, m[:, 1])
def average(s): m = marks(); return np.interp(s, m[:, 0] + np.arange(len(m)) * 1e-9, m[:, 2])
def drawn(first, n): # settings and goals of games first .. first+n-1, the same whatever n is
    s, g = np.empty(n), np.empty(n, int)
    for a in range(0, n, 1000):
        r = np.random.default_rng(first + a); u, v, w, x, y = r.random((5, 1000))[:, :n - a]; s[a:a + 1000] = np.where(u < .1, 0, np.where(u < .2, 1, v))
        near = np.clip(np.round(average(s[a:a + 1000])) + np.floor(x * 5) - 2, 1, 10); g[a:a + 1000] = np.where(w < .5, 1 + np.floor(y * 10), near)
    return s, g
def games(which, n, chunk):
    f = S[which]; s, g = drawn(f, n); p = share(s); return play(which, [(f + i, f + i, f'{s[i]:.6f}', f'{p[i]:.6f}', g[i], 0, 100, 0, '-') for i in range(n)], chunk, BOARDS=1)
def learn():
    games('choose', C['choose'], 5000)
    for n in C['learn']: t = time.time(); games('learn', n, 5000); print(f'{n} games there, {time.time() - t:.0f}s more', flush=True)
load = lambda w, n: np.concatenate([np.fromfile(at(w, f'{i}.boards'), T) for i in range(n // 5000)])
def train():
    size = {n: sum(os.path.getsize(at('learn', f'{i}.boards')) for i in range(n // 5000)) / 56 for n in C['learn']}; full = int(4 * size[max(size)] / 128)
    jobs = [(n, k, seed) for n in reversed(C['learn']) for k in sorted({int(4 * size[n] / 128), full}, reverse=True) for seed in (1, 2)]
    def one(j):
        n, k, seed = j; o = at(f'net-{n}-{"long" if k == full else "four"}-{seed}')
        if not os.path.exists(o): r = subprocess.run([at('predict'), 'train', C['model'], o + '.part', str(seed), str(k)] + [at('learn', f'{i}.boards') for i in range(n // 5000)], env={**ENV, 'LAMBDA': '.8'}, capture_output=True, text=True); assert r.returncode == 0, r.stderr; open(o + '.log', 'w').write(r.stdout); os.replace(o + '.part', o)
        print(os.path.basename(o), k, 'steps', flush=True)
    pool(one, sorted(jobs, key=lambda j: -j[1]))
def say(net, files): return np.concatenate(pool(lambda f: np.frombuffer(subprocess.run([at('predict'), 'say', net, f], env=ENV, capture_output=True, check=True).stdout, '<f4').reshape(-1, 11), files))
def full(files): return np.concatenate(pool(lambda f: np.frombuffer(subprocess.run([at('listplay'), 'say', C['model'], f], env=ENV, capture_output=True, check=True).stdout, '<f4').reshape(-1, 10), files))
files = lambda w, n: [at(w, f'{i}.boards') for i in range(n // 5000)]
def cap(z): return np.minimum(10, np.minimum(z['left'], (np.unpackbits(z['rows'].copy().view('u1').reshape(len(z), -1), axis=1).sum(1) + 4 * z['left'].astype(int)) // 40))
more = lambda z: z['final'].astype(int) - z['made']
loss = lambda p, z: -np.log(np.maximum(p[np.arange(len(z)), more(z)], 1e-9))
class Games: # means a board, with errors from resampling whole games
    def __init__(s, z): s.g = np.unique(z['game'], return_inverse=True)[1]; s.G = s.g.max() + 1; s.W = np.random.default_rng(1).multinomial(s.G, [1 / s.G] * s.G, 400)
    def mean(s, x, k=slice(None)): n, t = np.bincount(s.g[k], minlength=s.G), np.bincount(s.g[k], x[k], minlength=s.G); return t.sum() / n.sum(), ((s.W @ t) / np.maximum(s.W @ n, 1)).std()
def choose():
    n = C['choose']; z = load('choose', n); f = files('choose', n); g = Games(z); L = {os.path.basename(a): loss(say(a, f), z) for a in sorted(glob.glob(at('net-*-[12]')))}; first = z['left'] == 100
    kinds = {}; [kinds.setdefault(a.rsplit('-', 1)[0], []).append(a) for a in L]; pair = lambda k: np.mean([L[a] for a in kinds[k]], 0); out = csv.writer(open(at('sizes.csv'), 'w'), lineterminator='\n'); out.writerow('games,training,seed 1,seed 2,loss,gain on half or less,error,first board,gain,error'.split(',')); before = None; best = None
    for n in C['learn']:
        ks = sorted((k for k in kinds if k.startswith(f'net-{n}-')), key=lambda k: pair(k).mean())
        for k in ks: x = pair(k); d = before - x if before is not None else x * 0; out.writerow([n, k.split('-')[2]] + [f'{v:.5f}' for v in (*[L[a].mean() for a in kinds[k]], x.mean(), *g.mean(d), x[first].mean(), *g.mean(d, first))])
        before = pair(ks[0]); best = min(kinds[ks[0]], key=lambda a: L[a].mean())
    open(at('best'), 'w').write(best); out = None
# the two cheap rivals
class Table: # of (setting, pieces left, aim), and the count too where there are games enough
    def __init__(s, z, o): s.o = o; c = s.cells(z); f = np.zeros((o[0] + 1, 99 // o[1] + 1, 11, 11, 11)); np.add.at(f, c + (more(z),), 1); mid = f.sum(2, keepdims=True); low = mid.sum((0, 3), keepdims=True); p0 = (low + .1) / (low + .1).sum(-1, keepdims=True); p1 = mid + o[2] * p0; p1 /= p1.sum(-1, keepdims=True); f += o[3] * p1; s.p = f / f.sum(-1, keepdims=True)
    def cells(s, z): return np.round(z['setting'] * s.o[0]).astype(int), (z['left'].astype(int) - 1) // s.o[1], z['made'].astype(int), z['aim'].astype(int)
    def __call__(s, z): q = s.p[s.cells(z)] * (np.arange(11) <= cap(z)[:, None]); return q / q.sum(1, keepdims=True)
class Corrected: # step 1's chance of n or more, going for n, corrected by a logistic regression for each n on the setting, the pieces left and the aim
    def x(s, z, f, n): l = np.log(np.clip(f[:, n - 1], 1e-6, 1 - 1e-6) / (1 - np.clip(f[:, n - 1], 1e-6, 1 - 1e-6))); t = z['setting']; h = z['left'] / 100; a = z['aim'].astype(int); d = np.clip(a - n, -3, 3); return np.stack([np.ones(len(z)), t, t * t, h, h * h, t * h, l, l * t, l * t * t, l * h, l * l, a, a * t, np.log(h), t * np.log(h)] + [v * w for i in range(-3, 4) for w in [d == i] for v in (1., t)], 1)
    def __init__(s, z, f):
        s.w = []; c = cap(z)
        for n in range(1, 11):
            k = np.flatnonzero(c >= n)[:300000]; x, y = s.x(z[k], f[k], n), more(z[k]) >= n; w = np.zeros(x.shape[1])
            for _ in range(25): q = 1 / (1 + np.exp(-np.clip(x @ w, -30, 30))); w += np.linalg.solve((x * (q * (1 - q) + 1e-9)[:, None]).T @ x + np.eye(len(w)), x.T @ (y - q) - w)
            s.w.append(w)
    def __call__(s, z, f): c = cap(z); q = np.stack([np.ones(len(z))] + [np.where(c >= n, 1 / (1 + np.exp(-np.clip(s.x(z, f, n) @ s.w[n - 1], -30, 30))), 0) for n in range(1, 11)] + [np.zeros(len(z))], 1); q = np.minimum.accumulate(q, 1); return q[:, :-1] - q[:, 1:]
orMore = lambda p: p[:, ::-1].cumsum(1)[:, ::-1]
def noise(gap, var): return np.sign((gap ** 2 - var).mean()) * abs((gap ** 2 - var).mean()) ** .5 # root mean square less what luck gives
if __name__ == '__main__':
    for s in sys.argv[2:]:
        began = time.time()
        if s == 'test': exec(open(os.path.join(HERE, 'tools/predictor_test.py')).read())
        else: globals()[s]()
        print(s, f'done, {time.time() - began:.0f}s', flush=True)
