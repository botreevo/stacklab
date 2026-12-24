"""One game of up to five players on the same pieces, small and side by side: python3 tools/seeds.py OUT.png DEAL TITLE NOTE HEADING=MOVES...
MOVES is what src/looks.c play wrote, DEAL its game number from 1. Boards after every 20 pieces, covered holes in orange."""
import sys, numpy as np
from PIL import Image, ImageDraw, ImageFont
OUT, DEAL, TITLE, NOTE = sys.argv[1:5]; P = [a.split('=', 1) for a in sys.argv[5:]]; W, X, GAP = 1140, 30, 18; U = (W - 2*X - (len(P)-1)*GAP)//len(P)//10
F = lambda n, b='': ImageFont.truetype(f'/usr/share/fonts/truetype/dejavu/DejaVuSans{b}.ttf', n); INK, GREY, RED = '#1d2229', '#4a515c', '#cc3322'
G, mean = [], []
for _, f in P:
    M = [l.split() for l in open(f)]; end = {m[0]: int(m[5]) for m in M}; mean.append(np.mean(list(end.values()))); G.append([m for m in M if m[0] == str(int(DEAL)-1)])
im = Image.new('RGB', (W, 6000), 'white'); d = ImageDraw.Draw(im); d.text((X, 26), TITLE, fill=INK, font=F(38, '-Bold')); y, line = 86, ''
for w in NOTE.split() + ['']:
    if not w or d.textlength(line + ' ' + w, font=F(28)) > W - 2*X: d.text((X, y), line, fill=GREY, font=F(28)); y += 38; line = w
    else: line = (line + ' ' + w).strip()
y += 14; at = lambda i: X + i*(10*U + GAP)
for i, (h, _) in enumerate(P): d.text((at(i), y), h, fill=INK, font=F(32, '-Bold')); d.text((at(i), y + 42), f'{mean[i]:.1f} a game', fill=GREY, font=F(26))
y += 92
grid = lambda h: np.array([[int(h[3*r:3*r+3], 16) >> (9-x) & 1 for x in range(10)] for r in range(20)])
for n in range(20, 101, 20):
    S = [(g[min(n, len(g))-1], len(g) <= n and g[-1][6] == '1', len(g) <= n-20 and g[-1][6] == '1') for g in G]; B = [grid(s[0][4]) for s in S]
    rows = min(20, max([6] + [20 - int(b.any(1).argmax()) + 1 for b, s in zip(B, S) if not s[2] and b.any()])); d.text((X, y), f'After {n} pieces', fill=INK, font=F(30, '-Bold')); y += 46
    for i, (b, (m, dead, gone)) in enumerate(zip(B, S)):
        x = at(i)
        if gone: d.text((x, y), 'game over', fill=GREY, font=F(26)); continue
        d.rectangle([x-1, y-1, x + 10*U, y + rows*U], outline='#8a8f98', width=2); covered = np.cumsum(b, 0) > 0
        for r in range(20 - rows, 20):
            for c in range(10):
                if b[r, c] or covered[r, c]: t = y + (r - 20 + rows)*U; d.rectangle([x + c*U, t, x + c*U + U - 2, t + U - 2], fill='#a9afb9' if b[r, c] else '#f6c98f')
        d.text((x, y + rows*U + 8), f'{m[5]} Tetris' + ('' if m[5] == '1' else 'es'), fill=INK, font=F(26, '-Bold'))
        if dead: d.text((x, y + rows*U + 40), f'out at {len(G[i])}', fill=RED, font=F(26, '-Bold'))
    y += rows*U + (86 if any(s[1] and not s[2] for s in S) else 54)
im.crop((0, 0, W, y)).save(OUT)
