"""Scores with the luck of the pieces taken out, for one player or for two on the same races. From src/luck.c's lines.

usage: python3 tools/luck.py A.csv[,A2.csv...] [B.csv[,...]] [SHARE]

Luck averages 0 at even odds, so taking it out leaves the average alone and only removes noise. Points less luck, in points. For
Tetrises, luck in points is turned into Tetrises by the slope of Tetrises on luck, fitted on the other half of the races, so
a race never sets its own correction. With B, the same is done for the difference, race by race on the same
pieces. gain is how many times fewer races are needed for the same error, and gain at equal time allows for SHARE, the extra time
luck takes as a share of playing (0 if not given)."""
import csv, math, sys
def load(names):
    g = {}
    for n in names.split(','):
        for r in csv.DictReader(open(n)): g[int(r['block']), int(r['race'])] = r
    return g
def stat(v): m = sum(v) / len(v); return m, math.sqrt(sum((x - m) ** 2 for x in v) / (len(v) - 1) / len(v))
def slope(x, y): a, b = sum(x) / len(x), sum(y) / len(y); return sum((p - a) * (q - b) for p, q in zip(x, y)) / sum((p - a) ** 2 for p in x)
def less(y, l): # y less the luck, at a slope from the other half
    even = slope(l[1::2], y[1::2]), slope(l[::2], y[::2]); mean = 0
    return [v - even[i % 2] * k for i, (v, k) in enumerate(zip(y, l))], sum(even) / 2
def show(name, y, z, share):
    a, b = stat(y), stat(z); print(f'{name:34} {a[0]:9.3f} +/- {a[1]:.3f}   less luck {b[0]:9.3f} +/- {b[1]:.3f}   variance left {100 * (b[1] / a[1]) ** 2:5.1f}%   gain {(a[1] / b[1]) ** 2:5.1f}   at equal time {(a[1] / b[1]) ** 2 / (1 + share):5.1f}')
if __name__ == '__main__':
    arg = sys.argv[1:]; share = float(arg.pop()) if len(arg) > 1 and arg[-1].replace('.', '').isdigit() else 0
    sides = [load(a) for a in arg]; keys = sorted(set.intersection(*(set(s) for s in sides))); print(len(keys), 'races'); got = []
    for name, s in zip('AB', sides):
        l = [float(s[k]['luck']) for k in keys]; p = [float(s[k]['points']) for k in keys]; t = [float(s[k]['tetrises']) for k in keys]; m = stat(l)
        print(f'{name}: average luck {m[0]:.0f} +/- {m[1]:.0f} points'); show(name + ' points', p, [x - y for x, y in zip(p, l)], share); u, c = less(t, l); show(name + ' Tetrises', t, u, share); got.append((l, p, t))
    if len(got) == 2:
        (l, p, t), (m, q, u) = got; y = [a - b for a, b in zip(p, q)]; k = [a - b for a, b in zip(l, m)]; show('A less B, points', y, [a - b for a, b in zip(y, k)], share)
        y = [a - b for a, b in zip(t, u)]; ta, tb = less(t, l)[0], less(u, m)[0]; show('A less B, Tetrises', y, [a - b for a, b in zip(ta, tb)], share)
