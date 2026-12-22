"""How many points are still to come: a network that gives the whole distribution, fitted to finished 130-line games.

  python3 total.py fit OUT.pt MINUTES FILE...   fit to records from src/total.c
                                                START=NET.pt in the environment carries on from another player's forecast
  python3 total.py judge NET.pt OUT.csv FILE... calibration and sharpness on other games
  python3 total.py export NET.pt OUT.bin         for src/goal.c
  python3 total.py starts NET.pt OUT.bin COUNT FILE... uneven starts for matches

The output is a chance for each of BINS equal bands between no points and the most the lines left could pay
(1,200 for each four lines, rounded up). A second output gives the same forecast as chances of 0, 400, 800, ... points,
a score between two of them split so that its mean is kept: the abandoned rival-input trainer went on from it, and nothing uses it now. The network is the row-and-column shape with a wider last layer.
"""
import csv, math, sys, time
import numpy as np, torch, torch.nn as nn, torch.nn.functional as F

BINS, ATOMS = 64, 100
RECORD = np.dtype([('game', '<u4'), ('rows', '<u2', 20), ('lines', 'u1'), ('damaged', 'u1'), ('topped', 'u1'), ('slips', 'u1'), ('points', '<i4'), ('piece', '<u4')])
BITS = torch.tensor([1 << (9 - j) for j in range(10)], dtype=torch.int32)

