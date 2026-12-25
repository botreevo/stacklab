"""The price on dying through three lengths of falling learning rate, from the training logs.  usage: finish_plot.py OUT.png"""
import csv, sys
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt

runs = [('from 14,625 (present)', 14625, 'results/tetris-larger-steady40-log-61-short.csv', '#257de0'),
        ('from 9,750', 9750, 'results/endless-finish/log-61-from-9750.csv', '#f47230'),
        ('from 4,000', 4000, 'results/endless-finish/log-61-from-4000.csv', '#00b894')]
plt.rcParams.update({'font.family': 'sans-serif', 'font.size': 11})
fig, ax = plt.subplots(figsize=(9, 5), dpi=200, facecolor='#ffffff')
for name, falls, path, colour in runs:
    rows = [(int(r['update']), float(r['price_tetrises']) / 1e6) for r in csv.DictReader(open(path))]
    rows = [r for r in rows if r[0] >= 4000]
    ax.plot(*zip(*rows), color=colour, lw=2, solid_capstyle='round')
    at = dict(rows)[falls] if falls in dict(rows) else sum(dict(rows)[falls // 100 * 100 + k] for k in (0, 100)) / 2
    ax.plot(falls, at, 'o', ms=9, color=colour, mec='#ffffff', mew=2, zorder=5, clip_on=False)
    ax.annotate(name, (19500, rows[-1][1]), xytext=(8, 0), textcoords='offset points', va='center', color='#191919')
    ax.plot(19500, rows[-1][1], 'o', ms=5, color=colour, zorder=5)
ax.set_xlim(3600, 19700); ax.set_ylim(0, 3.25); ax.set_xticks([4000, 8000, 12000, 16000, 19500], ['4,000', '8,000', '12,000', '16,000', '19,500'])
ax.set_yticks([0, 1, 2, 3], ['0', '1M', '2M', '3M']); ax.grid(axis='y', color='#e7e7e7', lw=.8); ax.set_axisbelow(True)
for s in ('top', 'right', 'left'): ax.spines[s].set_visible(False)
ax.spines['bottom'].set_color('#e7e7e7'); ax.tick_params(length=0, pad=8, colors='#666666'); ax.set_xlabel('Training updates', color='#666666')
fig.text(.065, .945, 'With a longer fall the price climbs as fast, but peaks lower', fontsize=14, weight='bold', color='#191919')
fig.text(.065, .895, 'What a life is worth in training, in Tetrises. The large dot marks where each learning rate starts to fall.', color='#666666')
fig.subplots_adjust(left=.065, right=.73, top=.85, bottom=.12); fig.savefig(sys.argv[1])
