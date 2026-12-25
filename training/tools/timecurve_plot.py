"""Plot tools/timecurve.py's CSV: python3 tools/timecurve_plot.py curve.csv OUT.svg. Standard library only."""
import csv, math, sys
R = {r['name']: (float(r['ms_a_move']), float(r['tetrises']), float(r['error'])) for r in csv.DictReader(open(sys.argv[1]))}
W, H, L, Rt, T, B = 920, 600, 64, 60, 122, 68; x0, x1 = math.log(.03), math.log(130); y0, y1 = 23.4, 24.8
X = lambda u: L + (math.log(u) - x0) / (x1 - x0) * (W - L - Rt); Y = lambda p: H - B - (p - y0) / (y1 - y0) * (H - T - B)
o = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}" font-family="system-ui,sans-serif" font-size="13"><rect width="{W}" height="{H}" fill="#fff"/>']
def t(x, y, s, a='start', f='#666', z=13, w=400): o.append(f'<text x="{x:.1f}" y="{y:.1f}" text-anchor="{a}" fill="{f}" font-size="{z}" font-weight="{w}" stroke="#fff" stroke-width="4" paint-order="stroke">{s}</text>')
t(L, 30, 'Past 1 ms a move, more time buys little: Tetrises at 340 pieces', f='#191919', z=18, w=600)
t(L, 52, 'The same 1,024 races for every point, luck of the pieces taken out. Bars are one standard error. One job at a time on one core.')
kind = lambda k: 'fast' if k[:4] == 'fast' else 'look' if k == 'look' else 'plain'
C = {'fast': ('#0f8f6b', 'Taught to play fast'), 'plain': ('#257de0', 'Record player, ordinary search'), 'look': ('#f47230', 'Record player, looks four pieces ahead at close calls')}; x = L
for c, n in C.values(): o.append(f'<circle cx="{x+6}" cy="75" r="6" fill="{c}"/>'); t(x + 18, 79.5, n); x += 18 + len(n) * 6.7 + 24
for i in range(8): p = y0 + i * .2; o.append(f'<line x1="{L}" x2="{W-Rt}" y1="{Y(p):.1f}" y2="{Y(p):.1f}" stroke="#e7e7e7"/>'); t(L - 8, Y(p) + 4.5, f'{p:.1f}', 'end')
for u in (.05, .1, .2, .5, 1, 2, 5, 10, 20, 50, 100): t(X(u), H - B + 20, f'{u:g}', 'middle')
t((L + W - Rt) / 2, H - 18, 'Milliseconds a move (log scale)', 'middle'); t(L, T - 12, 'Tetrises a race (the most is 34)')
for g in ('fast', 'plain'): o.append(f'<polyline fill="none" stroke="{C[g][0]}" stroke-width="2" points="' + ' '.join(f'{X(v[0]):.1f},{Y(v[1]):.1f}' for v in sorted(v for k, v in R.items() if kind(k) == g)) + '"/>')
for k, (u, p, e) in R.items():
    c = C[kind(k)][0]; o.append(f'<line x1="{X(u):.1f}" x2="{X(u):.1f}" y1="{Y(p-e):.1f}" y2="{Y(p+e):.1f}" stroke="{c}" stroke-width="2"/><circle cx="{X(u):.1f}" cy="{Y(p):.1f}" r="5" fill="{c}" stroke="#fff" stroke-width="2"/>')
    if kind(k) == 'fast': t(X(u) + 11, Y(p) + 5, f'{p:.2f}', 'start', '#191919', 13, 600)
    else: t(X(u), Y(p - e) + 18 if k != 'look' else Y(p + e) - 9, f'{p:.2f}', 'middle', '#191919', 13, 600)
u, p, e = R['usual']; t(X(u), Y(p + e) - 9, 'usual setting', 'middle')
o.append('</svg>'); open(sys.argv[2], 'w').write('\n'.join(o))
