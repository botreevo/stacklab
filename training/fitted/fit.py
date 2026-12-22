"""Fit row-and-column networks to a frozen set of decisions with PyTorch, on a CPU or a GPU.
usage: fit.py SET OUTDIR [NET ...] [--held HELD] [--steps 20000] [--decisions 64] [--device cuda] [--compile]
A NET is filters/row/column/hidden[:seed[:rate]], such as 40/56/32/160:1:.002. All of them learn from the same batches.
SET is a file of decisions, described in frozen_read.c, or a directory of .tsf files to use together. OUTDIR gets NET.bin for each, which race and eval play when built with
the same WIDTH, ROWF, COLF and HID, and log.jsonl. Run the same command again to carry on after an interruption.
The loss, the schedule and Adam are distil_zen's, without its random skipping of poor landings (its KEEP=1)."""
import argparse, ctypes, json, math, os, queue, subprocess, threading, time
from pathlib import Path
import numpy as np, torch, torch.nn.functional as F
CAP, LEAK = 340, .05; here = Path(__file__).resolve().parent

class Net(torch.nn.Module):
    """src/spatial.h with DEEP=0. Matrices are inputs by outputs, with a layer's biases as the last row."""
    def __init__(s, H, R, C, D):
        super().__init__(); s.H, s.R, s.C, s.D = H, R, C, D
        s.sizes = dict(kernel=(13, H), rows=(10 * H + 1, R), cols=(18 * H + 1, C), dense=(18 * R + 10 * C + 16, D), residual=(D + 1, D), out=(D + 1,), win=(D + 1,))
        for k, z in s.sizes.items(): setattr(s, k, torch.nn.Parameter(torch.zeros(z)))
        s.register_buffer('bits', ((torch.arange(4096)[:, None] >> torch.arange(12)) & 1).float())
        n = torch.arange(CAP + 1, dtype=torch.float64); d = torch.arange(14) - 13 * torch.log1p(n)[:, None] / math.log1p(CAP)
        s.register_buffer('clock', torch.cat([torch.exp(-.5 * d * d), n[:, None] / CAP, torch.ones(CAP + 1, 1)], 1).float())
    def start(s, seed):
        """As initNet, then hidden unit 0 begins as pieces left, so that the level needn't be learned."""
        g = torch.Generator().manual_seed(seed)
        with torch.no_grad():
            for k in ('kernel', 'rows', 'cols', 'dense', 'residual'):
                w = getattr(s, k); w[:-1] = math.sqrt(6 / (len(w) - 1)) * (torch.rand(len(w) - 1, w.shape[1], generator=g) - .5)
            s.out[:-1] = .1 * (torch.rand(s.D, generator=g) - .5)
            s.dense[:, 0] = 0; s.residual[:, 0] = 0; s.residual[0] = 0; s.dense[-2, 0] = 5; s.out[0] = 5.5
    def load(s, path):
        x = torch.from_numpy(np.fromfile(path, '<f4')); at = 0; assert len(x) == sum(math.prod(z) for z in s.sizes.values()), 'another shape'
        with torch.no_grad():
            for k, z in s.sizes.items(): n = math.prod(z); getattr(s, k).copy_(x[at:at + n].reshape(z)); at += n
    def save(s, path): torch.cat([getattr(s, k).detach().cpu().flatten() for k in s.sizes]).numpy().astype('<f4').tofile(path)
    def forward(s, rows, left):
        """rows: boards by 20 rows of 10 bits. Values in thousands of points."""
        f = lambda x: F.leaky_relu(x, LEAK)
        r = torch.cat([rows << 1 | 2049, torch.full_like(rows[:, :1], 4095)], 1)
        r = r[:, :, None] >> torch.arange(10, device=r.device) & 7
        w = r[:, 0:18] | r[:, 1:19] << 3 | r[:, 2:20] << 6 | r[:, 3:21] << 9
        x = F.embedding(w, f(s.bits @ s.kernel[:-1] + s.kernel[-1]))  # a filter sees 12 cells, so its outputs are a table
        a = f(x.flatten(2) @ s.rows[:-1] + s.rows[-1]); b = f(x.transpose(1, 2).flatten(2) @ s.cols[:-1] + s.cols[-1])
        h = f(torch.cat([a.flatten(1), b.flatten(1), s.clock[left]], 1) @ s.dense)
        return (h + f(h @ s.residual[:-1] + s.residual[-1])) @ s.out[:-1] + s.out[-1]

