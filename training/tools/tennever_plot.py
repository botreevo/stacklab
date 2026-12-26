"""python3 tools/tennever_plot.py OUT.png   training and play of the runs that never give a game up, from results/tens/never-give-up*.csv"""
import csv, sys, matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
R = 'results/tens/never-give-up'; C = {'plain': '#257de0', 'never': '#f47230'}; N = {'plain': 'ordinary: gives hopeless games up', 'never': 'never gives a game up'}
plt.rcParams.update({'font.size': 10, 'text.color': '#191919', 'axes.labelcolor': '#666666', 'xtick.color': '#666666', 'ytick.color': '#666666', 'axes.edgecolor': '#cccccc'})
f, (a, b) = plt.subplots(1, 2, figsize=(11, 4.4), width_ratios=[1.5, 1], dpi=200); D = {}
for r in csv.DictReader(open(R + '-breaks.csv')): D.setdefault(r['run'], []).append((int(r['from_update']) / 1000, int(r['live_endings'])))
for k in sorted(D, reverse=True): a.plot(*zip(*D[k]), color=C[k[:5]], lw=1.1, label=N[k[:5]] if k.endswith('301') else None, zorder=2 + (k[0] == 'n'))
a.set(ylim=(0, 1250), xlim=(0, 44), xlabel='thousand updates', title='In training: live endings reached, each 100 updates'); a.legend(frameon=False, loc='lower left')
P = {r[0]: (float(r[2]), float(r[3])) for r in list(csv.reader(open(R + '-scores.csv')))[1:]}
b.axhline(P['d1'][0], color='#999999', lw=1); b.text(-.45, P['d1'][0] - .0005, 'the network all start from', ha='left', va='top', color='#666666', fontsize=9)
for j, k in enumerate(C):
    for i in range(4): m, e = P[f'{k}30{i + 1}']; b.errorbar(i + (j - .5) * .24, m, e, fmt='o', ms=7, color=C[k], lw=2)
b.set(xticks=range(4), xticklabels=[f'seed 30{i}' for i in (1, 2, 3, 4)], xlim=(-.5, 3.5), ylim=(1.11, 1.18), title='In play with search: perfect tens, %, ± 1 error'); b.set_xlabel('20,000 games each, same deals')
for x in (a, b): x.spines[['top', 'right']].set_visible(False); x.grid(axis='y', color='#eeeeee'); x.set_axisbelow(True); x.title.set_fontsize(11)
f.tight_layout(); f.savefig(sys.argv[1])
