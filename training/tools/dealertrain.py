"""Teaches the dealer of src/dealer.h what a board is worth when the next 100 pieces are dealt by that same dealer at strength s.
  python tools/dealertrain.py RECORDS OUT.bin [START.bin]      RECORDS from src/dealer.c games, or several with commas. env: NES, PASSES (12), WIDE (32), RATE (.002), TRACE (.95), SEED
W(board, n, s) is the points in the next n pieces. Its target is what the seven pieces lead to, W of the board after each with n - 1 to come, weighted by the odds this dealer gives them, which go by W at 100. That's exact, as the
player's landing is known. To it is added TRACE of how far the game really played went beyond what was said of its next board, and so on for the rest of the n pieces, less where the present dealer would deal the piece less often than
the one that dealt it. Each pass cuts every game into runs of 100 from a new place, n counting down in each. A game that got to 130 lines was cut off, not over. nes-value and what it says at s = 0 never change."""
import os, sys, time, numpy as np, torch
E = os.environ.get
torch.manual_seed(int(E("SEED", 1))); rng = np.random.default_rng(int(E("SEED", 1))); N = 100
D = np.dtype([("s", "<f4"), ("game", "<i4"), ("dealt", "u1"), ("last", "u1"), ("over", "u1", 8), ("gain", "<i2", 7), ("p", "<f4", 7), ("f", "<f2", (8, 64))], align=True)
def nes(path):  # the weights by nesvalue.h's order
    d, at, out = open(path, "rb").read(), 12, []
    for _ in range(12):
        n = int.from_bytes(d[at:at + 4], "little"); at += 4 + n; r = int.from_bytes(d[at:at + 4], "little"); at += 4
        dims = [int.from_bytes(d[at + 4 * i:at + 4 * i + 4], "little") for i in range(r)]; at += 4 * r; k = int(np.prod(dims)); out.append(torch.tensor(np.frombuffer(d, "<f4", k, at).copy())); at += 4 * k
    return out
w = nes(E("NES", "app/nes-value.weights")); clock = w[6].reshape(607, 64)[592:]; d2, b2, ok, ob = w[8].reshape(64, 64), w[9], w[10], w[11]
q = torch.arange(341.); c = 13 * torch.log1p(q) / np.log(341); basis = torch.cat([torch.exp(-(torch.arange(14.) - c[:, None]) ** 2 / 2), q[:, None] / 340], 1); leak = lambda x: torch.where(x > 0, x, .05 * x)
d = [np.memmap(f, D, "r") for f in sys.argv[1].split(",")]; col = lambda k: np.concatenate([x[k] for x in d])
s = torch.tensor(col("s")); dealt = torch.tensor(col("dealt").astype(np.int64)); last = col("last") > 0; alive = torch.tensor(col("over") == 0).float(); gain = torch.tensor(col("gain").astype(np.float32)) / 1000
odds = torch.tensor(col("p")); assert odds.isfinite().all() and s.isfinite().all(), "the dealer that dealt these gave odds that aren't numbers"; f = torch.from_numpy(col("f")); T = len(s); held = torch.tensor(col("game") % 10 == 0); first = np.flatnonzero(np.r_[True, last[:-1]]); start = np.repeat(first, np.diff(np.r_[first, T])); place = np.arange(T) - start; game = np.repeat(np.arange(len(first)), np.diff(np.r_[first, T]))
W = int(E("WIDE", 32)); I = 128 + 15 + 9; net = torch.nn.Sequential(torch.nn.Linear(I, W), torch.nn.SiLU(), torch.nn.Linear(W, 1)); torch.nn.init.zeros_(net[2].weight); torch.nn.init.zeros_(net[2].bias)
def hidden(f, n): h = leak(f.float() + basis[n] @ clock); g = leak(b2 + h @ d2); return torch.cat([h, g], -1)
j = torch.randperm(T)[:50000]; x = hidden(f[j, 0], torch.full((len(j),), N)); mean, sd = x.mean(0), x.std(0) + .01
if len(sys.argv) > 3:
    a = np.fromfile(sys.argv[3], "<f4", offset=4); assert np.fromfile(sys.argv[3], "<i4", 1)[0] == W; A = torch.tensor(a[:I * W]).reshape(I, W).T.clone(); b = torch.tensor(a[I * W:(I + 1) * W]).clone(); b += A[:, :128] @ mean; A[:, :128] *= sd
    with torch.no_grad(): net[0].weight.copy_(A); net[0].bias.copy_(b); net[2].weight.copy_(torch.tensor(a[(I + 1) * W:-1])[None]); net[2].bias.fill_(float(a[-1]))
