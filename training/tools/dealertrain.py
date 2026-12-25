"""Fits a trained dealer (src/dealer.h) to games it or another dealer has dealt.
  python tools/dealertrain.py RECORDS OUT.bin [START.bin]      RECORDS from src/dealer.c games, or several with commas. env: PASSES (12), WIDE (32), RATE (.002), TRACE (.95), WHOLE (0), SEED
A board's target is what its seven pieces lead to, weighted by the odds this dealer would give them, less the price of its push: exact, as the player is fixed. To that is added TRACE of how far the game really played
went beyond what was said of its next board, and so on to the end of the game, each step weighted for a piece the present dealer would deal less often than the one that dealt it. Targets are set anew before every pass.
In the first WHOLE passes the odds are those the games were dealt with and nothing is weighted, which says what a board was worth under that dealer, whatever the network thinks yet."""
import os, sys, time, numpy as np, torch
E = os.environ.get
torch.manual_seed(int(E("SEED", 1))); H, X = 128, 17
D = np.dtype([("s", "<f4"), ("game", "<i4"), ("turn", "<i2"), ("dealt", "u1"), ("last", "u1"), ("lines", "u1", 8), ("gain", "i1", 8), ("p", "<f4", 7), ("f", "<f2", (8, H))])
d = [np.memmap(f, D, "r") for f in sys.argv[1].split(",")]; col = lambda k: np.concatenate([x[k] for x in d])
s = torch.tensor(col("s")); dealt = torch.tensor(col("dealt").astype(np.int64)); last = torch.tensor(col("last") > 0); lines = torch.tensor(col("lines").astype(np.float32)); gain = torch.tensor(col("gain").astype(np.float32))[:, 1:]
odds = torch.tensor(col("p")); f = torch.from_numpy(col("f")); n = len(s); games = col("game"); held = torch.tensor(games % 10 == 0)
def extras(l, s):
    t = torch.asinh(s / .3); d = (t[..., None] - (torch.arange(8.) - 3.5) * 1.2) / 1.2
    return torch.cat([torch.stack([l / 130, (l / 130).sqrt(), (l / 12).clamp(max=1), (l > 0).float()] + [(l % 4 == k).float() for k in range(4)] + [t / 4], -1), torch.exp(-d * d / 2)], -1)
def solve(w, s, steps=200):  # dealer.h's odds, for many deals at once
    x = torch.zeros_like(w); step = torch.ones(len(w), 1); k = 7 * s[:, None]
    def value(x): p = x.softmax(1); return p, (k * p * w).sum(1, True) - (x * x).sum(1, True) / 2
    p, g = value(x)
    for _ in range(steps):
        far = k * p * (w - (p * w).sum(1, True)) - x
        if (far.abs().amax(1) < 1e-4).all(): break
        y = x + step * far; q, h = value(y); ok = h >= g
        x, p, g = torch.where(ok, y, x), torch.where(ok, q, p), torch.where(ok, h, g); step = torch.where(ok, (step * 1.5).clamp(max=1), step / 2)
    return p, (x * x).mean(1)
def given(p): x = p.clamp(min=1e-30).log(); x = x - x.mean(1, True); return p, (x * x).mean(1)
W = int(E("WIDE", 32)); net = torch.nn.Sequential(torch.nn.Linear(H + X, W), torch.nn.SiLU(), torch.nn.Linear(W, 1))
sample = torch.randperm(n)[:50000]; mean, sd = f[sample, 0].float().mean(0), f[sample, 0].float().std(0) + .01
if len(sys.argv) > 3:
    a = np.fromfile(sys.argv[3], "<f4", offset=4); assert np.fromfile(sys.argv[3], "<i4", 1)[0] == W; A = torch.tensor(a[:(H + X) * W]).reshape(H + X, W).T.clone(); b = torch.tensor(a[(H + X) * W:(H + X + 1) * W]).clone()
    b += A[:, :H] @ mean; A[:, :H] *= sd
    with torch.no_grad(): net[0].weight.copy_(A); net[0].bias.copy_(b); net[2].weight.copy_(torch.tensor(a[(H + X + 1) * W:-1])[None]); net[2].bias.fill_(float(a[-1]))
say = lambda net, f, l, s: net(torch.cat([(f.float() - mean) / sd, extras(l, s)], -1))[..., 0]
def targets(net, whole):
    now, nxt, ratio = torch.empty(n), torch.empty(n), torch.empty(n); u = torch.empty(n)
    with torch.no_grad():
        for i in range(0, n, 16384):
            j = slice(i, i + 16384); S_ = s[j]; k = torch.arange(len(S_)); v = say(net, f[j, 1:], lines[j, 1:], S_[:, None].expand(-1, 7)) * (lines[j, 1:] > 0)
            w = gain[j] + v; p, ms = given(odds[j]) if whole else solve(w, S_); now[j] = (p * w).sum(1) - ms / (2 * torch.where(S_.abs() < 1e-3, torch.full_like(S_, 1e-3), S_)); nxt[j] = v[k, dealt[j]]
            ratio[j] = (p[k, dealt[j]] / odds[j][k, dealt[j]]).clamp(max=1); u[j] = say(net, f[j, 0], lines[j, 0], S_)
    a, b, r, e, y = now.numpy(), nxt.numpy(), ratio.numpy(), last.numpy(), np.empty(n, np.float32); trace = 1. if whole else float(E("TRACE", .95)); r = np.ones_like(r) if whole else r; go = 0.
    for t in range(n - 1, -1, -1):  # go: how much the target of the next board is over what was said of it
        y[t] = a[t] + (0 if e[t] else trace * r[t] * go); go = y[t] - (b[t - 1] if t and not e[t - 1] else 0)
    return torch.tensor(y), u, now
P = int(E("PASSES", 12)); rate = float(E("RATE", .002)); opt = torch.optim.Adam(net.parameters(), rate); train = (~held).nonzero()[:, 0]; B = 2048; total = P * (len(train) // B); step = 0; began = time.time()
for k in range(P + 1):
    y, u, now = targets(net, k < int(E("WHOLE", 0))); h = held; g = lambda a: float((a[h] ** 2).mean() ** .5)
    print(f"pass {k}: {time.time() - began:.0f} s, on held-out games: from the target {g(u - y):.3f}, from one step on {g(u - now):.4f}, bias {float((u - y)[h].mean()):+.3f}; spread of targets {float(y[h].std()):.2f}; by strength " + " ".join(f"{float(((u - y)[m]).mean()):+.2f}/{float(((u - y)[m] ** 2).mean() ** .5):.2f}" for m in [h & (torch.asinh(s / .3) >= c) & (torch.asinh(s / .3) < c + 2) for c in (-5, -3, -1, 1, 3)] if m.any()), flush=True)
    if k == P: break
    for i in train[torch.randperm(len(train))].split(B):
        if len(i) < B: break
        for q in opt.param_groups: q["lr"] = rate * (.05 + .95 * .5 * (1 + np.cos(np.pi * step / total)))
        loss = torch.nn.functional.huber_loss(say(net, f[i, 0], lines[i, 0], s[i]), y[i], delta=3.); opt.zero_grad(); loss.backward(); opt.step(); step += 1
A = net[0].weight.detach().clone(); b = net[0].bias.detach().clone(); A[:, :H] /= sd; b -= A[:, :H] @ mean
with open(sys.argv[2], "wb") as o:
    o.write(np.int32(W).tobytes())
    for x in (A.T, b, net[2].weight.detach(), net[2].bias.detach()): o.write(x.contiguous().numpy().astype("<f4").tobytes())
print("weights", sum(p.numel() for p in net.parameters()))
