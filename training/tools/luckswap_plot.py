"""python3 tools/luckswap_plot.py OUT.png   push and perfect tens at each level of luck, the app's present network beside ten-ending-4 (results/luck/strengths/ten-ending-4/levels.csv). Bars are one standard error. On the right only the levels both played."""
import csv, sys, matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
plt.rcParams.update({'font.size': 10, 'text.color': '#191919', 'axes.labelcolor': '#666666', 'xtick.color': '#666666', 'ytick.color': '#666666', 'axes.edgecolor': '#cccccc'})
R = [{k: float(v) if v else None for k, v in r.items()} for r in csv.DictReader(open('results/luck/strengths/ten-ending-4/levels.csv'))]; R = [r for r in R if r['level'] > 0]; B = [r for r in R if r['old_hunts']]
f, (a, b) = plt.subplots(1, 2, figsize=(11, 4.4), dpi=200); O, N = '#257de0', '#f47230'
off = lambda r, w: 100 * r[w + '_push_err'] / r['push_wanted']
a.axhline(0, color='#999999', lw=1)
for q, w, c, n in ((B, 'old', O, "Today's network"), (R, 'new', N, 'New network')):
    a.errorbar([r['level'] for r in q], [r[w + '_off_percent'] for r in q], [off(r, w) for r in q], color=c, lw=2, marker='o', ms=5, elinewidth=1, label=n)
    b.errorbar([r['level'] for r in B], [r[w + '_tens'] for r in B], [r[w + '_tens_err'] for r in B], color=c, lw=2, marker='o', ms=5, elinewidth=1, label=n)
a.set_title('Luck dealt, % over or under what the level means'); b.set_title('Hunts that make a perfect ten, %')
for x in (a, b): x.set(xlabel='Level of luck', xticks=range(0, 21, 5)); x.spines[['top', 'right']].set_visible(False); x.grid(axis='y', color='#eeeeee'); x.set_axisbelow(True); x.legend(frameon=False)
f.tight_layout(); f.savefig(sys.argv[1])
