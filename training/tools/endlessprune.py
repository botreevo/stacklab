"""How much of the endless search's gain a pruner keeps, and how fast it is: python3 tools/endlessprune.py COMPARE.csv ...    a run of src/endlessprune.c compare each, of the same kind.
Gain kept is 1 less the points lost with pruning over the points lost with no search. Its error leaves out a run at a time. Places: ordinary play, or on the way to danger."""
import csv, sys
import numpy as np
R = [list(csv.DictReader(open(f))) for f in sys.argv[1:]]; names = list(dict.fromkeys(r['player'] for r in R[0]))
col = ['moves', 'microseconds', 'points lost', 'other choices', 'points lost up to a hundred-thousandth of a life', 'replies valued a piece']
X = np.array([[[[[float(r[c]) for c in col] for r in run if r['ordinary'] == o and r['kind'] == k] for k in '012'] for o in '10'] for run in R]) # run, place, kind, player, column
for o, place in enumerate(('ordinary play', 'towards danger')):
    for kinds, what in ((slice(0, 3), 'all'), *(((slice(k, k + 1)), n) for k, n in enumerate(('risk under -14', '-14 to -10', 'above -10')))):
        x = X[:, o, kinds].sum(1); n = x[:, 0, 0].sum()
        if n < 30: continue
        print(f'{place}, {what}: {n:.0f} moves, {x[:, 0, 1].sum() / n:.0f} us unpruned, no search loses {x[:, 1, 2].sum() / n:,.0f} points a move')
        for m in range(2, len(names)):
            kept = lambda y, c: 1 - y[:, m, c].sum() / y[:, 1, c].sum(); j = lambda c: np.array([kept(np.delete(x, i, 0), c) for i in range(len(x))]); e = lambda v: ((len(v) - 1) * v.var()) ** .5
            print(f'   {names[m]:>5}: {x[:, 0, 1].sum() / x[:, m, 1].sum():5.1f} times as fast, {x[:, m, 1].sum() / n:6.0f} us, replies {x[:, m, 5].sum() / n:.2f}, gain kept {100 * kept(x, 2):6.1f} ± {100 * e(j(2)):.1f}%, capped {100 * kept(x, 4):6.1f} ± {100 * e(j(4)):.1f}%, other choices {100 * x[:, m, 3].sum() / n:.1f}%')
