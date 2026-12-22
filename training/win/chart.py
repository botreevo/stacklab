"""The forecast's calibration, and two whole games seen through it. python3 chart.py NET.pt JUDGED.csv RECORDS OUT.png
The games are the first in RECORDS that clears 130 lines and the first that tops out, whatever they look like."""
import csv, sys, numpy as np, torch, matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
import total as T
net = T.Total(); net.load_state_dict(torch.load(sys.argv[1])); d = np.fromfile(sys.argv[3], T.RECORD); d = d[d['damaged'] == 0]
blue, orange, ink, soft, grid = '#257de0', '#f47230', '#191919', '#666666', '#e7e7e7'
plt.rcParams.update({'font.size': 15, 'text.color': ink, 'axes.edgecolor': grid, 'axes.labelcolor': soft, 'xtick.color': soft, 'ytick.color': soft, 'font.family': 'DejaVu Sans'})
fig, ax = plt.subplots(3, 1, figsize=(8, 16.5)); fig.subplots_adjust(hspace=.42, left=.15, right=.95, top=.93, bottom=.05)
rows = {r['group']: r for r in csv.DictReader(open(sys.argv[2]))}; q = [5, 10, 25, 50, 75, 90, 95]; a = ax[0]
a.plot([0, 100], [0, 100], color=soft, lw=1.2, ls=(0, (4, 4)))
a.plot(q, [float(rows['all'][f'below_{x}']) for x in q], 'o', ms=13, color=blue, mec='white', mew=2, label='All 30,000 fresh games')
a.plot(q, [float(rows['10-200 holes'][f'below_{x}']) for x in q], 'D', ms=7, color=orange, mec='white', mew=1, label='Messy boards (10+ holes)')
a.set(xlabel='Forecast: chance of scoring below a mark (%)', ylabel='How often it happened (%)', xlim=(0, 100), ylim=(0, 100)); a.legend(frameon=False, loc='upper left')
a.set_title('The forecast is right as often as it says', loc='left', fontsize=17, weight='bold', pad=12)
ids = list(dict.fromkeys(d['game'])); first = lambda t: next(g for g in ids if d['topped'][d['game'] == g][0] == t)
for a, top, name in ((ax[1], 0, 'A game that finished'), (ax[2], 1, 'A game that topped out')):
    g = d[d['game'] == first(top)]; g = g[np.argsort(g['piece'])]; final = g['points'][0]; assert g['piece'][0] == 0; sofar = final - g['points']
    p = T.chances(net, g); c = np.concatenate([np.zeros((len(g), 1)), np.cumsum(p, 1)], 1); width = T.most(g['lines'].astype(int)) / T.BINS
    at = lambda x: np.array([np.interp(x, c[i], np.arange(T.BINS + 1)) * width[i] + sofar[i] for i in range(len(g))]) / 1000
    x = 130 - g['lines'].astype(int); a.fill_between(x, at(.1), at(.9), color=blue, alpha=.2, lw=0); a.plot(x, at(.5), color=blue, lw=2, marker='o', ms=6); a.plot(x, sofar / 1000, color=orange, lw=2, marker='o', ms=6)
    a.axhline(final / 1000, color=ink, lw=1.2, ls=(0, (4, 4))); a.text(1, final / 1000 + .5, f'final score {final:,}', va='bottom', fontsize=13)
    a.set(xlim=(0, 130), ylim=(0, 40), xlabel='Lines cleared', ylabel='Points (thousands)'); a.set_title(name, loc='left', fontsize=17, weight='bold', pad=12)
    a.plot([], [], color=blue, lw=2, label='Forecast final score, middle'); a.fill_between([], [], [], color=blue, alpha=.2, label='8 games in 10 end in here'); a.plot([], [], color=orange, lw=2, label='Score so far'); a.legend(frameon=False, loc='lower right' if not top else 'upper right', fontsize=12)
for a in ax: a.grid(color=grid, lw=.8); a.set_axisbelow(True); [a.spines[s].set_visible(False) for s in ('top', 'right')]; a.tick_params(length=0)
fig.savefig(sys.argv[4], dpi=110)
