"""Plot tools/timecurve.py's CSV: python3 tools/timecurve_plot.py curve.csv OUT.svg [NOTE]. Standard library only. Room is left below 0.2 ms for faster players."""
import csv, math, sys
R = {r['name']: (float(r['ms_a_move']), float(r['tetrises']), float(r['error']), r['tetris_rate']) for r in csv.DictReader(open(sys.argv[1]))}
W, H, L, Rt, T, B = 920, 560, 64, 60, 108, 68; x0, x1 = math.log(.015), math.log(130); y0, y1 = 23.8, 24.8
X = lambda u: L + (math.log(u) - x0) / (x1 - x0) * (W - L - Rt); Y = lambda p: H - B - (p - y0) / (y1 - y0) * (H - T - B)
o = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}" font-family="system-ui,sans-serif" font-size="13"><rect width="{W}" height="{H}" fill="#fff"/>']
def t(x, y, s, a='start', f='#666', z=13, w=400): o.append(f'<text x="{x:.1f}" y="{y:.1f}" text-anchor="{a}" fill="{f}" font-size="{z}" font-weight="{w}" stroke="#fff" stroke-width="4" paint-order="stroke">{s}</text>')
t(L, 30, 'More time a move buys little: Tetrises against time at 340 pieces', f='#191919', z=18, w=600)
t(L, 52, 'The same 1,024 races for every point, luck of the pieces taken out. Bars are one standard error.')
t(L, 72, sys.argv[3] if len(sys.argv) > 3 else 'Time is one job at a time on one core.')
for i in range(6): p = y0 + i * .2; o.append(f'<line x1="{L}" x2="{W-Rt}" y1="{Y(p):.1f}" y2="{Y(p):.1f}" stroke="#e7e7e7"/>'); t(L - 8, Y(p) + 4.5, f'{p:.1f}', 'end')
for u in (.02, .05, .1, .2, .5, 1, 2, 5, 10, 20, 50, 100): t(X(u), H - B + 20, f'{u:g}', 'middle')
t((L + W - Rt) / 2, H - 18, 'Milliseconds a move (log scale)', 'middle'); t(L, T - 10, 'Tetrises a race (the most is 34)')
q = sorted(v for k, v in R.items() if k != 'look'); C = {0: '#257de0', 1: '#f47230'}
o.append(f'<polyline fill="none" stroke="{C[0]}" stroke-width="2" points="' + ' '.join(f'{X(v[0]):.1f},{Y(v[1]):.1f}' for v in q) + '"/>')
for k, (u, p, e, r) in R.items():
    c = C[k == 'look']; o.append(f'<line x1="{X(u):.1f}" x2="{X(u):.1f}" y1="{Y(p-e):.1f}" y2="{Y(p+e):.1f}" stroke="{c}" stroke-width="2"/><circle cx="{X(u):.1f}" cy="{Y(p):.1f}" r="5" fill="{c}" stroke="#fff" stroke-width="2"/>')
    t(X(u), Y(p - e if k != 'look' else p + e) + (18 if k != 'look' else -9), f'{p:.2f}', 'middle', '#191919', 13, 600)
u, p, e, r = R['look']; t(X(u), Y(p + e) - 27, 'looks four pieces ahead', 'middle')
u, p, e, r = R['usual']; t(X(u), Y(p + e) - 9, "today's record", 'middle')
u, p, e, r = q[0]; t(X(u) - 12, Y(p) + 4, 'ordinary search', 'end', '#666')
o.append('</svg>'); open(sys.argv[2], 'w').write('\n'.join(o))
