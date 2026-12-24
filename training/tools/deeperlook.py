"""Read a deeper look's judged choices: python3 tools/deeperlook.py WORK DEPTH KIND     see tools/deeperlook.sh and PLAN.md"""
import glob, os, sys
import numpy as np
W, D, K = sys.argv[1:4]; gain, plain, gap, band, file, changed, us = [], [], [], [], [], [], []
for i, f in enumerate(sorted(glob.glob(f'{W}/far{D}/{K}-*.csv'))):
    v = np.genfromtxt(f.replace('.csv', '.values'), delimiter=',', names=True); a = np.genfromtxt(f, delimiter=',', names=True, ndmin=1); g, p = np.zeros(len(v)), np.zeros(len(v))
    e = f.replace('.csv', '.extra')
    if a.size and os.path.exists(e):  # more playouts on the boards with the most to lose, tools/deeperlook.sh's extra: all of them pooled
        x = np.genfromtxt(e, delimiter=',', names=True, ndmin=1)
        if x.size:
            at = np.searchsorted(a['position'], x['position']); assert (a['position'][at] == x['position']).all()
            for k in ('luckless', 'plain'): a[k][at] = (a[k][at] * a['rounds'][at] + x[k] * x['rounds']) / (a['rounds'][at] + x['rounds'])
    if a.size: g[a['position'].astype(int)] = a['luckless']; p[a['position'].astype(int)] = a['plain']
    two = np.stack([v['two1'], v['two2'], v['two3']], 1); n = v['landings'][:, None]; two = np.where(np.arange(3) < n, two, -np.inf); s = np.sort(two, 1)
    row = np.arange(len(v)); far = two[row, v['taken_far'].astype(int)]; ch = v['taken_two'] != v['taken_far']
    # the gap that matters for asking the question is to the nearest rival; for a changed choice, to the landing taken in the end
    gain.append(g); plain.append(p); gap.append(np.stack([s[:, 2] - s[:, 1], s[:, 2] - far], 1)); band.append(v['band']); file.append(np.full(len(v), i)); changed.append(ch); us.append(np.stack([v['us_two'], v['us_far']], 1))
gain, plain, gap, band, file, changed, us = map(np.concatenate, (gain, plain, gap, band, file, changed, us)); files = file.max() + 1
def err(x, f=file):
    by = np.array([x[f == i].mean() for i in np.unique(f)]); return max(x.std(ddof=1) / len(x) ** .5, by.std(ddof=1) / len(by) ** .5)
q = np.sort((gain - gain.mean()) ** 2)[::-1]; share = q[:10].sum() / q.sum()
print(f'{K}, {D} ahead: {len(gain)} positions in {files} files, {100 * changed.mean():.2f}% changed; ten largest positions hold {100 * share:.0f}% of the variance{" -- UNSETTLED" if share > .5 else ""}')
print(f'gain in 10,000 moves, luck out: {1e4 * gain.mean():+.2f} +/- {1e4 * err(gain):.2f}; with luck {1e4 * plain.mean():+.2f} +/- {1e4 * err(plain):.2f}; time {us[:, 0].mean() / 1e3:.2f} ms for two ahead, {us[:, 1].mean() / 1e3:.2f} more for {D}')
print('by what the board stands to lose:', ', '.join(f'band {int(b)}: {100 * (band == b).mean():.1f}% of boards, {1e4 * (gain * (band == b)).mean():+.2f} +/- {1e4 * err(gain * (band == b)):.2f}' for b in np.unique(band)))
odd = file % 2 == 1
for lim in (10, 20, 40, 80, 160, np.inf):
    g = gain * (gap[:, 1] < lim); ask = gap[:, 0] < lim
    print(f'gap under {lim}: asked {100 * ask.mean():.0f}% of moves; odd files {1e4 * g[odd].mean():+.2f} +/- {1e4 * err(g[odd], file[odd]):.2f}, even {1e4 * g[~odd].mean():+.2f} +/- {1e4 * err(g[~odd], file[~odd]):.2f}')
