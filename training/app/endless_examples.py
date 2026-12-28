"""Makes endless-examples.json: boards with the endless player's answers, worked out in double precision by export.py, and the landing the app's search picks.
usage, from training/app/: PLAYER=built/endlessapp OWN=board.txt python3 endless_examples.py       TEN=1 for the 10,000-piece player and long-examples.json, FURTHER=1 for the endless player trained further. (tools/endlessapp.sh builds it; the landings come from it, the numbers from here)"""
import json, math, os, random, subprocess
import numpy as np
from export import read, forward, walled, endless_worth
TEN, FURTHER = 'TEN' in os.environ, 'FURTHER' in os.environ; PRICE, NAME, LOOK = (772496., 'long', .997) if TEN else (1907694129.84, 'endless-further', .99) if FURTHER else (1611401110.88, 'endless', .99); w = read(NAME + '-value.weights'); Pieces = 'IOJLSZT'
net = '../models/' + ('tetris-rc-longer-dial-1.bin' if TEN else f'tetris-s16-24-16-64-steady40-61-{"further" if FURTHER else "short"}.bin')
DEAD = (1000 * endless_worth(w, '0' * 60)[1] if TEN else 0) - PRICE  # the 10,000-piece player starts again from an empty board, and counts that
def landings(rows, piece):
    s = subprocess.run([os.environ['PLAYER'], 'show', net], input=f'{rows},{piece}\n', text=True, capture_output=True, check=True, env={**os.environ, 'PRICE': str(PRICE)}).stdout.strip().split(';')[1:]
    out = []
    for r, tetris, *_ in (x.split(',') for x in s):
        if r not in [o[0] for o in out]: out.append((r, int(tetris)))
    return out
def over(rows): return int(rows[:15], 16) > 0  # anything above 15 rows ends the game
def worth(rows, tetris): return DEAD if over(rows) else 1200 * tetris + endless_worth(w, rows, PRICE)[0]
def ahead(rows, tetris):  # one piece further: LOOK x the average over the next piece of its best reply. And F there: Tetrises made on the way + the average F after those replies
    if over(rows): return DEAD, 0
    v = f = 0
    for q in range(7):
        r = max(landings(rows, q), key=lambda x: worth(*x), default=None); ok = r and not over(r[0]); v += worth(*r) if ok else DEAD; f += r[1] + endless_worth(w, r[0], PRICE)[3] if ok else 0
    return 1200 * tetris + LOOK * v / 7, tetris + f / 7
def careless(seed, moves, T):  # a messy player's board
    g = random.Random(seed); b = '0' * 60
    for _ in range(moves):
        c = landings(b, g.randrange(7)); v = [worth(*x) for x in c]; o = g.choices(c, [math.exp((x - max(v)) / T) for x in v])[0][0]; b = b if over(o) else o
    return b
def tall(h):  # the first player taking landings nearly at random whose board gets this high
    for seed in range(1, 99):
        for moves in (28, 34, 40):
            b = careless(seed, moves, 3e5)
            if 3 * (20 - h) == len(b) - len(b.lstrip('0')) - (len(b) - len(b.lstrip('0'))) % 3: return b
def turned(b): return ''.join('%03x' % int(format(int(b[3 * i:3 * i + 3], 16), '010b')[::-1], 2) for i in range(20))
if __name__ == '__main__':
    tidy = '0' * 36 + '10038039c3be3fe3fe3fe3fe'
    boards = [('empty', '0' * 60, 6), ('its own play', None, 0), ('a careless player', careless(1, 40, 1500), 3), ('near the top', tall(14), 4), ('the careless player, turned round', turned(careless(1, 40, 1500)), 2)]
    out = []
    for name, b, p in boards:
        if b is None: b = open(os.environ['OWN']).read().split(',')[0]
        v, q, r, f = endless_worth(w, b, PRICE); c = landings(b, p); alone = [worth(*x) for x in c]; order = sorted(range(len(c)), key=lambda i: -alone[i])[:3]; a = {i: ahead(*c[i]) for i in order}; best = max(order, key=lambda i: a[i][0])
        out.append(dict(name=name, rows=b, piece=Pieces[p], points=float('%.8g' % q), log_risk=float('%.8g' % r), V=float('%.8g' % v), F=float('%.8g' % f), best_three=[dict(rows=c[i][0], tetris=c[i][1], alone=float('%.8g' % alone[i]), one_ahead=float('%.8g' % a[i][0]), F_ahead=float('%.8g' % a[i][1]), tricks_lost=float('%.8g' % max(0, a[best][1] - a[i][1]))) for i in order], picked=c[best][0]))
        print(name, *[format(int(b[3 * i:3 * i + 3], 16), '010b').replace('0', '.') for i in range(20) if int(b[3 * i:3 * i + 3], 16)], sep='\n'); print(out[-1])
    json.dump(dict(price=PRICE, dead=DEAD, look=LOOK, boards=out), open(NAME + '-examples.json', 'w'), indent=1)
