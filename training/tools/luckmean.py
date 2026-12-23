"""Several players against one on the same races: each lead and their mean, in Tetrises, plain and with the luck out as in luck.py.
usage: python3 tools/luckmean.py BASE A [A2 ...]      each X is X.csv from race.c beside X-luck.csv from luck.c"""
import csv, sys
from luck import less, stat
def load(n):
    r, l = ({(int(x['block']), int(x['race'])): x for x in csv.DictReader(open(n + e))} for e in ('.csv', '-luck.csv')); assert r.keys() == l.keys(); return r, l
sides = [load(n) for n in sys.argv[1:]]; keys = sorted(sides[0][0]); assert all(s[0].keys() == sides[0][0].keys() for s in sides); print(len(keys), 'races')
col = lambda i, f: [f(sides[i][0][k]) for k in keys]
def rate(i):  # Tetrises' share of lines, and each race's part in its error
    t, n = col(i, lambda r: 4 * int(r['tetrises'])), col(i, lambda r: int(r['lines'])); R = sum(t) / sum(n); return [100 * R + 100 * (a - R * b) / (sum(n) / len(n)) for a, b in zip(t, n)]
tet = [col(i, lambda r: float(r['tetrises'])) for i in range(len(sides))]; luck = [[float(s[1][k]['luck']) for k in keys] for s in sides]
kinds = {'Tetrises, luck out': [less(t, l)[0] for t, l in zip(tet, luck)], 'Tetrises, plain': tet, 'Tetris rate, %': [rate(i) for i in range(len(sides))],
         'topped out, %': [col(i, lambda r: 100. * int(r['topped'])) for i in range(len(sides))], 'luck, points': luck}
if 'nes' in next(iter(sides[0][0].values())): kinds['NES score, points'] = [col(i, lambda r: float(r['nes'])) for i in range(len(sides))]
for name, v in kinds.items():
    d = [[a - b for a, b in zip(x, v[0])] for x in v[1:]]; d.append([sum(x) / len(d) for x in zip(*d)])
    print(f'{name:20}', *('%.3f+-%.3f' % stat(x) for x in v), ' leads', *('%+.3f+-%.3f' % stat(x) for x in d[:-1]), ' mean lead %+.3f+-%.3f' % stat(d[-1]))
