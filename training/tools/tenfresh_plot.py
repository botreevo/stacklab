"""python3 tools/tenfresh_plot.py OUT.png   perfect tens with search against updates, for the from-scratch recipe's six seeds, from results/tens/from-scratch-fresh-seeds.csv and from-scratch-search.csv. Run from training/"""
import csv, re, sys, matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt, numpy as np
P = {}
for r in csv.reader(open('results/tens/from-scratch-fresh-seeds.csv')):
    m = re.fullmatch(r'seed (\d+)', r[2])
    if m: P.setdefault(int(m[1]), []).append((int(r[0]) / 1000, float(r[3])))
    if r[2] == 'd1': d1 = float(r[3])
for r in csv.reader(open('results/tens/from-scratch-search.csv')):
    m = re.fullmatch(r'rows only seed ([78]) at \d+ core-hours \((\d+)\)', r[0])
    if m: P.setdefault(int(m[1]), []).append((133 if m[2] == '134000' else int(m[2]) / 1000, float(r[2])))
plt.rcParams.update({'font.size': 10, 'text.color': '#191919', 'axes.labelcolor': '#666666', 'xtick.color': '#666666', 'ytick.color': '#666666', 'axes.edgecolor': '#cccccc'})
f, a = plt.subplots(figsize=(8, 4.6), dpi=200)
a.axhline(d1, color='#999999', lw=1); a.text(296, d1 - .0012, 'd1, the best earlier network', ha='right', va='top', color='#666666', fontsize=9)
for seeds, colour, name, dy in ((9, 10, 11, 12), '#257de0', 'fresh seeds 9 to 12', -.011), ((7, 8), '#f47230', 'seeds 7 and 8, which chose the recipe', .014):
    for s in seeds: a.plot(*zip(*sorted(P[s])), 'o-', color=colour, lw=.8, ms=3.5, alpha=.4, mec='none')
    x = sorted(P[seeds[0]]); y = np.mean([[v for _, v in sorted(P[s])] for s in seeds], 0); a.plot([u for u, _ in x], y, 'o-', color=colour, lw=2.4, ms=7)
    a.annotate(name + ', mean', (x[-1][0], y[-1]), xytext=(x[-1][0] + (4 if len(seeds) == 4 else 10), y[-1] + dy), color=colour, ha='left' if len(seeds) == 4 else 'right', fontsize=10, va='center')
a.set(xlim=(40, 300), ylim=(1.10, 1.215), xlabel='thousand updates of tens (core-hours on the machine of seeds 9 to 12)', title='Perfect tens with search, %, by training from random weights'); a.title.set_fontsize(11)
t = [60, 106, 133, 221, 281]; a.set_xticks(t, [f'{u}\n({(u * 1000 * .1585 + 1040) / 3600:.1f} h)' for u in t])
a.spines[['top', 'right']].set_visible(False); a.grid(axis='y', color='#eeeeee'); a.set_axisbelow(True); f.tight_layout(); f.savefig(sys.argv[1])
