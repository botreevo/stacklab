"""The approved rule with the chance of a ten under its own luck, on tools/bestdeal.py's paper model: python3 tools/selfdeal.py WORK STEP KIND ARGS -- NAME...
x = s ln P (KIND log, with a floor of FLOOR x the best) or s P (KIND plain) or s ln(P / (1 - P)) (KIND odds, P kept FLOOR away from 0 and 1), less its average, P the chance of a ten when the rest of the hunt is dealt by this same rule. Going back from the last piece, P at each deal only needs P with fewer pieces to come, so one pass solves it.
scan KIND s...: tens, push and deals at each strength. solve KIND LEVEL [FLOOR]: the strength whose push is .0425 x LEVEL. rounds KIND s: the same found by repeating: deal by the chance of the round before, starting at the fair chance, and measure again"""
import sys
i = sys.argv.index('--'); step, kind, *arg = sys.argv[2:i]; names = sys.argv[i + 1:]; sys.argv = [sys.argv[0], sys.argv[1], *names]
import numpy as np, bestdeal as b
def worth(P, s, floor):
    if kind == 'odds': P = np.clip(P, floor, 1 - floor); return b.centre(s * np.log(P / (1 - P)))
    return b.centre(s * (np.log(np.maximum(np.maximum(P, floor * P.max(1, keepdims=True)), 1e-30)) if kind == 'log' else P))
def make(s, floor=.001, use=None): return lambda q, A, h: worth(A[0] if use is None else use(q, h), s, floor), lambda w: np.full(len(w), s * ({'log': -np.log(floor), 'odds': 2 * np.log(1 / floor - 1), 'plain': 1.}[kind]))
show = lambda t, r: print(t, f'tens {100 * r[0]:.2f} push {r[1]:.4f} deals {r[2]:.1f}', flush=True)
if step == 'scan':
    for s in map(float, arg): show(f'{kind} s {s:g}', b.run(*make(s)))
if step == 'solve':
    L = float(arg[0]); fl = float(arg[1]) if len(arg) > 1 else .001
    s, r = b.solve(lambda s: make(s, fl), .0425 * L, .01, 300 if kind == 'plain' else 30); show(f'{kind} level {L:g} floor {fl:g} s {s:.4f}', r)
if step == 'rounds':
    s = float(arg[0]); use = lambda q, h: q
    for k in range(int(arg[1]) if len(arg) > 1 else 12):
        r = b.run(*make(s, .001, use), keep=True); G = r[3]; use = lambda q, h, G=G: np.minimum(G[h][0](q), 1); show(f'{kind} s {s:g} round {k + 1}', r[:3])
if step == 'table': # table KIND s FILE: P for each number of pieces to come, in tools/bestdeal.py's layout; first line 0 for log, -1 for plain, then ln(1000) or 1 three times
    s = float(arg[0]); G = b.run(*make(s), keep=True)[3]; u = np.exp(np.linspace(-24, 0, 241))
    with open(arg[1], 'w') as f:
        print(*((0, *[np.log(1000.)] * 3) if kind == 'log' else (-1, 1, 1, 1)), file=f)
        for h in range(4, 101): print(*(f'{v:.7g}' for v in np.minimum(G[h][0](u), 1)), file=f)
