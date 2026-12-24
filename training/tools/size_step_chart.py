"""Tetrises against weights, taught and untaught, at 40 us and 1 ms (PLAN.md, "What teaching adds at each size"): python3 tools/size_step_chart.py [WORK13342 SMALLRACES]
With the two folders it first packs the 13,342 pair's races into results/size-step/13342-races.csv.gz: about 1 ms from tools/size_13342.sh, 40 us from tools/small_step.sh. Writes results/size-step/points.csv and chart.svg."""
import csv, gzip, math, os, sys
import numpy as np
R = 'results/size-step/'; H = 'player,us,price,block,race,nes_points,topped,tetrises,lines,luck_points'.split(',')
if len(sys.argv) > 2:
    d, m = sys.argv[1:3]; q = dict(l.split() for l in open(d + '/prices')); f = gzip.open(R + '13342-races.csv.gz', 'wt', newline=''); w = csv.writer(f); w.writerow(H)
    for n, t, p, g in (('a', 40, '.25', m + '/start-'), ('a1e-3', 40, '.27', m + '/more-2-'), ('a', 1000, q['start'], d + '/race/start-'), ('a1e-3', 1000, q['more-2'], d + '/race/more-2-')):
        for b in range(16):
            for x, y in zip(csv.DictReader(open(f'{g}{b}.csv')), csv.DictReader(open(f'{g}{b}.luck.csv')), strict=True):
                assert (x['block'], x['race'], x['tetrises']) == (y['block'], y['race'], y['tetrises']); w.writerow((n, t, p, x['block'], x['race'], x['nes'], x['topped'], x['tetrises'], x['lines'], y['luck']))
    f.close()
def less(v): # Tetrises less luck, at a slope from the other half, as tools/luck.py
    t, l = np.array(v).T; z = np.empty(len(t)); s = [np.polyfit(l[i::2], t[i::2], 1)[0] for i in (0, 1)]
    for i in (0, 1): z[i::2] = t[i::2] - s[1 - i] * l[i::2]
    return z
Z = {}
for size in (1001, 4245, 13342, 32809):
    g = {}
    for r in csv.DictReader(gzip.open(f'{R}{size}-races.csv.gz', 'rt')): g.setdefault((r['player'], int(r['us'])), {})[int(r['block']), int(r['race'])] = float(r['tetrises']), float(r['luck_points'])
    for (n, t), v in g.items():
        if '3e-4' in n: continue
        assert len(v) == 4096; Z.setdefault((size, 'taught' if '1e-3' in n else 'untaught', t), []).append(less([v[k] for k in sorted(v)]))
g = {}
for r in csv.DictReader(gzip.open('results/speed-curve/races.csv.gz', 'rt')):
    if r['who'] == 'rec' and r['kept'] == '.8' and r['price'] in ('1', '.001') and int(r['block']) < 16: g.setdefault(40 if r['price'] == '1' else 1000, {})[int(r['block']), int(r['race'])] = float(r['tetrises']), float(r['luck'])
for t, v in g.items(): assert len(v) == 4096; Z[51898, 'record', t] = [less([v[k] for k in sorted(v)])]
P = {}
with open(R + 'points.csv', 'w') as f:
    w = csv.writer(f); w.writerow('weights,network,us,tetrises_less_luck,se,starts,each'.split(','))
    for (size, k, t), v in sorted(Z.items()): m = np.mean(v, 0); P[size, k, t] = m.mean(), [x.mean() for x in v]; w.writerow((size, k, t, f'{m.mean():.3f}', f'{m.std(ddof=1) / 64:.3f}', len(v), ' '.join(f'{x.mean():.3f}' for x in v)))
    for t in (40, 1000): e = np.mean(Z[13342, 'taught', t], 0) - np.mean(Z[13342, 'untaught', t], 0); print(f'13,342 at {t} us: taught less start {e.mean():+.3f} +/- {e.std(ddof=1) / 64:.3f}; taught less record {(Z[13342, "taught", t][0] - Z[51898, "record", t][0]).mean():+.3f}')