def most(lines): return 1200 * ((lines + 3) // 4)
def band(points, lines): return np.minimum(points * BINS // most(lines.astype(np.int64)), BINS - 1)

class Total(nn.Module):
    def __init__(self, outputs=BINS + ATOMS, extra=0):
        super().__init__()
        self.conv = nn.Conv2d(1, 16, (4, 3)); self.row = nn.Conv2d(16, 24, (1, 10)); self.col = nn.Conv2d(16, 16, (18, 1))
        self.dense = nn.Linear(18 * 24 + 10 * 16 + 16 + extra, 64); self.second = nn.Linear(64, 64); self.out = nn.Linear(64, outputs)
    def clock(self, lines):
        x = lines.float()[:, None]; at = torch.linspace(0, math.log(131), 10)
        return torch.cat([torch.exp(-((torch.log1p(x) - at) / .5) ** 2), x / 130, torch.ones_like(x), F.one_hot(lines.long() % 4, 4).float()], 1)
    def hidden(self, rows, lines, extra=None):
        cells = (rows.int()[:, :, None] & BITS > 0).float()
        x = F.pad(cells, (1, 1, 0, 1), value=1.)[:, None]; a = lambda z: F.leaky_relu(z, .05)
        x = a(self.conv(x)); parts = [a(self.row(x)).flatten(1), a(self.col(x)).flatten(1), self.clock(lines)]
        h = a(self.dense(torch.cat(parts + ([extra] if extra is not None else []), 1)))
        return h + a(self.second(h))
    def forward(self, rows, lines, extra=None): return self.out(self.hidden(rows, lines, extra))[:, :BINS]

def load(files): return np.concatenate([np.fromfile(f, RECORD) for f in files])
def batch(d): return torch.from_numpy(d['rows'].astype(np.int32)), torch.from_numpy(d['lines'].astype(np.int64)), torch.from_numpy(band(d['points'], d['lines']).astype(np.int64))

def fit(out, minutes, files):
    torch.manual_seed(1); rng = np.random.default_rng(1); d = load(files)
    held = d['game'] % 50 == 0; check, d = d[held][:200000], d[~held]; print(len(d), 'positions', len(check), 'held out', flush=True)
    net = Total(); first = __import__('os').environ.get('START'); rate = 3e-4 if first else 1e-3
    if first: net.load_state_dict(torch.load(first)); print('start: held out', score(net, check))
    print(sum(p.numel() for p in net.parameters()), 'weights'); opt = torch.optim.Adam(net.parameters(), 1e-3)
    slow = {k: v.clone() for k, v in net.state_dict().items()}; start = time.time(); step = 0; size = 1024; order = rng.permutation(len(d)); at = 0; shown = start; total = 0
    while (gone := (time.time() - start) / 60 / minutes) < 1:
        for g in opt.param_groups: g['lr'] = rate * min(1, (1 - gone) / .5) + 1e-6
        if at + size > len(d): order = rng.permutation(len(d)); at = 0
        take = np.sort(order[at:at + size]); r, l, y = batch(d[take]); at += size
        z = net.out(net.hidden(r, l)); loss = F.cross_entropy(z[:, :BINS], y); at400 = torch.from_numpy(d['points'][take] / 400).float(); low = at400.long().clamp(max=ATOMS - 2)
        logs = F.log_softmax(z[:, BINS:], 1); share = at400 - low; both = loss - ((1 - share) * logs.gather(1, low[:, None])[:, 0] + share * logs.gather(1, low[:, None] + 1)[:, 0]).mean()
        opt.zero_grad(); both.backward(); opt.step(); step += 1; total += loss.item()
        with torch.no_grad():
            for k, v in net.state_dict().items(): slow[k].lerp_(v, min(.002, 1) if step > 500 else .1)
        if step % 200 == 0 and time.time() - shown > 60:
            shown = time.time(); now = {k: v.clone() for k, v in net.state_dict().items()}; net.load_state_dict(slow)
            print(f'{(shown - start) / 60:.1f} min, {step * size / len(d):.2f} passes, loss {total / step:.4f}, held out {score(net, check):.4f}', flush=True)
            net.load_state_dict(now)
    net.load_state_dict(slow); print('final held out', score(net, check)); torch.save(slow, out)

@torch.no_grad()
def chances(net, d): return np.concatenate([F.softmax(net(*batch(d[i:i + 8192])[:2]), 1).numpy() for i in range(0, len(d), 8192)]).astype(np.float64)
def score(net, d): p = chances(net, d); return -np.log(p[np.arange(len(d)), band(d['points'], d['lines'])] + 1e-9).mean()

def holes(rows): # empty cells with something above them
    cells = (rows[:, :, None] >> np.arange(9, -1, -1)) & 1; return ((np.cumsum(cells, 1) > 0) & (cells == 0)).sum((1, 2))
def height(rows): return 20 - np.where((rows > 0).any(1), (rows > 0).argmax(1), 20)
"""Calibration: where each game's real score fell in its forecast, as a fraction of the forecast's chance below it. Those
fractions should be spread evenly. A score inside a band is placed at random in it. Sharpness is the CRPS in points."""
def fractions(p, y, rng): c = np.cumsum(p, 1); below = np.where(y > 0, c[np.arange(len(y)), np.maximum(y - 1, 0)], 0); return below + rng.random(len(y)) * p[np.arange(len(y)), y]
def crps(p, y, lines): c = np.cumsum(p, 1); return ((c - (np.arange(BINS) >= y[:, None])) ** 2).sum(1) * most(lines.astype(np.int64)) / BINS
def spread(v, game): # standard error of a mean, whole games together
    g, i = np.unique(game, return_inverse=True); s = np.bincount(i, v - v.mean()); return math.sqrt((s ** 2).sum()) / len(v)

def judge(path, out, files):
    net = Total(); net.load_state_dict(torch.load(path)); d = load(files); rng = np.random.default_rng(2); y = band(d['points'], d['lines'])
    p = chances(net, d); h, o = height(d['rows']), holes(d['rows']); fresh = d['damaged'] == 0
    # The baseline knows the lines left, and the height to three rows, from the other half of the test games.
    half = d['game'] % 2; key = d['lines'].astype(int) * 8 + np.minimum(h // 3, 7); base = np.zeros_like(p)
    for s in (0, 1):
        t = np.full((131 * 8, BINS), 1e-3); np.add.at(t, (key[half != s], y[half != s]), 1); base[half == s] = (t / t.sum(1, keepdims=True))[key[half == s]]
    u, c, cb = fractions(p, y, rng), crps(p, y, d['lines']), crps(base, y, d['lines'])
    mean = (p * (np.arange(BINS) + .5)).sum(1) * most(d['lines'].astype(np.int64)) / BINS; error = d['points'] - mean
    groups = {'all': fresh | ~fresh, 'from empty': fresh, 'damaged': ~fresh}
    for a, b in ((1, 4), (5, 10), (11, 30), (31, 60), (61, 100), (101, 130)): groups[f'{a}-{b} lines left'] = (d['lines'] >= a) & (d['lines'] <= b)
    for a, b in ((0, 5), (6, 8), (9, 11), (12, 15)): groups[f'height {a}-{b}'] = (h >= a) & (h <= b)
    for a, b in ((0, 0), (1, 3), (4, 9), (10, 200)): groups[f'{a}-{b} holes'] = (o >= a) & (o <= b)
    rows = []
    for name, m in groups.items():
        r = dict(group=name, positions=int(m.sum()), games=len(np.unique(d['game'][m])), topped_pct=round(100 * d['topped'][m].mean(), 1))
        for q in (.05, .1, .25, .5, .75, .9, .95): v = (u[m] < q).astype(float); r[f'below_{round(100 * q)}'] = round(100 * v.mean(), 1); r[f'se_{round(100 * q)}'] = round(100 * spread(v, d['game'][m]), 1)
        r |= dict(mean_error=round(error[m].mean()), mean_error_se=round(spread(error[m], d['game'][m])), crps=round(c[m].mean()), baseline_crps=round(cb[m].mean())); rows.append(r)
        print(f"{name:20} {r['positions']:7} top {r['topped_pct']:5}  10% {r['below_10']:5} ± {r['se_10']}  50% {r['below_50']:5} ± {r['se_50']}  90% {r['below_90']:5} ± {r['se_90']}  mean {r['mean_error']:+5} ± {r['mean_error_se']:3}  crps {r['crps']:5} vs {r['baseline_crps']}")
    with open(out, 'w', newline='') as f: w = csv.DictWriter(f, rows[0], lineterminator='\n'); w.writeheader(); w.writerows(rows)

def starts(path, out, count, files):
    """Uneven starts for goal.c. Two boards from different test games, half of them damaged, with lines left within 10 of each
    other, and a head start that makes the forecast's chance to win for the first an even draw from 5% to 95%. The rule was
    fixed before any match was played, and each start is played from both sides."""
    net = Total(); net.load_state_dict(torch.load(path)); d = load(files); rng = np.random.default_rng(3); d = d[rng.permutation(len(d))]
    by = {}; [by.setdefault(int(l), []).append(i) for i, l in enumerate(d['lines'])]; made = []
    a = d[:count].copy(); b = np.array([d[rng.choice([i for l in range(max(1, int(x['lines']) - 10), min(130, int(x['lines']) + 10) + 1) for i in by.get(l, [])[:40] if d['game'][i] != x['game']])] for x in a], RECORD)
    ways = lambda r: ((np.array([rng.choice(BINS, 2000, p=q / q.sum()) for q in chances(net, r)]) + rng.random((len(r), 2000))) * (most(r['lines'].astype(np.int64)) / BINS)[:, None])
    gap = ways(b) - ways(a); want = .05 + .9 * rng.random(count)
    lead = np.array([np.quantile(g, w) for g, w in zip(gap, want)]) // 20 * 20
    a['points'] = np.maximum(lead, 0); b['points'] = np.maximum(-lead, 0); a['game'] = 3950000000 + np.arange(count)
    pairs = np.empty(2 * count, RECORD); pairs[::2], pairs[1::2] = a, b; pairs.tofile(out)
    print(f"{count} starts, lines left {np.percentile(a['lines'], [10, 50, 90])}, head start {np.percentile(abs(lead), [10, 50, 90])}")

def export(path, out):
    """Weights in the order of spatial.h's Net, without its two outputs, then the last layer's weights and biases, bands before atoms, for src/goal.c.
    There a window's bits run right to left, so filters and positions are mirrored."""
    w = {k: v.numpy() for k, v in torch.load(path).items()}; f = open(out, 'wb'); put = lambda *a: [x.astype('<f4').tofile(f) for x in a]
    put(np.concatenate([w['conv.weight'][:, 0, r, 2 - t][None] for r in range(4) for t in range(3)]), w['conv.bias'])
    put(np.concatenate([w['row.weight'][:, :, 0, 9 - x].T for x in range(10)]), w['row.bias'], np.concatenate([w['col.weight'][:, :, y, 0].T for y in range(18)]), w['col.bias'])
    d = w['dense.weight'].T; rows = d[:432].reshape(24, 18, 64).transpose(1, 0, 2); cols = d[432:592].reshape(16, 10, 64)[:, ::-1].transpose(1, 0, 2)
    put(np.ascontiguousarray(rows), np.ascontiguousarray(cols), d[592:608], w['second.weight'].T, w['second.bias'], w['dense.bias'], w['out.weight'].T, w['out.bias'])

if __name__ == '__main__':
    torch.set_num_threads(int(__import__('os').environ.get('THREADS', 2)))
    {'fit': lambda a: fit(a[0], float(a[1]), a[2:]), 'judge': lambda a: judge(a[0], a[1], a[2:]), 'export': lambda a: export(*a), 'starts': lambda a: starts(a[0], a[1], int(a[2]), a[3:])}[sys.argv[1]](sys.argv[2:])
