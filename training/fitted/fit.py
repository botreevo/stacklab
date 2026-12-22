"""Fit row-and-column networks to a frozen set of landings with PyTorch, on a CPU or a GPU.
usage: fit.py SET OUT.bin [--shape 16/24/16/64] [--steps 20000] [--decisions 64] [--seed 1] [--device cuda] [--init NET.bin] [--ordered]
SET is what distil_zen's DUMP=file writes. OUT.bin plays in race and eval, built with the same WIDTH, ROWF, COLF and HID.
The loss, the schedule and Adam are distil_zen's, without its random skipping of poor landings (its KEEP=1)."""
import argparse, math, time
import numpy as np, torch, torch.nn.functional as F
CAP, LEAK = 340, .05
LANDING = np.dtype([('cells', 'u1', 25), ('flags', 'u1'), ('points', '<i2'), ('left', '<u2'), ('value', '<f4')])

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
    """The whole set on the device. A batch is some decisions, with all their landings."""
    def __init__(s, path, device):
        z = np.memmap(path, LANDING, 'r'); first = np.flatnonzero(z['flags'] & 1); t = lambda x: torch.from_numpy(np.ascontiguousarray(x)).to(device)
        s.cells = t(z['cells']); s.alive = t((z['flags'] >> 1 & 1).astype(bool)); s.points = t(z['points'].astype('f4') * .001); s.left = t(z['left'].astype('i2')); s.value = t(z['value'])
        s.first = t(first); s.size = t(np.diff(np.r_[first, len(z)])); s.device = device
    def batch(s, d):
        n = s.size[d]; end = n.cumsum(0); which = torch.repeat_interleave(torch.arange(len(d), device=s.device), n)
        i = s.first[d][which] + torch.arange(int(end[-1]), device=s.device) - (end - n)[which]
        c = (s.cells[i][:, :, None] >> torch.arange(8, device=s.device) & 1).flatten(1).reshape(-1, 20, 10).int()
        return (c << torch.arange(10, device=s.device)).sum(2), s.left[i].long(), s.points[i], s.value[i], s.alive[i], which

def loss(net, batch, decisions):
    """Errors in the differences between a decision's landings, most of all near the best, and a tenth as much in their level.
    Also the points lost a decision by playing the network's choice."""
    rows, left, points, y, alive, which = batch; total = lambda x: torch.zeros(decisions, device=x.device).index_add(0, which, x)
    most = lambda x: torch.full((decisions,), -torch.inf, device=x.device).scatter_reduce(0, which, x, 'amax')
    e = (net(rows, left) - y) * alive; best = most(points + y); w = (.05 + torch.exp((points + y - best[which]) / .3)) * alive
    w = w / total(w).clamp(min=1e-20)[which]; mean = total(w * e)
    with torch.no_grad(): u = points + y + e; lost = best - most(torch.where(u == most(u)[which], points + y, -torch.inf))
    return .5 * (total(w * (e - mean[which])**2) + .1 * mean**2).sum() / decisions, 1000 * lost.mean()

class Adam:
    """The trainer's: no correction for the early steps."""
    def __init__(s, net): s.p = [p for k, p in net.named_parameters() if k != 'win']; s.m, s.v = ([torch.zeros_like(p) for p in s.p] for _ in 'mv')
    def step(s, rate):
        g = [p.grad for p in s.p]
        with torch.no_grad():
            torch._foreach_mul_(s.m, .9); torch._foreach_add_(s.m, g, alpha=.1); torch._foreach_mul_(s.v, .999); torch._foreach_addcmul_(s.v, g, g, .001)
            q = torch._foreach_sqrt(s.v); torch._foreach_add_(q, 1e-6); torch._foreach_addcdiv_(s.p, s.m, q, -rate)

if __name__ == '__main__':
    p = argparse.ArgumentParser(); p.add_argument('set'); p.add_argument('out'); p.add_argument('--shape', default='16/24/16/64'); p.add_argument('--steps', type=int, default=20000)
    p.add_argument('--decisions', type=int, default=64); p.add_argument('--seed', type=int, default=1); p.add_argument('--device', default='cuda' if torch.cuda.is_available() else 'cpu')
    p.add_argument('--init'); p.add_argument('--rate', type=float, default=.002); p.add_argument('--ordered', action='store_true', help='take decisions as stored, to compare with distil_zen'); a = p.parse_args()
    net = Net(*map(int, a.shape.split('/'))); net.load(a.init) if a.init else net.start(a.seed); net.to(a.device); data = Set(a.set, a.device); opt = Adam(net); N = len(data.first)
    g = torch.Generator().manual_seed(a.seed); order = torch.empty(0, dtype=torch.long); t = time.time(); seen = 0; kept = []
    for step in range(1, a.steps + 1):
        while len(order) < a.decisions: order = torch.cat([order, torch.arange(N) if a.ordered else torch.randperm(N, generator=g)])
        d, order = order[:a.decisions].to(a.device), order[a.decisions:]; b = data.batch(d); l, lost = loss(net, b, len(d)); net.zero_grad(); l.backward()
        opt.step(a.rate * min(step / 500, 1) * (.02 + .98 * .5 * (1 + math.cos(math.pi * step / a.steps)))); seen += len(b[0]); kept.append(lost)
        if step % max(1, a.steps // 10) == 0: print(f'step {step} {time.time() - t:.0f}s regret {float(torch.stack(kept).mean()):.2f}, {seen / (time.time() - t):,.0f} landings a second', flush=True); kept = []
    net.save(a.out)