def say(f, n, s):  # thousands of points in the next n pieces; none with none to come
    x = hidden(f, n); t = torch.asinh(s / 2); v = ob + ((x[..., :64] + x[..., 64:]) * ok).sum(-1); e = (t[..., None] - (torch.arange(8.) - 3) * 1.1) / 1.1
    v = v + torch.tanh(t) * net(torch.cat([(x - mean) / sd, basis[n], t[..., None] / 4, torch.exp(-e * e / 2)], -1))[..., 0]; return .5 * (v + (v * v + .01).sqrt()) * (n > 0)
def targets(n):
    now, nxt, ratio, u = (torch.empty(T) for _ in range(4))
    with torch.no_grad():
        for i in range(0, T, 8192):
            j = slice(i, i + 8192); S = s[j]; k = torch.arange(len(S)); m = lambda n: n[:, None].expand(-1, 7); far = say(f[j, 1:], m(torch.full((len(S),), N)), m(S)) * alive[j, 1:]
            p = (S[:, None] * (gain[j] + far) / 3.7).softmax(1); v = say(f[j, 1:], m(n[j] - 1), m(S)) * alive[j, 1:]
            now[j] = (p * (gain[j] + v)).sum(1); nxt[j] = v[k, dealt[j]]; ratio[j] = (p[k, dealt[j]] / odds[j][k, dealt[j]]).clamp(max=1); u[j] = say(f[j, 0], n[j], S)
    a, b, r, m, y = now.numpy(), nxt.numpy(), ratio.numpy(), n.numpy(), np.empty(T, np.float32); trace = float(E("TRACE", .95)); go = 0.
    for t in range(T - 1, -1, -1):
        y[t] = a[t] + (0 if last[t] or m[t] == 1 else trace * r[t] * go); go = y[t] - b[t - 1] if t else 0
    return torch.tensor(y), u, now
P = int(E("PASSES", 12)); rate = float(E("RATE", .002)); opt = torch.optim.Adam(net.parameters(), rate); train = (~held).nonzero()[:, 0]; B = 2048; total = P * (len(train) // B); step = 0; began = time.time(); strength = torch.asinh(s / 2)
for k in range(P + 1):
    n = torch.tensor(N - (place + (0 if k == P else rng.integers(0, N, len(first))[game])) % N); y, u, now = targets(n); e = u - y; assert e.isfinite().all(), "the fit blew up"; g = lambda a: float((a * a).mean() ** .5)
    print(f"pass {k}: {time.time() - began:.0f} s, held-out, thousands of points: from the target {g(e[held]):.3f}, one step on {g((u - now)[held]):.4f}, spread {float(y[held].std()):.2f}; mean and size by asinh(s/2) " + " ".join(f"[{c}] {float(e[m].mean()):+.2f} {g(e[m]):.2f}" for c in (-2, -1, 0, 1, 2, 3, 4) for m in [held & ((strength - c).abs() < .5)] if m.any()), flush=True)
    if k == P: break
    for i in train[torch.randperm(len(train))].split(B):
        if len(i) < B: break
        for z in opt.param_groups: z["lr"] = rate * (.05 + .475 * (1 + np.cos(np.pi * step / total)))
        loss = torch.nn.functional.huber_loss(say(f[i, 0], n[i], s[i]), y[i]); opt.zero_grad(); loss.backward(); opt.step(); step += 1
A = net[0].weight.detach().clone(); b = net[0].bias.detach().clone(); A[:, :128] /= sd; b -= A[:, :128] @ mean
with open(sys.argv[2], "wb") as o:
    o.write(np.int32(W).tobytes())
    for x in (A.T, b, net[2].weight.detach(), net[2].bias.detach()): o.write(x.contiguous().numpy().astype("<f4").tobytes())
print("weights", sum(p.numel() for p in net.parameters()))
