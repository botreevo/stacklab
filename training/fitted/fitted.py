"""Fit one network per remaining-piece count, each to a one-piece search over the last.
usage: fitted.py NET SEED [--depth 4] [--mix all|normal|nopick] [--epochs 20]"""
import argparse, copy, json, time
import torch, torch.nn as nn, torch.nn.functional as F
from lib import *
D = here / 'data'; SCALE = 100.

def patches(b):
    b = np.ascontiguousarray(b, np.uint16); p = np.empty((len(b), 200), np.int16); C.patches(ptr(b), ctypes.c_long(len(b)), ptr(p)); return p

class Net(nn.Module):
    """Boards are binary, so a 3x3 convolution is a lookup in a table of 512 patch responses."""
    BITS = ((torch.arange(512)[:, None] >> torch.arange(9)) & 1).float()
    def __init__(s, w): super().__init__(); s.w = w; s.conv = nn.Linear(9, w)
    def table(s): return F.leaky_relu(s.conv(s.BITS), .05)
    def infer(s, boards):
        """Same function in C, for the millions of leaf boards."""
        m = [x.detach().numpy().T.copy() if x.dim() == 2 else x.detach().numpy().copy() for x in s.mats()]
        t = s.table().detach().numpy().copy(); ob = ctypes.c_float(m.pop()[0]); out = np.empty(len(boards), np.float32)
        def run(i):
            b = np.ascontiguousarray(boards[i:i + 20000], np.uint16); o = np.empty(len(b), np.float32)
            s.call(ptr(b), ctypes.c_long(len(b)), *s.dims(), ptr(t), *map(ptr, m), ob, ptr(o)); out[i:i + 20000] = o
        with ThreadPoolExecutor(torch.get_num_threads()) as pool: list(pool.map(run, range(0, len(boards), 20000)))
        return out

