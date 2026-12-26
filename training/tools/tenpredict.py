"""What predicts a network's perfect tens with search (PLAN.md): python3 tools/tenpredict.py   from results/tens/predict/    or with NAME=WITHOUT,QUICK ... (either may be empty): predictions for new networks
One line a network, then for each score its correlation with the searching rate over the networks, by rank, inside each family, and the error of predicting each network by a line through the others."""
import csv, itertools, os, numpy as np
D = os.path.join(os.path.dirname(os.path.abspath(__file__)), '../results/tens/predict/'); rd = lambda f: list(csv.DictReader(open(D + f))) if 'judged' in f else [dict(zip(('setting', 'games', 'percent', 'se'), r)) for r in list(csv.reader(open(D + f)))[1:]] # tentime.py calls every error se
FREE = dict(today=.532, k2=.555, d1=.582, d2=.576, plain301=.671, plain302=.665, ahead301=.626, ahead302=.615, rows7=.511, rows8=.558, cols7m=.563, cols8=.537) # without search, 400,000 deals from 46,000,000, each to about .007
full = {r['setting'].replace('raw', ''): r for r in rd('full.csv')}; quick = {r['setting'][2:]: r for r in rd('quick.csv')}; J = {(r['network'], r['judges']): r for r in rd('judged.csv')}
N = list(FREE); fam = np.array([J[n, 'all']['family'] == 'today' for n in N]); y = np.array([float(full[n]['percent']) for n in N]); e = np.array([float(full[n]['se']) for n in N])
X = {'without search': [FREE[n] for n in N], 'quick search': [float(quick[n]['percent']) for n in N]}
for w in 'all', 'outside':
    for k, t in ('alone', 'alone'), ('one_piece_on', 'one piece on'), ('todays_search', "today's search"): X[f'choices {t}, judges {w}'] = [-float(J[n, w][k]) for n in N]
X = {k: np.array(v) for k, v in X.items()}
import sys
if sys.argv[1:]: # a line through the 12 for each score there is, and the mean of those; the error is the root mean square of the same thing done for each of the 12 from the other 11
    U = [X['without search'], X['quick search']]; line = lambda i, o, v: np.polyval(np.polyfit(U[i][o], y[o], 1), v); every = np.ones(len(y), bool); print('network,without_search,quick_search,by_the_first,by_the_second,prediction,error')
    for a in sys.argv[1:]:
        n, v = a.split('='); v = v.split(','); I = [i for i in (0, 1) if v[i]]; p = [line(i, every, float(v[i])) for i in I]
        miss = [y[k] - np.mean([line(i, np.arange(len(y)) != k, U[i][k]) for i in I]) for k in range(len(y))]; at = dict(zip(I, p))
        print(n, *v, *('%.3f' % at[i] if i in at else '' for i in (0, 1)), '%.3f' % np.mean(p), '%.3f' % (np.mean(np.square(miss)) ** .5), sep=',')
    sys.exit()
print('network,family,without_search,quick_search,se,todays_search,se,' + ','.join(k.replace(', judges ', ' ').replace(' ', '_') for k in list(X)[2:]))
for i in np.argsort(-y): print(N[i], 'today' if fam[i] else 'scratch', FREE[N[i]], quick[N[i]]['percent'], quick[N[i]]['se'], y[i], e[i], *('%.3f' % -X[k][i] for k in list(X)[2:]), sep=',')
r = lambda a, b: np.corrcoef(a, b)[0, 1]; rank = lambda a: np.argsort(np.argsort(a))
def out(x, y): # each network from a line through the others; x None: from their mean
    q = []
    for i in range(len(y)):
        o = np.arange(len(y)) != i; q.append(y[i] - (y[o].mean() if x is None else np.polyval(np.polyfit(x[o], y[o], 1), x[i])))
    return np.mean(np.square(q)) ** .5
rng = np.random.default_rng(0); null = [r(rng.permutation(y), y) for _ in range(20000)]
print(f'\nspread of the rates {y.std(ddof=1):.4f}, errors of the games {np.mean(e**2)**.5:.4f}, best correlation a perfect score could be expected to show {max(0, 1 - np.mean(e**2) / y.var(ddof=1))**.5:.2f}, one in 20 by luck {np.quantile(np.abs(null), .95):.2f}\nscore,correlation,by_rank,todays_family,from_scratch,without_today,error_of_prediction')
print('mean of the others,,,,,,%.4f' % out(None, y))
for k, x in X.items(): print(k.replace(',', ''), *('%+.2f' % v for v in (r(x, y), r(rank(x), rank(y)), r(x[fam], y[fam]), r(x[~fam], y[~fam]), r(x[1:], y[1:]))), '%.4f' % out(x, y), sep=',')
