"""Seeds of one recipe with full search less stored networks, on the same deals (PLAN.md): python3 tools/tenseeds.py OUT FIRST GAMES SEED1,SEED2 NAME...   from tools/tentime.sh's files.
Luck taken out as in tentime.py. Prints points of perfect tens and 95% for the luck of the deals, for each seed and for their mean."""
import contextlib, io, os, sys
out, first, games, seeds, names = *sys.argv[1:4], sys.argv[4].split(','), sys.argv[5:]; sys.argv = ['x', out, first, games]
with contextlib.redirect_stdout(io.StringIO()): exec(open(os.path.dirname(os.path.abspath(__file__)) + '/tentime.py').read())
G = {n: load(n)[:, :2] for n in [*seeds, *names]}; S = {n: G[n] for n in seeds}; S['mean'] = sum(S.values()) / len(S)
print('comparison,seeds,percent_points,ci95')
def show(t, k, g): m, e = s(less(*g.T)); print(f'{t},{k},{m:.4f},{1.96 * e:.4f}')
for k, a in S.items():
    show('itself', k, a)
    for b in names: show('less ' + b, k, a - G[b])
show(f'{seeds[1]} less {seeds[0]}', 'pair', G[seeds[1]] - G[seeds[0]])
