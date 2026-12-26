"""Four runs that never give a game up against the four ordinary runs of the same seeds (PLAN.md): python3 tools/tennever.py OUT FIRST GAMES
OUT holds tools/tentime.sh's files as d1-*, plain301..304-* and never301..304-*. Points are percent of games with ten Tetrises, luck taken out, paired game by game. se_deals is the luck of the deals; se_runs the spread of the four differences between runs of one seed."""
import sys; ARG = sys.argv[1:]; sys.argv = ['', *ARG[:3]]
import os, contextlib, io
with contextlib.redirect_stdout(io.StringIO()): exec(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'tentime.py')).read())
S = '301', '302', '303', '304'; G = {n: load(n) for n in ['d1', *('plain' + i for i in S), *('never' + i for i in S)]}
P = {k: v[:, :2] for k, v in G.items() if v is not None}; print('what,points,se_deals,se_runs,errors_deals,errors_runs')
def row(what, d, runs=None):
    m, e = s(less(d[:, 0], d[:, 1])); print(what, '%.5f,%.5f' % (m, e), '' if runs is None else '%.5f' % runs, '%.2f' % (m / e), '' if runs is None else '%.2f' % (m / runs), sep=',')
def value(d): return less(d[:, 0], d[:, 1]).mean()
spread = lambda x: np.std(x, ddof=1) / len(x) ** .5
for k in ('plain', 'never'):
    if any(k + i not in P for i in S): continue
    for i in S: row(f'{k}{i} less d1', P[k + i] - P['d1'])
    row(f'mean of the four {k} less d1', sum(P[k + i] for i in S) / 4 - P['d1'], spread([value(P[k + i] - P['d1']) for i in S]))
if all('never' + i in P for i in S):
    D = [P['never' + i] - P['plain' + i] for i in S]
    for i, d in zip(S, D): row(f'never{i} less plain{i}', d)
    row('four never less four ordinary', sum(D) / 4, spread([value(d) for d in D]))