class Set:
    """A file of decisions, read from memory. Landings are rebuilt for each batch by frozen_read.c."""
    def __init__(s, path):
        so = here / 'frozen_read.so'
        if not so.exists() or so.stat().st_mtime < (here / 'frozen_read.c').stat().st_mtime:
            subprocess.run(['gcc', '-std=gnu11', '-O3', '-march=native', '-shared', '-fPIC', '-w', here / 'frozen_read.c', '-lm', '-o', so], check=True)
        s.c = ctypes.CDLL(str(so)); s.c.start(); s.c.scan.restype = s.c.landings.restype = ctypes.c_long
        parts = [np.fromfile(q, np.uint8) for q in (sorted(Path(path).glob('*.tsf')) if Path(path).is_dir() else [path])]; assert parts, 'no .tsf files there'
        assert len(parts) == 1 or len({x[:8].tobytes() for x in parts}) == 1 and parts[0][:4].tobytes() == b'TSF1', 'files of different kinds'
        s.file = np.concatenate([parts[0]] + [x[16:] for x in parts[1:]]); size = ctypes.c_long(len(s.file)); n = s.c.scan(s.p(s.file), size, None); assert n > 0, 'the file ends inside a decision'
        s.at = np.empty(n, np.int64); s.c.scan(s.p(s.file), size, s.p(s.at)); s.n = n
    p = staticmethod(lambda a: a.ctypes.data_as(ctypes.c_void_p))
    def cells(s, d, part=100000):
        """Filled cells before each decision."""
        return np.concatenate([np.unpackbits(s.file[s.at[d[i:i + part], None] + np.arange(40)], axis=1).sum(1, dtype=np.int32) for i in range(0, len(d), part)])
    def batch(s, d):
        at = s.at[d]; most = int(s.file[at + 43].sum()); z = dict(rows=np.empty((most, 20), np.uint16), left=np.empty(most, np.int16), points=np.empty(most, np.float32),
            value=np.empty(most, np.float32), alive=np.empty(most, np.uint8), which=np.empty(most, np.int32), depth=np.empty(most, np.uint8), game=np.empty(len(d), np.uint32))
        k = s.c.landings(s.p(s.file), s.p(at), ctypes.c_long(len(d)), *map(s.p, z.values())); assert k == most, f'decision {d[-1 - k] if k < 0 else k}: other landings than this board.h finds'
        return z

def send(z, device):
    f = lambda k, t: (torch.from_numpy(z[k]).pin_memory().to(device, non_blocking=True) if device != 'cpu' else torch.from_numpy(z[k])).to(t)
    return f('rows', torch.int32), f('left', torch.long), f('points', torch.float32), f('value', torch.float32), f('alive', torch.bool), f('which', torch.long)

def picks(n, size, seed, ordered, first, easy=0, cells=None):
    """Batch after batch of decisions, from batch number first. Every pass takes all of them in a new order.
    With easy, the decisions of that many first batches are taken emptiest board first."""
    assert easy * size <= n, '--easy needs more decisions than the set has'
    kept = {}
    def order(k):
        if k not in kept:
            kept.clear(); kept[k] = np.arange(n) if ordered else np.random.default_rng([seed, k]).permutation(n)
            if easy and k == 0: e = kept[k][:easy * size].copy(); kept[k][:easy * size] = e[np.argsort(cells(e), kind='stable')]
        return kept[k]
    at = first * size
    while True:
        out = []; want = size
        while want: k, i = divmod(at, n); part = order(k)[i:i + want]; out.append(part); at += len(part); want -= len(part)
        yield np.concatenate(out)

def ahead(data, order, threads=2, depth=8):
    """The batches in order, prepared by a few threads while the card works."""
    jobs, ready = queue.Queue(depth), queue.Queue(depth); order = iter(order)
    def work():
        while True: d, box = jobs.get(); box.put(guard(lambda: data.batch(d)))
    def guard(f):
        try: return f()
        except BaseException as e: return e
    def feed():
        for d in order: box = queue.Queue(1); jobs.put((d, box)); ready.put(box)
    for t in [feed] + [work] * threads: threading.Thread(target=t, daemon=True).start()
    while True:
        z = ready.get().get()
        if isinstance(z, BaseException): raise z
        yield z

def judge(nets, held, device, size=1024):
    """Points lost a decision on held-out ones, with a standard error across games."""
    lost = [[] for _ in nets]; game = []
    with torch.no_grad():
        for i in range(0, held.n, size):
            d = np.arange(i, min(held.n, i + size)); z = held.batch(d); b = send(z, device); game.append(z['game'])
            for x, net in zip(lost, nets): x.append(loss(net, b, len(d))[1].cpu())
    _, g = np.unique(np.concatenate(game), return_inverse=True); count = np.bincount(g); out = []
    for x in lost:
        x = torch.cat(x).double().numpy(); m = x.mean(); r = np.bincount(g, x) - m * count; out.append((round(float(m), 3), round(float((r**2).sum()**.5 / len(x)), 3)))
    return out

def loss(net, batch, decisions):
    """Errors in the differences between a decision's landings, most of all near the best, and a tenth as much in their level.
    Also the points lost in each decision by playing the network's choice."""
    rows, left, points, y, alive, which = batch; total = lambda x: torch.zeros(decisions, device=x.device).index_add(0, which, x)
    most = lambda x: torch.full((decisions,), -torch.inf, device=x.device).scatter_reduce(0, which, x, 'amax')
    e = (net(rows, left) - y) * alive; best = most(points + y); w = (.05 + torch.exp((points + y - best[which]) / .3)) * alive
    w = w / total(w).clamp(min=1e-20)[which]; mean = total(w * e)
    with torch.no_grad(): u = points + y + e; lost = best - most(torch.where(u == most(u)[which], points + y, -torch.inf))
    return .5 * (total(w * (e - mean[which])**2) + .1 * mean**2).sum() / decisions, 1000 * lost.nan_to_num()  # nan: no landings

