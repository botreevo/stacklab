"""The best rule for a push as a first teacher, on tools/bestdeal.py's paper model, with no push earned by a longer hunt: python3 tools/teachdeal.py WORK LEVEL FILE -- NAME...
FILE, csv: come (pieces to come after the piece dealt), ln_q (ln of the fair chance the piece leaves, in the units of src/pushten.c, 12.25 x the plain chance, at most 1), ten (chance of a ten from there, dealt by this rule), push (sum over the deals still to come of the mean square of x). First line: # level, price c, y third from last for 1, 2 and 3 types that work, tens, push and deals of a hunt.
The rule: V = ten - c x push, x_i = 7 p_i (V_i - average of V under p) / (2c), p = softmax(x), from x = 0."""
import sys
L = float(sys.argv[2]); out = sys.argv[3]; sys.argv = [sys.argv[0], sys.argv[1], *sys.argv[5:]]
import numpy as np, bestdeal as b
c, r = b.solve(lambda c: b.bestrule(c, 0), .0425 * L, .0003, 2, False, 18); y = b.bestrule(c, 0)[1](np.array([1., 2, 3])); G = b.run(*b.bestrule(c, 0), keep=True)[3]; u = np.linspace(-20, 0, 41)
with open(out, 'w') as f:
    print(f'# level {L:g} price {c:.6g} y', *(f'{v:.4f}' for v in y), f'tens {100 * r[0]:.2f} push {r[1]:.4f} deals {r[2]:.1f}', file=f); print('come,ln_q,ten,push', file=f)
    for h in range(4, 101):
        for a, t, d in zip(u, np.minimum(G[h][0](np.exp(u)), 1), G[h][1](np.exp(u))): print(f'{h - 1},{a:g},{t:.5g},{d:.5g}', file=f)
print(open(out).readline().strip(), flush=True)
