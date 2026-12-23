"""Time a move for several searching players, taking turns on the same races, so that a busy or drifting machine is fair to all.

  python3 tools/turns.py PLAYERS.txt [ROUNDS=40] [COPIES=3] [BLOCKS=40,41]      from training/

PLAYERS.txt has a line for each player: NAME RACE-BINARY PRICE MASS TABLE PRUNER NETWORK. The first is the one the rest are compared
with. A round is two races for every player. COPIES run at once on different races; keep one core free. The default is 240 races a
player, about 4 minutes for five players, and gives a ratio to about 0.02. Shorter runs misled: 40 races gave 1.01 and 1.07 for a
player that takes 1.11. Set the price by this alone, before racing. Don't name a race block you score on."""
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
players = [l.split() for l in open(sys.argv[1]) if l.strip() and l[0] != '#']
rounds, copies = (int(x) for x in (sys.argv[2:4] + ['40', '3'][len(sys.argv[2:4]):]))
blocks = (sys.argv[4] if len(sys.argv) > 4 else '40,41').split(',')
assert rounds * copies * 2 <= 256, 'a block has 256 races'
def us(p, block, first):
    name, binary, price, mass, table, pruner, net = p
    e = dict(os.environ, PRICE=price, PRUNE='99,' + mass, ADAPT=table, PRUNER_NET=pruner, RACES=f'{first}-{first + 1}'); e.pop('TIMES', None)
    r = subprocess.run([binary, block, block, net], env=e, capture_output=True, text=True, check=True)
    return float(re.search(r'([\d.]+) us/move', r.stderr)[1])
def copy(c): return [[us(p, b, 2 * (c * rounds + r)) for p in players] for b in blocks for r in range(rounds)]
with ThreadPoolExecutor(copies) as pool: rows = [r for c in pool.map(copy, range(copies)) for r in c]
base = sum(r[0] for r in rows)
print('player,rounds,us_a_move,ratio,se')
for i, p in enumerate(players):
    q = sum(r[i] for r in rows) / base
    print(f'{p[0]},{len(rows)},{sum(r[i] for r in rows) / len(rows):.0f},{q:.3f},{sum((r[i] - q * r[0]) ** 2 for r in rows) ** .5 / base:.3f}')
