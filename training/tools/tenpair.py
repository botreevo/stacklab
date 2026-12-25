"""Two seeds of one kind of training against one player, for perfect tens (PLAN.md): python3 tools/tenpair.py OUT FIRST GAMES BASE A1 A2 [B1 B2]    from tools/tentime.sh's files
The mean of the two seeds, deal by deal, less BASE; the seeds against each other; and with four names, the second pair's mean less the first's. Luck out as in tools/tentime.py. Prints nothing until every game is in."""
import sys
names = sys.argv[4:]; sys.argv[4:] = []
sys.path.insert(0, __file__.rsplit('/', 1)[0]); import io, contextlib
with contextlib.redirect_stdout(io.StringIO()): import tentime as T
G = {n: T.load(n) for n in names}
if any(g is None for g in G.values()): sys.exit('not all in: ' + ' '.join(n for n in names if G[n] is None))
mean = lambda *n: sum(G[x][:, :2] for x in n) / len(n)
base = T.s(T.less(*mean(names[0]).T))[0]; print('what,points,se,errors,percent_of_' + names[0] + ',se')
def show(what, a, b):
    d, e = T.s(T.less(*(a - b).T)); print(what, *('%.4g' % v for v in (d, e, d / e, 100 * d / base, 100 * e / base)), sep=',')
b = names[0]
for n in names[1:]: show(f'{n} less {b}', mean(n), mean(b))
for i in range(1, len(names), 2): p = names[i:i + 2]; show(f'mean of {p[0]} and {p[1]} less {b}', mean(*p), mean(b)); show(f'{p[1]} less {p[0]}', mean(p[1]), mean(p[0]))
if len(names) == 5: show('second pair less first', mean(*names[3:]), mean(*names[1:3]))
