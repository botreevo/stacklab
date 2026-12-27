"""Several seeds of one recipe against several of another on the same deals, luck out as in tools/tensturdy.py.   python3 tools/tengroups.py DIR FIRST GAMES GROUP=NAME,NAME,... GROUP=NAME,NAME,... [...]
DIR has NAME-FIRST.csv and .trace for every NAME (tools/tentime.sh's files, renamed or linked). The first group is the one asked about, the others are its controls.
Prints each network, each group's mean, the first group's mean less every other's, and each of its networks less that mean. The error is for the luck of the deals. With three or more seeds a side the last line gives the same difference with the seeds as the error, which counts training's own luck too."""
import os, sys, numpy as np
D, F, N = sys.argv[1:4]; G = {a.split('=')[0]: a.split('=')[1].split(',') for a in sys.argv[4:]}; names = [n for g in G.values() for n in g]; sys.argv = ['', D, F, N, names[0], names[0]]
exec(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'tensturdy.py')).read().split('(ca, la)')[0])  # its load() and less()
X = {n: load(n) for n in names}; M = {g: [sum(X[n][i] for n in v) / len(v) for i in (0, 1)] for g, v in G.items()}; one = {}
def say(t, c, l): v = less(c, l); m, s = v.mean(), v.std(ddof=1) / len(v) ** .5; one[t] = m; print(f'{t},{m:.4f},{s:.4f},{m / s:.2f}')
print('what,percent_points,se,errors')
for n in names: say(n, *X[n])
for g in G: say(f'mean of {g}', *M[g])
a = next(iter(G))
for g in list(G)[1:]:
    say(f'{a} less {g}', *(M[a][i] - M[g][i] for i in (0, 1)))
    for n in G[a]: say(f'{n} less mean of {g}', *(X[n][i] - M[g][i] for i in (0, 1)))
    if len(G[a]) > 2 and len(G[g]) > 2:
        p, q = ([one[n] for n in G[k]] for k in (a, g)); d = np.mean(p) - np.mean(q); s = (np.var(p, ddof=1) / len(p) + np.var(q, ddof=1) / len(q)) ** .5; print(f'{a} less {g} with the seeds as the error,{d:.4f},{s:.4f},{d / s:.2f}')
