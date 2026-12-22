"""Tetrises a race less luck, for one player or for two on the same races, from src/dialluck.c's lines.

usage: python3 tools/dialluck.py A.csv [B.csv]     each may be a comma-separated list

Luck averages 0 for any player, so Tetrises less luck (slope 1, nothing fitted) averages what Tetrises does. fitted takes out
the slopes that suit the other half of the races instead, separately for Tetrises made and lives lost. gain is how many times fewer races the
same error needs."""
import csv, sys, numpy as np
def load(names):
    g = {}
    for n in names.split(','):
        for r in csv.DictReader(open(n)): g[int(r['block']), int(r['race'])] = [int(r['tetrises']), float(r['made']), float(r['lost'])]
    return g
def se(x): return x.std(ddof=1) / len(x) ** .5
def show(name, a):
    y, x = a[:, 0], a[:, 1:]; one = y - x.sum(1); fit = np.empty(len(y)); half = np.arange(len(y)) % 2
    for i in 0, 1:
        o = half != i; w = np.linalg.lstsq(np.c_[np.ones(o.sum()), x[o]], y[o], rcond=None)[0][1:]; fit[~o] = y[~o] - x[~o] @ w
    f = lambda v: f'{v.mean():8.1f} +/- {se(v):.1f}'
    print(f'{name:9} {len(y):5} races  plain {f(y)}   less luck {f(one)} (gain {(se(y) / se(one)) ** 2:.1f})   fitted {f(fit)} (gain {(se(y) / se(fit)) ** 2:.1f})   luck {f(x.sum(1))}')
if __name__ == '__main__':
    s = [load(a) for a in sys.argv[1:]]
    for n, g in zip('AB', s): show(n, np.array([g[k] for k in sorted(g)]))
    if len(s) == 2: k = sorted(set(s[0]) & set(s[1])); show('A less B', np.array([s[0][i] for i in k]) - np.array([s[1][i] for i in k]))
