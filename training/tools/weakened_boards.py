"""Draws the weakened player's mistakes: python3 tools/weakened_boards.py BOARDS LANDINGS OUT.png
BOARDS are lines "left aim piece rows" and LANDINGS what `dropjudge MODEL land 2000 .1 .3 .5 < BOARDS` says about them."""
import sys
from PIL import Image, ImageDraw, ImageFont
SHAPES = []
for b in ('####', '##/##', '.#./###', '.##/##.', '##./.##', '#../###', '..#/###'):
    c = [(y, x) for y, r in enumerate(b.split('/')) for x, v in enumerate(r) if v == '#']
    for _ in range(4):
        c = [(x, -y) for y, x in c]; my, mx = min(y for y, x in c), min(x for y, x in c); c = sorted((y - my, x - mx) for y, x in c)
        if c not in SHAPES: SHAPES.append(c)
def grid(h): return [[int(h[3*y:3*y+3], 16) >> (9 - x) & 1 for x in range(10)] for y in range(20)]
def cells(before, after):
    B, A = grid(before), grid(after)
    for s in SHAPES:
        for y0 in range(20):
            for x0 in range(10):
                p = [(y + y0, x + x0) for y, x in s]
                if any(y > 19 or x > 9 or B[y][x] for y, x in p) or not any(y == 19 or B[y+1][x] for y, x in p): continue
                g = [r[:] for r in B]
                for y, x in p: g[y][x] = 1
                k = [r for r in g if not all(r)]
                if [[0]*10]*(20 - len(k)) + k == A: return p
    raise Exception('no landing found')
def font(n, bold=''): return ImageFont.truetype(f'/usr/share/fonts/truetype/dejavu/DejaVuSans{bold}.ttf', n)
def bold(n): return font(n, '-Bold')
def board(d, x, y, u, before, piece, colour, rows):
    g = grid(before); d.rectangle([x-1, y-1, x+10*u, y+rows*u], fill='#ffffff', outline='#8a8f98')
    for r in range(20 - rows, 20):
        for c in range(10):
            f = colour if (r, c) in piece else '#a9afb9' if g[r][c] else None
            if f: t = y + (r-20+rows)*u; d.rectangle([x+c*u, t, x+c*u+u-2, t+u-2], fill=f)
boards = [l.split() for l in open(sys.argv[1])]; said = {}
for l in open(sys.argv[2]):
    p = l.split(); said.setdefault(int(p[0]), {})[p[1]] = (float(p[3]), {b[2]: (int(b[0]), float(b[1])) for b in (x.split(':') for x in p[5:])})
Z = 2; u = 14*Z; rows = 16; bw = 10*u; gx = 34*Z; X = 20*Z; top = 92*Z; W = X*2 + 3*bw + 2*gx + 10*Z; H = rows*u + 96*Z
im = Image.new('RGB', (2*W - 10*Z, top + (len(boards)+1)//2*H), '#ffffff'); d = ImageDraw.Draw(im); ink, grey = '#1d2229', '#4a515c'
d.text((X, 14*Z), 'The same player with part of its network switched off', fill=ink, font=bold(20*Z))
d.text((X, 44*Z), 'Blue is where full strength lands the piece; red are its two commonest mistakes when weakened. Under each: how often it lands there', fill=grey, font=font(12*Z))
d.text((X, 61*Z), 'with 10%, 30% and 50% switched off. The chance is of reaching the goal of 5 Tetrises after landing there, if full strength plays on.', fill=grey, font=font(12*Z))
for i, q in enumerate(boards):
    ox = i % 2*W + X; oy = top + i//2*H; left, need = int(q[0]), int(q[1])
    d.text((ox, oy), f'{left} pieces left, {need} more Tetris{"es" if need > 1 else ""} needed', fill=ink, font=bold(13*Z))
    w, L = said[i]['.5']; best = next(r for r in L if abs(L[r][1] - w) < 1e-6)
    wrong = sorted((r for r in L if w - L[r][1] >= .05), key=lambda r: -L[r][0])[:2] # a mistake: 5 points of chance or more
    for k, r in enumerate([best] + wrong):
        x = ox + k*(bw + gx); y = oy + 24*Z; colour = '#cc3322' if k else '#2266cc'; board(d, x, y, u, q[3], cells(q[3], r), colour, rows); y += rows*u + 5*Z
        d.text((x, y), f'chance {100*L[r][1]:.0f}%', fill=colour, font=bold(13*Z))
        for j, s in enumerate(('.1', '.3', '.5')):
            v = said[i][s][1].get(r, (0, 0))[0]/20; d.text((x + j*bw/3, y + 20*Z), f'{100*float(s):.0f}% off', fill='#6a717c', font=font(10*Z))
            d.text((x + j*bw/3, y + 33*Z), '0%' if v == 0 else '<1%' if v < 1 else f'{v:.0f}%', fill=ink, font=bold(13*Z))
im.save(sys.argv[3])
