"""Pictures of how different weak players look: python3 tools/looks.py DIR OUT      reads what tools/looks.sh put in DIR
OUT-moves-LEVEL-PART.png: the same boards for all the players, their own landing beside full strength's.
OUT-game-LEVEL-PART.png: one game a player on the same pieces, every 10 pieces. The rules for choosing boards and games are below."""
import os, random, subprocess, sys
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); sys.argv, args = [sys.argv[0], '/dev/null', '/dev/null'], sys.argv[1:]
from PIL import Image, ImageDraw, ImageFont
exec(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'weakened_boards.py')).read().split('boards = [')[0]) # grid, cells, fonts
D, OUT = args
# DIR/players has a line for each: NAME|heading|second line. NAME is KIND-LEVEL. The order is the pictures'.
P = [l.rstrip('\n').split('|') for l in open(f'{D}/players')]; TITLE = {p[0]: (p[1], p[2]) for p in P}; PLAYERS = [p[0] for p in P if not p[0].startswith('full-')] # full-LEVEL is a column of the games only
KINDS = list(dict.fromkeys(p[0].rsplit('-', 1)[0] for p in P)); LEVELS = list(dict.fromkeys(p[0].rsplit('-', 1)[1] for p in P)); MOVERS = [k for k in KINDS if k != 'full']; NOTE = [l.strip() for l in open(f'{D}/notes')]
INK, GREY, BLUE, RED, CELL, HOLE = '#1d2229', '#4a515c', '#2266cc', '#cc3322', '#a9afb9', '#f6c98f'
G = {}
for p in PLAYERS + ['full']:
    g = G[p] = {}
    for l in open(f'{D}/{p}.moves'):
        q = l.split(); g.setdefault(int(q[0]), []).append((int(q[1]), int(q[2]), q[3], q[4], int(q[5]), int(q[6])))
for l in LEVELS: G[f'full-{l}'] = G['full']
mean = {p: np.mean([g[-1][4] for g in G[p].values()]) for p in G}
def run(p, lines):
    c = open(f'{D}/{p}.land').read(); return [[(int(n), r) for n, r in (x.split(':') for x in l.split())] for l in subprocess.run(['bash', '-c', c], input='\n'.join(lines) + '\n', stdout=subprocess.PIPE, text=True, check=True).stdout.splitlines()]
# Boards: game 200 + i comes from player i mod their number, just before a piece whose number is drawn evenly from 11 to 90. Left out if that game had ended by then,
# or if all the players land the piece where full strength does (for dropout: in most tries). The first eight are kept.
rng = random.Random(24122026); asked = []
for i in range(60):
    g = G[PLAYERS[i % len(PLAYERS)]][200 + i]; n = rng.randint(11, 90)
    if n <= len(g): left, q, before, *_ = g[n-1]; asked.append((left, g[n-2][4], q, before))
lines = [f'{l} {m} {q} {b}' for l, m, q, b in asked]; said = {p: run(p, lines) for p in PLAYERS + ['full']}
keep = []; agreed = 0
for i in range(len(asked)):
    if len(keep) == 8: break
    if all(said[p][i][0][1] == said['full'][i][0][1] for p in PLAYERS): agreed += 1
    else: keep.append(i)
