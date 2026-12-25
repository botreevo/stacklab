"""Plot tools/deepcurve.py's curve.csv: python3 tools/deepcurve_plot.py curve.csv OUT.svg. Standard library only. The error bars are of each player alone; paired differences are in the table."""
import csv, math, sys
R = {r[0]: (float(r[1]), float(r[2]), float(r[3])) for r in list(csv.reader(open(sys.argv[1])))[1:]}
KIND = {'greedy': 'none', 'near100': 'fast', 'near250c13': 'fast', 'near250c80': 'fast', 'ordinary': 'plain', 'ordinary4': 'plain', 'ordinary6': 'plain', 'record': 'close', 'close40': 'close', 'close160': 'close'}
C = {'none': ('#6b6b6b', 'No search'), 'fast': ('#0f8f6b', 'One piece ahead, two at close calls'), 'plain': ('#257de0', 'Two pieces ahead'), 'close': ('#f47230', 'Two pieces ahead, three at close calls')}
low = min(p for k, (_, p, _) in R.items() if k != 'greedy'); y0, y1 = 10 * math.floor((low - 4) / 10), 700; g = R['greedy']; off = g[1] < y0 # no search may be far below the rest: then it's told in words
W, H, L, Rt, T, B = 920, 600, 64, 40, 122, 68; x0, x1 = math.log(.04), math.log(6)
X = lambda u: L + (math.log(u) - x0) / (x1 - x0) * (W - L - Rt); Y = lambda p: H - B - (p - y0) / (y1 - y0) * (H - T - B)
o = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}" font-family="system-ui,sans-serif" font-size="13"><rect width="{W}" height="{H}" fill="#fff"/>']
def t(x, y, s, a='start', f='#666', z=13, w=400): o.append(f'<text x="{x:.1f}" y="{y:.1f}" text-anchor="{a}" fill="{f}" font-size="{z}" font-weight="{w}" stroke="#fff" stroke-width="4" paint-order="stroke">{s}</text>')
t(L, 30, 'Past 1 ms a move, more search gains nothing we can see: Tetrises at 10,000 pieces', f='#191919', z=18, w=600)
t(L, 52, 'Only the search changes, not the network. The same 512 races for every point, luck taken out. Bars are one standard error.'); x = L
for c, n in C.values(): o.append(f'<circle cx="{x+6}" cy="75" r="6" fill="{c}"/>'); t(x + 18, 79.5, n); x += 18 + len(n) * 6.5 + 22
for p in range(y0, y1 + 1, 5 if y1 - y0 <= 50 else 10): o.append(f'<line x1="{L}" x2="{W-Rt}" y1="{Y(p):.1f}" y2="{Y(p):.1f}" stroke="#e7e7e7"/>'); t(L - 8, Y(p) + 4.5, str(p), 'end')
for u in (.05, .1, .2, .5, 1, 2, 5): t(X(u), H - B + 20, f'{u:g}', 'middle')
t((L + W - Rt) / 2, H - 18, 'Milliseconds a move (log scale)', 'middle'); t(L, T - 12, 'Tetrises a race (the most is 1,000)')
for k in ('fast', 'plain', 'close'): o.append(f'<polyline fill="none" stroke="{C[k][0]}" stroke-width="2" points="' + ' '.join(f'{X(u):.1f},{Y(p):.1f}' for u, p, _ in sorted(v for n, v in R.items() if KIND[n] == k)) + '"/>')
for n, (u, p, e) in R.items():
    c = C[KIND[n]][0]
    if n == 'greedy' and off: o.append(f'<path d="M{X(u)-6:.1f} {H-B-16} h12 l-6 11z" fill="{c}"/>'); t(X(u) + 12, H - B - 6, f'{p:.0f}, below the chart', f='#191919', w=600); continue
    o.append(f'<line x1="{X(u):.1f}" x2="{X(u):.1f}" y1="{Y(p-e):.1f}" y2="{Y(p+e):.1f}" stroke="{c}" stroke-width="2"/><circle cx="{X(u):.1f}" cy="{Y(p):.1f}" r="5" fill="{c}" stroke="#fff" stroke-width="2"/>')
    under = KIND[n] == 'plain'; t(X(u), Y(p - e) + 17 if under else Y(p + e) - 8, f'{p:.1f}' + (' record player' if n == 'record' else ''), 'middle', '#191919', 13, 600)
o.append('</svg>'); open(sys.argv[2], 'w').write('\n'.join(o))
