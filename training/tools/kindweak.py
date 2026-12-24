"""Are the same deals kind to weak players? Splits the spread of results into deal, player and chance (PLAN.md, "How kind is a sequence?").
  python3 tools/kindweak.py DIR SEED DEALS TIMES OUTDIR     DIR/P-K.csv: src/listplay.c's lines of player P, chunk K, deal by deal, TIMES games each"""
import numpy as np, glob, sys, csv, json, subprocess, os
D, seed, N, R, out = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), int(sys.argv[4]), sys.argv[5]
names = ['drops 3%, goal 7', 'drops 21%, goal 5', 'drops 36%, goal 3', 'early network 26, goal 4', 'early network 52, goal 3']; P = len(names); num = lambda f: int(f.split('-')[-1][:-4])
X = np.stack([np.concatenate([np.loadtxt(f, delimiter=',') for f in sorted(glob.glob(f'{D}/{p}-*.csv'), key=num)])[:, 1].reshape(N, R) for p in range(P)]) # player, deal, time
rng = np.random.default_rng(1); W = [np.arange(N)] + [rng.integers(0, N, N) for _ in range(1000)]
def split(x, d): # variance between deals beyond chance, and of chance
    m, c = x[d].mean(1), x[d].var(1, ddof=1).mean(); return max(m.var(ddof=1) - c / R, 1e-9), c
def shown(f): v = np.array([f(d) for d in W]); return v[0], v[1:].std()
rows = []
for what, y in [(n, X[p]) for p, n in enumerate(names)] + [(f'{names[0]}: {k} or more', X[0] >= k) for k in (7, 8, 9)]:
    y = y.astype(float); v, c = split(y, W[0]); s, e = shown(lambda d: (lambda v, c: v / (v + c))(*split(y, d))); rows.append([what, y.mean(), y.std(), v ** .5, c ** .5, s, e]); print(what, f'mean {y.mean():.3f} spread {y.std():.2f} deal {v ** .5:.2f} chance {c ** .5:.2f} deal explains {s * 100:.1f} ± {e * 100:.1f}%')
def write(n, h, r): w = csv.writer(open(f'{out}/{n}', 'w'), lineterminator='\n'); w.writerow(h.split(',')); w.writerows([[f'{v:.4f}' if isinstance(v, float) else v for v in a] for a in r])
write('weak-split.csv', 'what,mean,spread,spread between deals,spread by chance,share explained by the deal,error', rows)
def agree(a, b, d): return np.cov(X[a][d].mean(1), X[b][d].mean(1))[0, 1] / (split(X[a], d)[0] * split(X[b], d)[0]) ** .5
rows = []
for a in range(P):
    for b in range(a + 1, P): v, e = shown(lambda d: agree(a, b, d)); rows.append([names[a], names[b], v, e]); print('agree', names[a], '|', names[b], f'{v:.2f} ± {e:.2f}')
write('weak-agree.csv', 'player,other,correlation of deal kindness,error', rows)
# the whole spread, all players together: player + deal + a deal's kindness to one player only + chance
M = X.mean(2); C = np.mean([split(X[p], W[0])[1] for p in range(P)]); g = M.mean(); dp, dd = M.mean(1) - g, M.mean(0) - g; inter = M - g - dp[:, None] - dd[None]; vi = (inter ** 2).sum() / ((N - 1) * (P - 1)); both = max(vi - C / R, 0); deal = dd.var(ddof=1) - vi / P; pl = dp.var(ddof=1) - vi / N; t = pl + deal + both + C
print(f'all together: player {pl / t:.1%} deal {deal / t:.1%} deal for one player only {both / t:.1%} chance {C / t:.1%}')
# what the network that reads the pieces knows of it: its nine chances added up, against each player's average on the deal
def pieces(s):
    z = s + 0x7e4; m = 2 ** 64 - 1; z = (z ^ z >> 30) * 0xbf58476d1ce4e5b9 & m; z = (z ^ z >> 27) * 0x94d049bb133111eb & m; st = (z ^ z >> 31) & 0xffffffff; r = []; u = 0xffffffff
    for _ in range(100): st = st + 0x6D2B79F5 & u; t = (st ^ st >> 15) * (1 | st) & u; t = ((t + ((t ^ t >> 7) * (61 | t) & u)) & u) ^ t; r.append(((t ^ t >> 14) & u) * 7 >> 32)
    return r
deals = [pieces(seed + i) for i in range(N)]; here = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
js = "const f=require('fs'),k=require('./kind.js')(new Uint8Array(f.readFileSync('kind-goals.bin')).buffer);console.log(JSON.stringify(JSON.parse(f.readFileSync(0)).map(k)))"
said = np.array(json.loads(subprocess.run(['node', '-e', js], input=json.dumps(deals), cwd=here + '/browser', capture_output=True, text=True, check=True).stdout)).sum(1); I = np.array([d[:97].count(0) for d in deals]).astype(float); rows = []
for p in range(P):
    f = lambda u: (lambda d: np.corrcoef(u[d], X[p][d].mean(1))[0, 1] * (X[p][d].mean(1).var(ddof=1) / split(X[p], d)[0]) ** .5); a, ae = shown(f(said)); b, be = shown(f(I)); o = np.argsort(said); th = [float(X[p][o[i * N // 5:(i + 1) * N // 5]].mean()) for i in range(5)]
    rows.append([names[p], a, ae, b, be] + th); print('reads', names[p], f'network {a:.2f} ± {ae:.2f}, number of I {b:.2f} ± {be:.2f}; Tetrises by fifths of what it says', *[f'{x:.2f}' for x in th])
write('weak-read.csv', 'player,correlation with what the network says,error,with the number of I pieces,error,unkindest fifth: Tetrises,second,third,fourth,kindest fifth', rows)