class Adam:
    """The trainer's: no correction for the early steps."""
    def __init__(s, net): s.p = [p for k, p in net.named_parameters() if k != 'win']; s.m, s.v = ([torch.zeros_like(p) for p in s.p] for _ in 'mv')
    def step(s, rate):
        g = [p.grad for p in s.p]
        with torch.no_grad():
            torch._foreach_mul_(s.m, .9); torch._foreach_add_(s.m, g, alpha=.1); torch._foreach_mul_(s.v, .999); torch._foreach_addcmul_(s.v, g, g, .001)
            q = torch._foreach_sqrt(s.v); torch._foreach_add_(q, 1e-6); torch._foreach_addcdiv_(s.p, s.m, q, -rate)

if __name__ == '__main__':
    p = argparse.ArgumentParser(); p.add_argument('set'); p.add_argument('out'); p.add_argument('nets', nargs='*', default=['16/24/16/64:1']); p.add_argument('--held')
    p.add_argument('--steps', type=int, default=20000); p.add_argument('--decisions', type=int, default=64); p.add_argument('--seed', type=int, default=1, help='of the order of the decisions')
    p.add_argument('--device', default='cuda' if torch.cuda.is_available() else 'cpu'); p.add_argument('--compile', action='store_true'); p.add_argument('--every', type=float, default=300, help='seconds between saves')
    p.add_argument('--ramp', type=int, default=500, help='steps for the learning rate to rise'); p.add_argument('--easy', type=int, help='take the decisions of this many first steps emptiest board first: a tenth of the steps unless given, or none with --init or --ordered')
    p.add_argument('--init', help='start every network from these weights'); p.add_argument('--ordered', action='store_true', help='take decisions as stored, to compare with distil_zen'); a = p.parse_args()
    out = Path(a.out); out.mkdir(parents=True, exist_ok=True); data = Set(a.set); held = Set(a.held) if a.held else None
    if a.easy is None: a.easy = 0 if a.init or a.ordered else min(a.steps // 10, data.n // a.decisions)
    nets = []; opts = []; rates = []; names = []
    for name in a.nets:
        shape, seed, rate = (name.split(':') + ['1', '.002'][name.count(':'):])
        net = Net(*map(int, shape.split('/'))); net.load(a.init) if a.init else net.start(int(seed)); nets.append(net.to(a.device)); opts.append(Adam(net)); rates.append(float(rate)); names.append(name.replace('/', '-').replace(':', '_'))
    assert len(set(names)) == len(names), 'the same network twice'
    same = dict(nets=a.nets, steps=a.steps, decisions=a.decisions, seed=a.seed, count=data.n, ramp=a.ramp, easy=a.easy); done = 0; state = out / 'state.pt'
    if state.exists():
        z = torch.load(state, map_location=a.device); assert z['same'] == same, 'OUTDIR holds a different run'; done = z['done']
        for net, opt, x in zip(nets, opts, z['nets']):
            net.load_state_dict(x['net']); opt.m, opt.v = x['m'], x['v']
    def save():
        torch.save(dict(same=same, done=done, nets=[dict(net=n.state_dict(), m=o.m, v=o.v) for n, o in zip(nets, opts)]), out / 'state.tmp'); os.replace(out / 'state.tmp', state)
    run = [torch.compile(n) if a.compile else n for n in nets]; print(f'{data.n:,} decisions, {a.steps * a.decisions / data.n:.1f} passes, from step {done}', flush=True)
    start = saved = time.time(); seen = 0; kept = [[] for _ in nets]; source = ahead(data, picks(data.n, a.decisions, a.seed, a.ordered, done, a.easy, data.cells))
    while done < a.steps:
        z = next(source); b = send(z, a.device); done += 1; seen += len(z['left'])
        for net, f, opt, rate, k in zip(nets, run, opts, rates, kept):
            l, lost = loss(f, b, a.decisions); net.zero_grad(); l.backward(); k.append(lost.mean())
            opt.step(rate * min(done / a.ramp, 1) * (.02 + .98 * .5 * (1 + math.cos(math.pi * done / a.steps))))
        if done % max(1, a.steps // 20) == 0 or done == a.steps:
            line = dict(step=done, seconds=round(time.time() - start), landings_a_second=round(seen / (time.time() - start)), lost={n: round(float(torch.stack(k).mean()), 3) for n, k in zip(names, kept)})
            if held: line['held_out'] = dict(zip(names, judge(run, held, a.device)))
            print(json.dumps(line), flush=True); (out / 'log.jsonl').open('a').write(json.dumps(line) + '\n'); kept = [[] for _ in nets]
        if time.time() - saved > a.every or done == a.steps: save(); saved = time.time()
    for n, net in zip(names, nets): net.save(out / f'{n}.bin')
