"""python3 tools/tenroofs_plot.py OUT.png   the slide under a roof in one game of rows 8 (deal 50,002,261), and how much of each network's perfect tens passes through such a board (results/tens/roof-share*.csv)"""
import csv, sys, matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
plt.rcParams.update({'font.size': 10, 'text.color': '#191919', 'axes.labelcolor': '#666666', 'xtick.color': '#666666', 'ytick.color': '#191919', 'axes.edgecolor': '#cccccc'})
G = [('A tall gap beside the well', '....###... ...#####.. ########.. ########.. ########.. ########.. ########.. #########. #########. #########. #########.', ''),
     ('An L closes it over', '....#####. ...######. #########. ########.. ########.. ########.. ########.. #########. #########. #########. #########.', 'roof'),
     ('One Tetris later: an I drops\ndown the well and slides under', '..#....... .##.....#. #####.###. #########. #########. #########. #########. #########. #########. #########. #########.', 'slid')]
f = plt.figure(figsize=(12, 4.6), dpi=200); g = f.add_gridspec(1, 4, width_ratios=[1, 1, 1, 1.5])
for i, (t, b, w) in enumerate(G):
    a = f.add_subplot(g[i]); R = b.split()[::-1]; a.set(xlim=(-.1, 10.1), ylim=(-.1, 13.1), aspect='equal'); a.set_title(t, fontsize=10.5); a.axis('off'); a.add_patch(plt.Rectangle((0, 0), 10, 13, fill=False, ec='#cccccc'))
    for y, r in enumerate(R):
        for x, c in enumerate(r):
            hole = x == 8 and i < 2 and 4 <= y <= 7
            if c == '#': a.add_patch(plt.Rectangle((x + .04, y + .04), .92, .92, color='#f47230' if i == 2 and x == 8 and y < 4 else '#a9b0b8'))
            elif hole: a.add_patch(plt.Rectangle((x + .04, y + .04), .92, .92, color='#fdd9c4'))
a = f.add_subplot(g[3]); N = {'d1': 'd1', 'rows7': 'rows 7', 'rows8': 'rows 8', 'cols7': 'columns 7', 'cols8': 'columns 8', 'e3': 'ten-ending-3', 'e4': 'ten-ending-4'}
P = [r for p in ('', '-61m') for r in list(csv.reader(open(f'results/tens/roof-share{p}.csv')))[1:] if r[0] in N]; old = lambda k: k in ('d1', 'e3')
P.sort(key=lambda r: not old(r[0]))
for y, r in enumerate(P[::-1]): v, e = float(r[3]), float(r[4]); a.barh(y, v, .6, color='#257de0' if old(r[0]) else '#f47230', xerr=e, error_kw=dict(ecolor='#666666', lw=1)); a.text(v + e + .8, y, f'{v:.0f}%', va='center')
a.set(yticks=range(len(P)), yticklabels=[N[r[0]] for r in P[::-1]], xlim=(0, 42)); a.set_title('Share of perfect tens that pass\nthrough such a board', fontsize=10.5); a.spines[['top', 'right', 'left']].set_visible(False); a.tick_params(axis='y', length=0)
f.tight_layout(); f.savefig(sys.argv[1])
