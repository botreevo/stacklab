"""Screen network shapes on fixed boards and labels.
usage: shapes.py labels | shapes.py SHAPE SEED [EPOCHS]
SHAPE is convs/summary/dense, e.g. c3x16,c3x16/r24c16/d64. cKxN: K by K convolution, N channels.
Summaries: rAcB = A numbers per row and B per column (either may be left out), sums = channel sums per row,
bands = sums per five rows, flat = everything."""
import json, re, sys, time
from fitted import *

def planes(b):
    b = torch.from_numpy(b.astype(np.int32)); return ((b[:, :, None] >> torch.arange(9, -1, -1)) & 1).float()

class Shape(nn.Module):
    def __init__(s, spec):
        super().__init__(); convs, s.summary, dense = spec.split('/'); s.convs = nn.ModuleList(); c = 1; s.macs = 0
        for i, t in enumerate(convs.split(',') if convs else []):
            k, n = map(int, t[1:].split('x')); s.convs.append(nn.Conv2d(c, n, k))
            s.macs += 150 * n * (k * k * c if i else (1 if k == 3 else 2)); c = n  # first layer is table lookups
        m = re.fullmatch(r'(?:r(\d+))?(?:c(\d+))?', s.summary); s.row = s.col = None
        if m:
            r, q = (int(x or 0) for x in m.groups()); size = 15 * r + 10 * q
            if r: s.row = nn.Linear(10 * c, r); s.macs += 150 * c * r
            if q: s.col = nn.Linear(15 * c, q); s.macs += 150 * c * q
        else: size = {'sums': 15 * c, 'bands': 3 * c, 'flat': 150 * c}[s.summary]
        s.dense = nn.ModuleList()
        for w in [int(x) for x in re.findall(r'd(\d+)', dense)]: s.dense.append(nn.Linear(size, w)); s.macs += size * w; size = w
        s.out = nn.Linear(size, 1); s.macs += size
    def forward(s, x):
        act = lambda z: F.leaky_relu(z, .05); x = x[:, None]
        for i, c in enumerate(s.convs):
            k = c.kernel_size[0]; e = k - 2  # same size out; walls and floor are solid for the first layer
            x = F.pad(x, (0, 0, 1, 0)); x = F.pad(x, (1, e, 0, e), value=0. if i else 1.); x = act(c(x))
        if s.row or s.col:
            z = []
            if s.row: z.append(act(s.row(x.transpose(1, 2).flatten(2))).flatten(1))
            if s.col: z.append(act(s.col(x.permute(0, 3, 1, 2).flatten(2))).flatten(1))
            x = torch.cat(z, 1)
        elif s.summary == 'flat': x = x.flatten(1)
        else:
            x = .3 * x.sum(3)
            x = x.flatten(1) if s.summary == 'sums' else .3 * x.reshape(len(x), -1, 3, 5).sum(3).flatten(1)
        for d in s.dense: x = act(d(x))
        return s.out(x)[:, 0]
    prepare = staticmethod(planes)
    @torch.no_grad()
    def infer(s, b): return np.concatenate([s(planes(b[i:i + 2048])).numpy() for i in range(0, len(b), 2048)])

if __name__ == '__main__' and sys.argv[1] == 'labels':
    from score import chain
    torch.set_num_threads(4); rng = np.random.default_rng(77); train = np.load(D / 'train.npz'); test = dict(np.load(D / 'test.npz'))
    teachers = [chain(f'position-{s}-all', 3) for s in (1, 2)]
    def T(boards):  # depth 4: one piece of search on the mean of two depth-3 networks
        c = Children(boards); q = c.reward.copy(); q[c.live] += np.mean([predict(t[3], c.child[c.live]) for t in teachers], 0); return c.label(q), c, q
    base = np.concatenate([train['normal'][rng.permutation(50400)[:28000]], train['disrupted'][:14000]])
    y, c, q = T(base); more = c.picks(q, rng, 14000); boards = np.concatenate([base, more])
    z = dict(boards=boards, y2=exact(boards, 2), y4=np.r_[y, T(more)[0]]); del c, q
    for k in ('normal', 'disrupted'):
        test[f'{k}_v4'] = T(test[f'{k}_board'][:1500])[0]; end = test[f'{k}_start'][500]; live = ~test[f'{k}_dead'][:end]
        q = np.zeros(end); q[live] = T(test[f'{k}_child'][:end][live])[0]; test[f'{k}_q4'] = q
    np.savez(D / 'shapes.npz', **z, **test)
elif __name__ == '__main__':
    spec, seed = sys.argv[1], int(sys.argv[2]); epochs = int(sys.argv[3]) if len(sys.argv) > 3 else 20
    torch.set_num_threads(1); z = dict(np.load(D / 'shapes.npz'))
    for n in (2, 4):
        torch.manual_seed(seed); net = Shape(spec); t = time.time()
        loss = fit(net, z['boards'], z[f'y{n}'], epochs, seed); t = time.time() - t
        row = dict(shape=spec, seed=seed, epochs=epochs, n=n, weights=sum(p.numel() for p in net.parameters()), macs=net.macs, train_rmse=loss, seconds=t)
        for k in ('normal', 'disrupted'): row |= {f'{k}_{a}': b for a, b in measure(net, n, z, k).items()}
        print(json.dumps({k: round(v, 4) if isinstance(v, float) else v for k, v in row.items()}, default=float), flush=True)