W, G, L, Q, T, B = 920, 600, 64, 150, 132, 64; x0, x1, y0, y1 = math.log(800), math.log(64000), 18, 25
X = lambda u: L + (math.log(u) - x0) / (x1 - x0) * (W - L - Q); Y = lambda p: G - B - (p - y0) / (y1 - y0) * (G - T - B)
o = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{G}" viewBox="0 0 {W} {G}" font-family="system-ui,sans-serif" font-size="13"><rect width="{W}" height="{G}" fill="#fff"/>']
s = lambda x, y, z, a='start', f='#666', h=13, w=400: o.append(f'<text x="{x:.1f}" y="{y:.1f}" text-anchor="{a}" fill="{f}" font-size="{h}" font-weight="{w}" stroke="#fff" stroke-width="4" paint-order="stroke">{z}</text>')
C = {1000: '#257de0', 40: '#f47230'}
def line(k, t, q): o.append(f'<polyline fill="none" stroke="{C[t]}" stroke-width="2" stroke-linejoin="round"{"" if k == "taught" else " stroke-dasharray=%s5 4%s" % (chr(34), chr(34))} points="' + ' '.join(f'{x:.1f},{y:.1f}' for x, y in q) + '"/>')
def dot(k, t, x, y): o.append({'taught': f'<circle cx="{x:.1f}" cy="{y:.1f}" r="5.5" fill="{C[t]}" stroke="#fff" stroke-width="2"/>', 'untaught': f'<circle cx="{x:.1f}" cy="{y:.1f}" r="4.5" fill="#fff" stroke="{C[t]}" stroke-width="2"/>', 'record': f'<path d="M{x:.1f} {y - 8:.1f}l8 8l-8 8l-8 -8z" fill="{C[t]}" stroke="#fff" stroke-width="2"/>'}[k])
s(L, 30, 'What teaching adds to networks of each size', 'start', '#191919', 18, 600)
s(L, 52, '340-piece races, luck of the pieces taken out. Taught by the record network’s search. 4,096 races a network and time.')
s(L, 70, 'Lines join the average of two networks a size (one at 13,342); the small dots are each network.')
x = L
for t, k, n in ((1000, 'taught', '1 ms a move, taught'), (1000, 'untaught', '1 ms, untaught'), (40, 'taught', '40 µs, taught'), (40, 'untaught', '40 µs, untaught')):
    line(k, t, ((x, 94), (x + 28, 94))); dot(k, t, x + 14, 94); s(x + 36, 98.5, n); x += 36 + len(n) * 6.9 + 20
for p in range(18, 26): o.append(f'<line x1="{L}" x2="{W - Q}" y1="{Y(p):.1f}" y2="{Y(p):.1f}" stroke="#e7e7e7"/>'); s(L - 8, Y(p) + 4.5, str(p), 'end')
for u in (1001, 4245, 13342, 32809, 51898): s(X(u), G - B + 20, f'{u:,}', 'middle')
s((L + W - Q) / 2, G - 16, 'Weights in the network (log scale)', 'middle'); s(L, T - 8, 'Tetrises in 340 pieces (the maximum is 34)')
for t in (1000, 40):
    for k in ('untaught', 'taught'):
        q = [(u, P[u, k, t]) for u in (1001, 4245, 13342, 32809)]; line(k, t, [(X(u), Y(p)) for u, (p, _) in q])
        for u, (p, each) in q:
            if len(each) > 1:
                for e in each: o.append(f'<circle cx="{X(u) + (9 if k == "taught" else -9):.1f}" cy="{Y(e):.1f}" r="2.5" fill="{C[t]}" fill-opacity="{1 if k == "taught" else .45}"/>')
            dot(k, t, X(u), Y(p))
    p = P[51898, 'record', t][0]; dot('record', t, X(51898), Y(p)); s(X(51898) + 14, Y(p) - 2, 'Record network', 'start', '#191919'); s(X(51898) + 14, Y(p) + 14, '1 ms' if t == 1000 else '40 µs')
for t in (1000, 40): # what teaching added, above each pair
    for u in (1001, 4245, 13342, 32809): s(X(u), Y(max(P[u, 'taught', t][1] + P[u, 'untaught', t][1])) - 13, f'{P[u, "taught", t][0] - P[u, "untaught", t][0]:+.2f}', 'middle', '#191919', 13, 600)
o.append('</svg>'); open(R + 'chart.svg', 'w').write('\n'.join(o))
