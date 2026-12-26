"""Means over seeds with full search, on the same deals (PLAN.md): python3 tools/tengroups.py OUT FIRST GAMES LABEL=NAME,NAME ... -- LABEL-LABEL ...   from tools/tentime.sh's files.
Luck taken out as in tentime.py. Prints per cent of games with ten Tetrises for each network, each label's mean over its seeds, and the differences asked for, with one standard error for the luck of the deals."""
import contextlib, io, os, sys
i = sys.argv.index('--'); out, first, games = sys.argv[1:4]; labels = dict(a.split('=') for a in sys.argv[4:i]); pairs = [p.split('-') for p in sys.argv[i + 1:]]; sys.argv = ['x', out, first, games]
with contextlib.redirect_stdout(io.StringIO()): exec(open(os.path.dirname(os.path.abspath(__file__)) + '/tentime.py').read())
print('what,networks,percent_points,se,errors')
def show(t, k, g): m, e = s(less(*g.T)); print(f'{t},{k},{m:.4f},{e:.4f},{m / e:.1f}')
M = {}
for l, names in labels.items():
    G = [load(n)[:, :2] for n in names.split(',')]; M[l] = sum(G) / len(G)
    for n, g in zip(names.split(','), G): show(l, n, g)
    if len(G) > 1: show(l, 'mean', M[l])
for a, b in pairs: show(f'{a} less {b}', 'means', M[a] - M[b])