print('boards kept', len(keep), 'left out because all agreed', agreed, 'of', len(asked)); X = 36; GAP = 30; W = 1140
def columns(n): global BW, U, SHOWN; BW = min(480, (W - 2*X - (n-1)*GAP)//n); U = BW//10; SHOWN = KINDS if n == len(KINDS) else MOVERS
def text(d, x, y, s, size, colour=INK, b=False): d.text((x, y), s, fill=colour, font=bold(size) if b else font(size)); return y
def wrap(d, x, y, s, size, colour=GREY):
    f = font(size); line = ''
    for w in s.split():
        if d.textlength(line + ' ' + w, font=f) > W - 2*x: d.text((x, y), line, fill=colour, font=f); y += int(size*1.35); line = w
        else: line = (line + ' ' + w).strip()
    d.text((x, y), line, fill=colour, font=f); return y + int(size*1.35)
def heads(d, y, level):
    for k, kind in enumerate(SHOWN):
        x = X + k*(BW + GAP); p = f'{kind}-{level}'; a, b = TITLE[p]; text(d, x, y, a, 36, b=True); text(d, x, y + 48, b, 27, GREY); text(d, x, y + 82, f'{mean[p]:.1f} a game', 28, GREY)
    return y + 134
def height(h): g = grid(h); return next((20 - y for y in range(20) if any(g[y])), 0)
def draw_board(d, x, y, h, rows, holes=False):
    g = grid(h); d.rectangle([x - 1, y - 1, x + 10*U, y + rows*U], fill='#ffffff', outline='#8a8f98', width=2)
    for c in range(10):
        covered = False
        for r in range(20):
            if g[r][c]: covered = True
            f = CELL if g[r][c] else HOLE if holes and covered else None
            if f and r >= 20 - rows: t = y + (r - 20 + rows)*U; d.rectangle([x + c*U, t, x + c*U + U - 3, t + U - 3], fill=f)
def piece(d, x, y, cs, rows, colour, fill):
    for r, c in cs:
        t = y + (r - 20 + rows)*U; b = [x + c*U, t, x + c*U + U - 3, t + U - 3]
        d.rectangle(b, fill=colour if fill else None, outline=colour, width=6)
def page(title, about, level):
    im = Image.new('RGB', (W, 9000), '#ffffff'); d = ImageDraw.Draw(im); text(d, X, 30, title, 38, b=True); y = 92
    for a in about: y = wrap(d, X, y, a, 28)
    return im, d, heads(d, y + 16, level)
for level in LEVELS:
    columns(len(MOVERS))
    for part in (0, 1):
        about = [('Red: where this player puts the piece. Blue outline: where full strength would. Solid blue: the same place.', NOTE[0]),
                 (f'Not picked: random moments from the games of all {len(PLAYERS)} weak players in turn. {agreed} of the first {keep[-1]+1} boards {"was" if agreed == 1 else "were"} left out because all players agreed with full strength. The eight boards are the same at every strength.', NOTE[1])][part]
        im, d, y = page(f'About {level} Tetris{"" if level == "1" else "es"} a game: moves {part*4+1} to {part*4+4}', about, level)
        for n in range(part*4, part*4 + 4):
            i = keep[n]; left, made, q, before = asked[i]; best = said['full'][i][0][1]; w = cells(before, best); show = []
            for kind in MOVERS:
                L = said[f'{kind}-{level}'][i]; total = sum(a for a, _ in L); own = L[0]; differs = own[1] != best
                other = own if differs else L[1] if kind.startswith('drop') and len(L) > 1 else None
                try: c = cells(before, other[1]) if other else None
                except Exception: c = None
                show.append((differs, c, other[0]/total if other else 0, sum(a for a, r in L if r == best)/total))
            rows = min(20, max(8, 20 - min(r for z in [w] + [c for _, c, _, _ in show if c] for r, _ in z) + 1, height(before) + 1))
            text(d, X, y, f'{n+1}.  {"IOJLSZT"[q]} to place, {left} pieces left, {made} Tetris{"" if made == 1 else "es"} so far', 32, b=True); y += 52
            for k, (kind, (differs, c, often, right)) in enumerate(zip(MOVERS, show)):
                x = X + k*(BW + GAP); draw_board(d, x, y, before, rows)
                if differs:
                    if c: piece(d, x, y, c, rows, RED, True)
                    piece(d, x, y, w, rows, BLUE, False)
                else:
                    piece(d, x, y, w, rows, BLUE, True)
                    if c: piece(d, x, y, c, rows, RED, False)
                s = 'its own move' if differs and c else 'tops out' if differs else 'same as full strength'
                if kind.startswith('drop') or 0 < right < .995 or .005 < often < .995: s = f'red {"<1" if often < .005 else f"{100*often:.0f}"}%, blue {100*right:.0f}%' if often else f'blue {100*right:.0f}%'
                text(d, x, y + rows*U + 10, s, 28, INK if differs else BLUE)
            y += rows*U + 76
        im.crop((0, 0, W, y)).save(f'{OUT}-moves-{level}-{part+1}.png')
    # The game: the first deal from 0 in which every player of this strength ends within one Tetris of its own average.
    columns(len(KINDS)); P = [f'{k}-{level}' for k in KINDS]; g = next(g for g in range(200) if all(abs(G[p][g][-1][4] - mean[p]) <= 1 for p in P)); over = [False]*len(KINDS)
    print(level, 'deal', g + 1, [(p, G[p][g][-1][4], len(G[p][g])) for p in P])
    for part in (0, 1):
        about = [('The same pieces for all, shown after every 10. Orange: covered holes.', f'Not picked: it is the first of our deals (number {g+1}) in which every player ended within one Tetris of its own average.'), ('The same game, continued. Orange: covered holes.',)][part]
        im, d, y = page(f'About {level} Tetris{"" if level == "1" else "es"} a game: one game, part {part+1}', about, level)
        for n in range(part*50 + 10, part*50 + 51, 10):
            S = []
            for p in P: a = G[p][g]; e = a[min(n, len(a)) - 1]; S.append((e[3], e[4], e[5] and len(a) <= n, len(a)))
            if all(over): break
            rows = min(20, max(8, max(height(s[0]) for s, o in zip(S, over) if not o) + 1)); text(d, X, y, f'After {n} pieces', 32, b=True); y += 52
            for k, (h, made, dead, size) in enumerate(S):
                x = X + k*(BW + GAP)
                if over[k]: text(d, x, y, 'game over', 28, GREY); continue
                draw_board(d, x, y, h, rows, True); text(d, x, y + rows*U + 10, f'{made} Tetris{"" if made == 1 else "es"}', 28, b=True)
                if dead: text(d, x, y + rows*U + 46, f'topped out, piece {size}', 28, RED, True)
                over[k] = bool(dead)
            y += rows*U + 76 + 34*any(over)
        im.crop((0, 0, W, y)).save(f'{OUT}-game-{level}-{part+1}.png')
# How typical the looks are: every game, 50 pieces in.
with open(f'{OUT}-typical.csv', 'w') as f:
    f.write('player,games,Tetrises,topped out %,games alive after 50,covered holes then,se,height then,se,games without a hole then %,same move as full strength on the random boards %\n')
    for p in PLAYERS + ['full']:
        a = list(G[p].values()); B = [x[49] for x in a if len(x) > 50]; H = []; T = []
        for m in B:
            g = grid(m[3]); T.append(height(m[3])); H.append(sum(any(g[k][c] for k in range(r)) and not g[r][c] for c in range(10) for r in range(20)))
        se = lambda v: np.std(v)/len(v)**.5; same = np.mean([sum(n for n, r in said[p][i] if r == said['full'][i][0][1])/sum(n for n, _ in said[p][i]) for i in range(len(asked))])
        f.write(f"{p},{len(a)},{mean[p]:.2f},{100*np.mean([x[-1][5] for x in a]):.0f},{len(B)},{np.mean(H):.1f},{se(H):.1f},{np.mean(T):.1f},{se(T):.1f},{100*np.mean(np.array(H) == 0):.0f},{100*same:.0f}\n")
