"""Live chances of each final count in the 100-piece game with a known last I: fits, settings and scores. See PLAN.md, "The chance of each
final count, shown live". Games come from tools/levelgames.sh.
usage: python3 tools/level.py DIR fit | score [OUT.csv]"""
import csv, os, subprocess, sys
from statistics import NormalDist
import numpy as np
D = sys.argv[1]; HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); MODEL = HERE + '/models/taught/five-pair-1-24000-avg3000.bin'; TOOL = D + '/l-taught'
SEEN = np.dtype([('rows', '<u2', 20), ('left', 'u1'), ('made', 'u1'), ('final', 'u1'), ('topped', 'u1'), ('slip', '<f4'), ('game', '<u4')])
PLAYERS = {'A': '13,342 weights', 'B': '1,003 weights', 'C': '1,003 weights, slips 10%', 'D': '1,003 weights, slips 20%', 'E': '13,342 weights, slips 5%', 'F': '13,342 weights, slips 30%', 'G': 'strong, 10% land anywhere', 'H': 'strong, slips 2% or 30% by the game', 'W': 'strong, slips 10%'}
STRETCH = [('start', 100, 100), ('90-70', 70, 90), ('60-40', 40, 60), ('30-10', 10, 30), ('5-2', 2, 5)]
N = NormalDist()
def boards(name): return np.fromfile(f'{D}/g/{name}.bin', SEEN)
def counts(name): return np.loadtxt(f'{D}/g/{name}.csv', delimiter=',')[:, [2, 3, 4, 5]] # slip, tetrises, pieces, topped
def run(*a): return subprocess.run([TOOL, *map(str, a)], check=True, capture_output=True, text=True).stdout
def slipT(s): return np.sqrt(2 * np.asarray(s))
def levelMap(net, seeds): # average count against slips, for one network, smoothed
    c = np.concatenate([counts(f'any-{net}-{s}') for s in seeds]); t = slipT(c[:, 0]); return np.polynomial.Polynomial.fit(t, c[:, 1], 6)
def fits():
    jobs = []; os.makedirs(D + '/n', exist_ok=True)
    mix = {'taught': range(101, 109), '4178': range(201, 209), '238': range(301, 309)}
    for net, seeds in mix.items():
        m = levelMap(net, seeds)
        for s in seeds:
            b = boards(f'any-{net}-{s}'); slip = b['slip'].copy()
            if net == 'taught': b['slip'] = slipT(slip); b.tofile(f'{D}/n/slips-{s}.bin')
            b['slip'] = np.clip(m(slipT(slip)), 0, 8) / 8; b.tofile(f'{D}/n/level-{s}.bin')
    jobs.append(('slips', 6, [f'{D}/n/slips-{s}.bin' for s in mix['taught']])); jobs.append(('level', 6, [f'{D}/n/level-{s}.bin' for v in mix.values() for s in v]))
    for p in PLAYERS:
        for s in (401, 402): b = boards(f'own{p}-{s}'); b['slip'] = 0; b.tofile(f'{D}/n/own{p}-{s}.bin')
        jobs.append(('own' + p, 8, [f'{D}/n/own{p}-{s}.bin' for s in (401, 402)]))
    text = '\n'.join(f'{TOOL} fit {MODEL} 1 {e} {D}/n/{n}.net {" ".join(f)} 2> {D}/n/{n}.log' for n, e, f in jobs)
    subprocess.run(['xargs', '-P4', '-d', '\n', '-n1', 'sh', '-c', 'eval "$0"'], input=text, text=True, check=True)
    for n, _, _ in jobs: print(n, open(f'{D}/n/{n}.log').read().strip().split('\n')[-1])
def table(net): return np.array([[float(v) for v in l.split(',')] for l in run('table', MODEL, f'{D}/n/{net}.net').strip().split('\n')])
def luckWeights(start, z): # as src/forecast.h, on the start's chances of each count
    p = np.maximum(start, 1e-9); p = p / p.sum(); w = np.zeros(11); below = 0.
    for k in range(11):
        a = N.inv_cdf(min(max(below, 1e-15), 1 - 1e-15)) if k else -40; below += p[k]; b = N.inv_cdf(min(max(below, 1e-15), 1 - 1e-15)) if k < 10 else 40; w[k] = max(N.cdf(b - z) - N.cdf(a - z), 0) / p[k]
    return w
def judge(net, data, t):
    f = f'{D}/n/judge-{os.getpid()}'; data.tofile(f + '.bin'); run('judge', MODEL, f'{D}/n/{net}.net', f + '.bin', t, f + '.out'); p = np.fromfile(f + '.out', '<f4').reshape(-1, 11).astype(float); os.remove(f + '.bin'); os.remove(f + '.out'); return p
