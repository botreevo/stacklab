"""Boards where the landing depends on the score. python3 boards.py COMPARE.csv OUT.png [COUNT]
COMPARE.csv is from `goal compare`. Prints how often the landing for ahead differs from the one for behind, and what sort
of landing each is. The picture shows the first COUNT that differ, in the file's order, whatever they look like. With a fourth
argument it shows the first COUNT where one clears one to three lines and the other clears none, either way round."""
import csv, sys, statistics as st, matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle
def board(h): return [[int(h[3*i:3*i+3], 16) >> (9 - j) & 1 for j in range(10)] for i in range(20)]
def shape(h, before):
    h, cleared = h.split(':'); b = board(h); tops = [next((20 - i for i in range(20) if b[i][j]), 0) for j in range(10)]
    holes = sum(not b[i][j] and 20 - i < tops[j] for i in range(20) for j in range(10))
    return dict(lines=int(cleared), height=max(tops), holes=holes, cells=sum(map(sum, b)), tetris=int(int(cleared) == 4), burn=int(0 < int(cleared) < 4))
rows = list(csv.DictReader(open(sys.argv[1]))); count = int(sys.argv[3]) if len(sys.argv) > 3 else 6
differ = [r for r in rows if r['ahead'] != r['behind']]
print(f"{len(rows)} boards: ahead and behind differ on {len(differ)} ({100*len(differ)/len(rows):.1f}%); ahead and level {100*st.mean(r['ahead'] != r['level'] for r in rows):.1f}%, behind and level {100*st.mean(r['behind'] != r['level'] for r in rows):.1f}%")
if differ:
    a, b = ([shape(r[k], r['rows']) for r in differ] for k in ('ahead', 'behind'))
    for k in a[0]:
        e = [y[k] - x[k] for x, y in zip(a, b)]; print(f"  {k:7} ahead {st.mean(x[k] for x in a):6.2f}  behind {st.mean(x[k] for x in b):6.2f}  behind - ahead {st.mean(e):+.3f} ± {st.stdev(e)/len(e)**.5:.3f}")
    burn = lambda s: [x['burn'] for x in s]; print(f"  clears one to three lines only when ahead {sum(x > y for x, y in zip(burn(a), burn(b)))}, only when behind {sum(x < y for x, y in zip(burn(a), burn(b)))}")
blue, orange, stack, ink, soft, grid = '#257de0', '#f47230', '#c9ccd1', '#191919', '#666666', '#eeeeee'
burns = lambda r: {0 < int(r[k].split(':')[1]) < 4 for k in ('ahead', 'behind')} == {True, False} and '0' in (r['ahead'][-1], r['behind'][-1])
show = ([r for r in differ if burns(r)] if len(sys.argv) > 4 else differ)[:count]; 
plt.rcParams['font.family'] = 'DejaVu Sans'
def turns(cells): # a shape in its four rotations
    out = set()
    for _ in range(4): cells = [(j, -i) for i, j in cells]; a, b = min(i for i, _ in cells), min(j for _, j in cells); out.add(frozenset((i - a, j - b) for i, j in cells))
    return out
SHAPES = {}
def landed(before, after, piece): # the piece's cells: undo the cleared lines. Several rows can fit, but one gives the piece's shape
    b = board(before); h, cleared = after.split(':'); a = board(h); n = int(cleared)
    if not n: return [(i, j) for i in range(20) for j in range(10) if a[i][j] and not b[i][j]]
    from itertools import combinations
    for full in combinations(range(20), n):
        rest = iter(a[n:]); whole = [[1] * 10 if i in full else next(rest) for i in range(20)]
        if not all(whole[i][j] >= b[i][j] for i in range(20) for j in range(10)): continue
        new = [(i, j) for i in range(20) for j in range(10) if whole[i][j] and not b[i][j]]; joined = {new[0]}
        for _ in new: joined |= {(i, j) for i, j in new if any((i + x, j + y) in joined for x, y in ((0, 1), (1, 0), (0, -1), (-1, 0)))}
        if len(joined) == 4 == len(new) and turns(new) == SHAPES[piece]: return new
for r in rows: # each piece's shape, from the landings that clear nothing
    for k in ('ahead', 'behind'):
        if r[k].endswith(':0'):
            t = turns(landed(r['rows'], r[k], None)); assert SHAPES.setdefault(r['piece'], t) == t
assert len(SHAPES) == 7
def view(r): return max(20 - min(min(i for i, _ in landed(r['rows'], r[k], r['piece'])) for k in ('ahead', 'behind')), max(20 - i for i in range(20) if any(board(r['rows'])[i])), 6) + 1
tall = [view(r) for r in show]; fig, axes = plt.subplots(len(show), 2, figsize=(7, sum(.31 * t + .95 for t in tall)), squeeze=False, gridspec_kw=dict(height_ratios=[.31 * t + .95 for t in tall])); fig.subplots_adjust(hspace=0, wspace=.1, left=.03, right=.97, top=1, bottom=0)
for r, pair, t in zip(show, axes, tall):
    for ax, k, colour in zip(pair, ('ahead', 'behind'), (blue, orange)):
        b = board(r['rows']); new = landed(r['rows'], r[k], r['piece']); n = int(r[k].split(':')[1])
        for i in range(20 - t, 20):
            for j in range(10):
                c = colour if (i, j) in new else stack if b[i][j] else None
                ax.add_patch(Rectangle((j + .04, 19 - i + .04), .92, .92, fc=c or 'white', ec=grid if not c else 'none', lw=.8))
        ax.set(xlim=(-.1, 10.1), ylim=(-.4, t + 2.6), aspect='equal', anchor='S'); ax.axis('off')
        ax.text(5, t + 1.15, f"{r['lead']} Tetris{'es' if r['lead'] != '1' else ''} {k}" + (f" · clears {n}" if n else ''), ha='center', va='bottom', fontsize=13, color=ink, weight='bold'); ax.text(5, t + .25, f"{r['lines']} lines left · {100*float(r['chance_'+k]):.0f}% to win", ha='center', va='bottom', fontsize=10.5, color=soft)
fig.savefig(sys.argv[2], dpi=110)
