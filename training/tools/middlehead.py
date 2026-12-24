"""Give a network trained on from the record the record's own opinion of dying. python3 tools/middlehead.py ALIVE TIMES NEW.bin RECORD.bin OUT.bin
ALIVE is src/alive.c, TIMES races by race.c. The record's chance of dying within the plan is fitted by the 65 weights of NEW's survival output, the last of the file, on two thirds of the races, and checked on the rest."""
import os, subprocess, sys, tempfile
import numpy as np
alive, times, new, record, out = sys.argv[1:]
def ask(net, features=False):
    with tempfile.TemporaryDirectory() as d:
        t = subprocess.run([alive, times, net], env={**os.environ, 'SPREAD': '6', **({'FEATURES': d + '/f'} if features else {})}, capture_output=True, text=True, check=True).stdout.split('\n', 1)[1]
        a = np.loadtxt(t.splitlines(), delimiter=','); return a, (np.fromfile(d + '/f', '<f4').reshape(len(a), -1).astype(float) if features else None)
a, _ = ask(record); b, X = ask(new, True); assert (a[:, :4] == b[:, :4]).all() and X.shape[1] == 64
y = np.clip(a[:, 4], 1e-6, 1 - 1e-6); m, s = X.mean(0), X.std(0) + 1e-6; Z = np.c_[(X - m) / s, np.ones(len(X))]; fit = a[:, 1] % 3 != 0; w = np.zeros(65); w[64] = np.log(y.mean() / (1 - y.mean()))
loss = lambda w: (np.logaddexp(0, Z[fit] @ w) - y[fit] * (Z[fit] @ w)).mean() + 5e-7 * w @ w; now = loss(w)
for _ in range(100): # cross-entropy by Newton's method, each step shortened until it helps
    p = 1 / (1 + np.exp(-Z[fit] @ w)); g = Z[fit].T @ (p - y[fit]) / fit.sum() + 1e-6 * w; H = (Z[fit] * (p * (1 - p))[:, None]).T @ Z[fit] / fit.sum() + 1e-6 * np.eye(65); d = np.linalg.solve(H, g); k = 1.
    while k > 1e-6 and loss(w - k * d) >= now: k /= 2
    if k <= 1e-6 or now - loss(w - k * d) < 1e-12: break
    w -= k * d; now = loss(w)
p = 1 / (1 + np.exp(-Z @ w)); t = ~fit; print(f'{len(y)} boards; held out: record says {y[t].mean():.4f}, fitted {p[t].mean():.4f}, correlation {np.corrcoef(p[t], y[t])[0, 1]:.3f}, typical error {np.sqrt(((p - y)[t] ** 2).mean()):.4f}, before the fit it said {b[t, 4].mean():.3f}')
u = np.r_[w[:64] / s, w[64] - (w[:64] * m / s).sum()]; raw = bytearray(open(new, 'rb').read()); raw[-260:] = (-u).astype('<f4').tobytes(); open(out, 'wb').write(raw)
c, _ = ask(out); print('in the file it says', f'{c[t, 4].mean():.4f}', 'largest difference from the fit', f'{abs(c[:, 4] - p).max():.1e}')
assert abs(p[t].mean() / y[t].mean() - 1) < .1 and np.corrcoef(p[t], y[t])[0, 1] > .9, 'a poor fit'