ZS = np.arange(-5, 2.01, .1)
def tilts(start): return np.array([luckWeights(start, z) for z in ZS])
class Settings: # every way's chance of each count at the start, over its settings
    def __init__(self):
        self.slips, self.level = table('slips'), table('level'); self.w = {i: tilts(self.slips[i]) for i in range(0, 201, 4)}
        self.start = {'luck': self.norm(self.slips[0] * self.w[0]), 'slips': self.slips, 'level': self.level, 'slips and luck': np.concatenate([self.norm(self.slips[i] * self.w[i]) for i in self.w])}
        self.prior = {}
    @staticmethod
    def norm(p): return p / p.sum(-1, keepdims=True)
    def best(self, way, h): return int(np.argmax(np.log(self.start[way] + 1e-9) @ h)) # h: how many games ended on each count
    def name(self, way, i): return {'luck': lambda: f'z {ZS[i]:+.1f}', 'slips': lambda: f'slips {100 * (i / 200) ** 2 / 2:.1f}%', 'level': lambda: f'level {8 * i / 200:.2f}', 'slips and luck': lambda: f'slips {100 * (list(self.w)[i // len(ZS)] / 200) ** 2 / 2:.1f}%, z {ZS[i % len(ZS)]:+.1f}'}[way]()
    def forecast(self, way, i, data):
        if way in ('slips', 'level'): return judge(way, data, i / 200)
        k = 0 if way == 'luck' else list(self.w)[i // len(ZS)]; return self.norm(judge('slips', data, k / 200) * self.w[k][i % len(ZS)] + 1e-12 * (np.arange(11) >= data['made'][:, None]))
def possible(b): return np.minimum(10, b['made'] + (np.unpackbits(b['rows'].copy().view('u1').reshape(len(b), -1), axis=1).sum(1) + 4 * b['left'].astype(int)) // 40)
def gap(f, o): # how far from what happened, bins of a tenth
    if not len(f): return np.nan
    b = np.minimum((f * 10).astype(int), 9); return 100 * np.abs(np.bincount(b, f - o, 10)).sum() / len(f)
def events(p, b, top): # forecasts and outcomes of 'at least n' where that isn't settled
    at = np.cumsum(p[:, ::-1], 1)[:, ::-1]; n = np.arange(11); live = (n > b['made'][:, None]) & (n <= top[:, None]); return at[live], (b['final'][:, None] >= n)[live].astype(float), np.nonzero(live)[0]
def loss(p, b): return -np.log(np.maximum(p[np.arange(len(b)), b['final']], 1e-9))
def score(out):
    S = Settings(); rows = []; rng = np.random.default_rng(1)
    for p, title in PLAYERS.items():
        b = boards(f'test{p}-7001'); past = counts(f'set{p}-7101')[:, 1].astype(int); h = np.bincount(past, minlength=11); top = possible(b)
        assert (b['final'] <= top).all()
        n = np.arange(11); usual = (h + .1) * ((n >= b['made'][:, None]) & (n <= top[:, None])); usual = usual / usual.sum(1, keepdims=True)
        best = rng.choice(past, (b['game'].max() + 1, 30)).max(1)[b['game']]
        F = {'usual counts': ('', usual), 'own': ('', judge('own' + p, b, 0))}
        for way in ('luck', 'slips', 'slips and luck', 'level'): i = S.best(way, h); F[way] = (S.name(way, i), S.forecast(way, i, b))
        base, own = loss(usual, b), loss(F['own'][1], b); mid = b['left'] < 100
        for way, (setting, f) in F.items():
            e, o, at = events(f, b, top); L = b['left'][at]; ls = loss(f, b); r = dict(player=title, average=f'{past.mean():.2f}', topped=f"{b['topped'][b['left'] == 100].mean():.2f}", forecast=way, setting=setting)
            for name, lo, hi in STRETCH: r['gap ' + name] = f'{gap(e[(L >= lo) & (L <= hi)], o[(L >= lo) & (L <= hi)]):.1f}'
            r['worst gap'] = f"{max(float(r['gap ' + s[0]]) for s in STRETCH):.1f}"
            for word, k in (('match', best), ('beat', best + 1)):
                live = (k > b['made']) & (k <= top) & mid; q = (f * (n >= k[:, None])).sum(1); r['gap ' + word] = f"{gap(q[live], (b['final'] >= k)[live].astype(float)):.1f}"
            r['log loss'] = f'{ls[mid].mean():.4f}'; r['share of the way to own %'] = f'{100 * (base - ls)[mid].mean() / (base - own)[mid].mean():.0f}'; rows.append(r); print(*r.values(), sep=' | ', flush=True)
    if out: w = csv.DictWriter(open(out, 'w', newline=''), list(rows[0]), lineterminator='\n'); w.writeheader(); w.writerows(rows)
    else: print(*rows[0])
if __name__ == '__main__': fits() if sys.argv[2] == 'fit' else score(sys.argv[3] if len(sys.argv) > 3 else None)
