"""Sets a trained dealer's strength from the push it made in hunts: python3 tools/dealerpush.py WORK IN OUT NAME     reads WORK/NAMEL{1,2,5,10,20}_*.csv, played by IN (src/dealernet.h) at those levels.
Each strength is moved by the push wanted over the push made, and one smooth curve, a cubic in ln level, goes through them."""
import sys, glob, numpy as np
W, a, b, name = sys.argv[1:]; w = np.fromfile(a, np.float32); L = np.array([1, 2, 5, 10, 20.]); x = (np.log(L) - 1) / 2; at = slice(129 - 0 + (70 + 33) * 32 + 33 * 3, None); s = w[at]; assert len(s) == 6
old = np.polyval(s[::-1], x); made = []
for l in L:
    g = np.vstack([np.loadtxt(f, delimiter=',', ndmin=2) for f in glob.glob(f'{W}/{name}L{l:g}_*.csv')]); made.append(np.sqrt((g[:, 4] + g[:, 11]).sum() / (g[:, 3] + g[:, 10]).sum()))
want = .0425 * L; new = old + np.log(want / made); c = np.polyfit(x, new, 3); s[:] = 0; s[:4] = c[::-1]; w.tofile(b)
for l, m, o, n, f in zip(L, made, old, new, np.polyval(c, x)): print(f'+{l:g}: push {m:.4f} for {.0425 * l:.4f}, strength {np.exp(o):.4g} to {np.exp(f):.4g} (wanted {np.exp(n):.4g})')