class Bands(Net):
    """The current trainer's shape: patch responses summed over four five-row bands."""
    call = C.bands
    def __init__(s, w): super().__init__(w); s.a = nn.Linear(4 * w, w); s.b = nn.Linear(w, 1)
    def dims(s): return [s.w]
    def mats(s): return [s.a.weight, s.a.bias, s.b.weight, s.b.bias]
    def prepare(s, boards):  # how often each patch occurs in each band
        p = patches(boards).astype(np.int64); n = len(p)
        k = (np.arange(n)[:, None] * 4 + np.arange(200) // 50) * 512 + p
        return torch.from_numpy(np.bincount(k.ravel(), minlength=n * 2048).reshape(n, 4, 512).astype(np.uint8))
    def forward(s, x): return s.b(F.leaky_relu(s.a(.1 * (x.float() @ s.table()).flatten(1)), .05))[:, 0]

class Position(Net):
    """The same patches, then one summary per row and one per column, all kept in place."""
    call = C.position
    def __init__(s):
        super().__init__(16); s.row = nn.Linear(160, 24); s.col = nn.Linear(240, 16); s.a = nn.Linear(15 * 24 + 10 * 16, 64); s.b = nn.Linear(64, 1)
    def dims(s): return []
    def mats(s): return [w for l in (s.row, s.col, s.a, s.b) for w in (l.weight, l.bias)]
    def prepare(s, boards): return torch.from_numpy(patches(boards)[:, 50:].astype(np.int32))
    def forward(s, x):
        x = F.embedding(x, s.table()).reshape(len(x), 15, 10, 16)
        x = torch.cat([s.row(x.flatten(2)).flatten(1), s.col(x.transpose(1, 2).flatten(2)).flatten(1)], 1)
        return s.b(F.leaky_relu(s.a(F.leaky_relu(x, .05)), .05))[:, 0]

NETS = {'bands32': lambda: Bands(32), 'bands128': lambda: Bands(128), 'position': Position}

def predict(net, boards): return np.zeros(len(boards), np.float32) if net is None else net.infer(boards) * SCALE

class Children:
    """Expanded once per set of boards; only the leaf values change with depth."""
    def __init__(s, boards):
        s.child, s.reward, s.dead, s.start = expand(boards); s.live = np.flatnonzero(~s.dead)
    def q(s, net):
        v = s.reward.copy()
        if net is not None: v[s.live] += predict(net, s.child[s.live])
        return v
    def label(s, q): return np.maximum.reduceat(q, s.start[:-1]).reshape(-1, 7).mean(1)
    def picks(s, q, rng, count):
        """Boards the search chose, one random piece per parent."""
        g = rng.permutation(len(s.start) - 1)[:count * 2]
        i = np.array([s.start[k] + q[s.start[k]:s.start[k + 1]].argmax() for k in g])
        return s.child[i[~s.dead[i]]][:count]

def fit(net, boards, y, epochs, seed, lr=2e-3, batch=512):
    torch.manual_seed(seed); x = net.prepare(boards); y = torch.from_numpy(np.asarray(y, np.float32) / SCALE)
    opt = torch.optim.Adam(net.parameters(), lr); steps = epochs * (len(x) // batch)
    sched = torch.optim.lr_scheduler.OneCycleLR(opt, lr, total_steps=steps, pct_start=.1)
    for _ in range(epochs):
        p = torch.randperm(len(x)); total = 0
        for i in range(len(x) // batch):
            j = p[i * batch:(i + 1) * batch]; loss = F.mse_loss(net(x[j]), y[j])
            opt.zero_grad(); loss.backward(); opt.step(); sched.step(); total += loss.item()
    return (total / (len(x) // batch)) ** .5 * SCALE

rms = lambda e: float(np.sqrt(np.mean(np.square(e))))
def measure(net, n, test, kind):
    """Against exact values. Regret: exact points lost by taking the network's favourite placement."""
    if f'{kind}_v{n}' not in test: return {}
    v = test[f'{kind}_v{n}']; e = predict(net, test[f'{kind}_board'][:len(v)]) - v
    out = dict(rmse=rms(e), bias=float(e.mean()), r2=1 - np.mean(e**2) / v.var())
    q = test[f'{kind}_q{n}']; start = test[f'{kind}_start']; start = start[start <= len(q)]
    if len(q) and len(start) > 1:
        r = test[f'{kind}_reward'][:len(q)]; live = ~test[f'{kind}_dead'][:len(q)]
        p = np.zeros(len(q)); p[live] = predict(net, test[f'{kind}_child'][:len(q)][live])
        reg, cen = [], []
        for a, b in zip(start[:-1], start[1:]):
            reg.append((r + q)[a:b].max() - (r + q)[a + (r + p)[a:b].argmax()])
            d = (p - q)[a:b][live[a:b]]
            if len(d): cen.append(d - d.mean())
        out |= dict(regret=float(np.mean(reg)), regret_se=float(np.std(reg) / len(reg)**.5), centred=rms(np.concatenate(cen)))
    return out

if __name__ == '__main__':
    a = argparse.ArgumentParser(); a.add_argument('net'); a.add_argument('seed', type=int)
    a.add_argument('--depth', type=int, default=4); a.add_argument('--mix', default='all'); a.add_argument('--epochs', type=int, default=20)
    a.add_argument('--boards', type=int, default=56000); a.add_argument('--data', default='train.npz'); a.add_argument('--threads', type=int, default=4); a.add_argument('--first', type=int, default=1, help='carry on from the saved network of the depth before'); a = a.parse_args()
    torch.set_num_threads(a.threads); rng = np.random.default_rng(a.seed); torch.manual_seed(a.seed)
    train = np.load(D / a.data); test = dict(np.load(D / 'test.npz'))
    for n in (3, 4):
        if (D / f'exact{n}.npz').exists(): test |= dict(np.load(D / f'exact{n}.npz'))
    N = a.boards; share = dict(all=(.5, .25, .25), normal=(1, 0, 0), nopick=(.67, .33, 0))[a.mix]
    pick = lambda k, f: train[k][rng.permutation(len(train[k]))[:int(N * f)]]
    base = np.concatenate([pick('normal', share[0]), pick('disrupted', share[1])]); C0 = Children(base)
    probe = {k: Children(test[f'{k}_board'][:1000]) for k in ('normal', 'disrupted')}
    net, prev = NETS[a.net](), None; t = time.time(); tag = f'{a.net}-{a.seed}-{a.mix}' + (f'-e{a.epochs}' if a.epochs != 20 else '') + ('' if a.data == 'train.npz' else '-' + a.data[:-4])
    print(tag, sum(p.numel() for p in net.parameters()), 'weights', len(C0.child), 'children', flush=True)
    if a.first > 1: net.load_state_dict(torch.load(D / f'{tag}-{a.first - 1}.pt')); prev = copy.deepcopy(net)
    for n in range(a.first, a.depth + 1):
        y = C0.label(C0.q(prev)); loss = fit(net, base, y, a.epochs, a.seed * 100 + n); pre = None
        if share[2]:
            more = C0.picks(C0.q(net), rng, int(N * share[2])); Cp = Children(more); yp = Cp.label(Cp.q(prev))
            e = predict(net, more) - yp; pre = dict(rmse=rms(e), bias=float(e.mean()))
            loss = fit(net, np.concatenate([base, more]), np.r_[y, yp], a.epochs // 2, a.seed * 100 + 50 + n, lr=1e-3)
        for kind in ('normal', 'disrupted'):
            m = measure(net, n, test, kind); v = test.get(f'{kind}_v{n}')
            if v is not None:  # error already in the labels, before this depth's own fit
                k = min(len(v), 1000); e = probe[kind].label(probe[kind].q(prev))[:k] - v[:k]; m |= dict(label_rmse=rms(e), label_bias=float(e.mean()))
            row = dict(run=tag, net=a.net, seed=a.seed, mix=a.mix, epochs=a.epochs, n=n, kind=kind, train_rmse=loss, picked_before=pre, seconds=round(time.time() - t), **m)
            print(json.dumps({k: round(v, 3) if isinstance(v, float) else v for k, v in row.items()}), flush=True)
        torch.save(net.state_dict(), D / f'{tag}-{n}.pt'); prev = copy.deepcopy(net)
