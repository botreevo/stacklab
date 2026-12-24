"""How a network plays with only some of its units switched on: python3 tools/units.py DIR OUT TITLE [AXIS]     AXIS names another setting than units
DIR/settings has a line for each setting: UNITS NAME. DIR/NAME.moves is what src/looks.c play wrote, DIR/NAME.cost what dropjudge cost says of it.
OUT-strength.png and .csv: Tetrises, topping out and covered holes against units on. OUT-mistakes.csv: which kinds of mistake, in two halves of the games.
A mistake costs at least .05 Tetrises by full strength's chances. Its kind is the first that fits: ended the game, buried holes, filled the well (cells in the
column, of the two at the edges, that is emptier), cleared one to three lines, left a rougher top, other."""
import csv, sys, numpy as np
D, OUT, NAME = sys.argv[1:4]; AXIS = sys.argv[4] if len(sys.argv) > 4 else 'Units switched on'; COL = 'units on' if len(sys.argv) < 5 else AXIS.lower(); KIND = ['ended the game', 'buried holes', 'filled the well', 'cleared 1 to 3 lines', 'rougher top', 'other']
def grid(h): return np.array([[int(h[3*y:3*y+3], 16) >> (9-x) & 1 for x in range(10)] for y in range(20)])
def heights(g): return np.where(g.any(0), 20 - g.argmax(0), 0)
def holes(g): h = heights(g); return int(h.sum() - g.sum())
rows, kinds = [], []; S = [l.split() for l in open(f'{D}/settings')]
for units, name in S:
    games = {}; miss = np.zeros((2, 6)); lost = np.zeros((2, 6)); moves = 0; H = []
    for m, c in zip(open(f'{D}/{name}.moves'), open(f'{D}/{name}.cost'), strict=True):
        m, c = m.split(), c.split(); g = int(m[0]); games[g] = int(m[5]), int(m[6]); moves += 1; v = float(c[1])
        if m[1] == '51' and m[6] == '0': H.append(holes(grid(m[4])))
        if v < .05: continue
        a, b = grid(m[3]), grid(m[4]); ha, hb = heights(a), heights(b); clear = (int(a.sum()) + 4 - int(b.sum()))//10; e = 0 if ha[0] < ha[9] else 9
        k = 0 if m[6] == '1' else 1 if int(c[3]) > 0 else 2 if hb[e] + clear > ha[e] and clear < 4 else 3 if 0 < clear < 4 else 4 if abs(np.diff(hb)).sum() > abs(np.diff(ha)).sum() else 5
        miss[g % 2, k] += 1; lost[g % 2, k] += v
    t = np.array([x[0] for x in games.values()]); d = np.array([x[1] for x in games.values()]); n = len(t); se = lambda v: np.std(v)/max(1, len(v))**.5
    rows.append([float(units), n, t.mean(), se(t), 100*d.mean(), 100*se(d), np.mean(H) if H else np.nan, se(H) if H else np.nan, len(H), 100*miss.sum()/moves, lost.sum()/n])
    share = miss/np.maximum(1, miss.sum(1, keepdims=True)); half = abs(share[0] - share[1]).sum()/2
    kinds.append([float(units), int(miss.sum()), *(100*miss.sum(0)/max(1, miss.sum())), 100*half, *(100*lost.sum(0)/max(1e-9, lost.sum()))])
f = lambda x: f'{x:.4g}' if isinstance(x, float) else str(x)
for file, head, R in (('strength', COL + ',games,Tetrises,se,topped out %,se,covered holes after 50 pieces,se,games then,moves that lose .05 %,Tetrises lost a game', rows), ('mistakes', COL + ',mistakes,' + ','.join(k + ' %' for k in KIND) + ',difference between halves of the games %,' + ','.join(k + ' % of the loss' for k in KIND), kinds)):
    with open(f'{OUT}-{file}.csv', 'w') as o: print(head, file=o); [print(','.join(map(f, r)), file=o) for r in R]
    print(open(f'{OUT}-{file}.csv').read())
from PIL import Image, ImageDraw, ImageFont
A = np.array(rows, float); x = A[:, 0]; Z = 2; W, PH, L, R, TOP = 1140, 300, 90, 40, 150
font = lambda n, b='': ImageFont.truetype(f'/usr/share/fonts/truetype/dejavu/DejaVuSans{b}.ttf', n*Z); INK, GREY, GRID, BLUE = '#1d2229', '#4a515c', '#e4e6ea', '#2a78d6'
im = Image.new('RGB', (W*Z, (TOP + 3*(PH + 90) + 50)*Z), '#fcfcfb'); d = ImageDraw.Draw(im)
put = lambda a, b, t, n, c=INK, bold=False, anchor='la': d.text((a*Z, b*Z), t, fill=c, font=font(n, '-Bold' if bold else ''), anchor=anchor)
put(36, 26, NAME, 36, bold=True); put(36, 80, f'{int(A[0, 1])} games a setting, all on the same pieces. Bars: 2 standard errors.', 25, GREY); full = x.max(); X = lambda u: L + (W - L - R)*u/full
for j, (col, label) in enumerate(((2, 'Tetrises a game'), (4, 'Games topped out, %'), (6, 'Covered holes after 50 pieces'))):
    y0 = TOP + j*(PH + 90) + 40; v, e = A[:, col], 2*A[:, col+1]; most = 100 if col == 4 else np.nanmax(v + e); step = next(q for q in (.5, 1, 2, 5, 10, 25, 50) if most/q <= 5.5); most = step*np.ceil(most/step); Y = lambda q: y0 + PH*(1 - q/most)
    put(36, y0 - 46, label, 28, bold=True)
    for q in np.arange(0, most + step/2, step): d.line([(L*Z, Y(q)*Z), ((W-R)*Z, Y(q)*Z)], fill='#8a8f98' if q == 0 else GRID, width=2*Z if q == 0 else Z); put(L - 12, Y(q), f'{q:g}', 23, GREY, anchor='rm')
    ok = ~np.isnan(v); d.line([(X(a)*Z, Y(b)*Z) for a, b in zip(x[ok], v[ok])], fill=BLUE, width=3*Z, joint='curve')
    for a, b, c in zip(x[ok], v[ok], e[ok]): d.line([(X(a)*Z, Y(max(0, b-c))*Z), (X(a)*Z, Y(min(most, b+c))*Z)], fill=BLUE, width=2*Z); d.ellipse([(X(a)-7)*Z, (Y(b)-7)*Z, (X(a)+7)*Z, (Y(b)+7)*Z], fill=BLUE, outline='#fcfcfb', width=2*Z)
    for q in np.linspace(0, full, 5): put(X(q), y0 + PH + 8, f'{q:g}', 23, GREY, anchor='ma')
put(L + (W-L-R)/2, TOP + 3*(PH + 90) + 2, AXIS, 25, GREY, anchor='ma'); im.resize((W, im.height//Z), Image.LANCZOS).save(f'{OUT}-strength.png')
