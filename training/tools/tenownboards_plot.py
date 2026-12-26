"""python3 tools/tenownboards_plot.py OUT.png   what a board is worth when one line plays on over the other, by the depth of a gap beside the well and whether it's roofed over (results/tens/own-boards-gaps.csv)"""
import csv, sys, matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
plt.rcParams.update({'font.size': 10, 'text.color': '#191919', 'axes.labelcolor': '#666666', 'xtick.color': '#666666', 'ytick.color': '#666666', 'axes.edgecolor': '#cccccc'})
f, (a, b) = plt.subplots(1, 2, figsize=(10.5, 4.4), width_ratios=[1, 2], dpi=200)
B = ['......###.', '#.######..', '########..', '########..', '########..', '#########.', '#########.'] # position 2199, landing 1, in the new list
for y, r in enumerate(B[::-1]):
    for x, c in enumerate(r):
        if c == '#': a.add_patch(plt.Rectangle((x + .04, y + .04), .92, .92, color='#a9b0b8'))
        elif x == 8 and 2 <= y <= 5: a.add_patch(plt.Rectangle((x + .04, y + .04), .92, .92, color='#fdd9c4'))
a.add_patch(plt.Rectangle((0, 0), 10, 9, fill=False, ec='#cccccc')); a.set(xlim=(-.1, 10.1), ylim=(-.1, 9.1), aspect='equal', title='A board with 47 pieces left'); a.axis('off')
a.text(5, -.5, 'the shaded hole is roofed over, open to the well\nworth 2.1 times as much if rows 8 plays on\nas if d1 does', ha='center', va='top', color='#666666', fontsize=9)
R = list(csv.reader(open('results/tens/own-boards-gaps.csv')))[1:]
for k, c, n, o in (('0', '#257de0', 'open above', -.05), ('1', '#f47230', 'roofed over', .05)):
    x = [r for r in R if r[0] == 'new' and r[2] == k]; b.errorbar([int(r[1]) + o for r in x], [float(r[4]) for r in x], [float(r[5]) for r in x], fmt='o-', ms=7, lw=2, color=c, label=n)
b.axhline(1, color='#999999', lw=1); b.set(ylim=(.7, 3.3), xticks=range(5), xlabel='full rows but for the well and the column beside it', title='Worth when rows 8 plays on, over when d1 does (1 = usual, ± 1 error)'); b.legend(frameon=False, loc='upper left')
b.spines[['top', 'right']].set_visible(False); b.grid(axis='y', color='#eeeeee'); b.set_axisbelow(True); [x.title.set_fontsize(11) for x in (a, b)]; f.tight_layout(); f.savefig(sys.argv[1])
