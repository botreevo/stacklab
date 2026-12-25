"""The race network for the app: its file in 16 bits, the ten numbers beside it, and test boards.
usage, from training/app/: python3 race.py NET.bin NET.rule OUT_PREFIX [GAME.txt]     GAME.txt: `SHOW=1 totens play`'s boards, for the test boards and as a check on the numbers
Pieces still expected = q x (base[Tetrises to go] - the network's output), told `told[Tetrises to go]` pieces left."""
import json, os, subprocess, sys
import numpy as np
from export import NAMES, clock, forward, value, walled, write
net, rule, out = sys.argv[1:4]; lines = open(rule).read().split('\n'); q = float(lines[0]); told, base = zip(*((int(a), float(b)) for a, b in (x.split() for x in lines[1:11])))
w = value(net); write(out + '-32.weights', w); subprocess.run([sys.executable, '../tools/pack16.py', out + '-32.weights', out + '.weights'], check=True); os.remove(out + '-32.weights')
small = [np.rint(a / (u := np.float32(abs(a).max() / 32767))).astype('<i2') * u for a in w]  # as pack16.py stores them, read back
def expected(w, rows, go): return q * (base[go - 1] - float(forward(w, walled(rows), clock(told[go - 1]), .05)[0]))
boards = [('0' * 60, go, None) for go in range(1, 11)]
if len(sys.argv) > 4:
    for part in open(sys.argv[4]).read().split('piece ')[1:]:
        head, *rows = part.strip().split('\n'); a = head.split(', '); go = int(a[1].split()[0]); rows = [r for r in rows if set(r) <= {'#', '.'}]
        if go and 'topped' not in head: boards.append((''.join(f"{int(r.replace('#', '1').replace('.', '0'), 2):03x}" for r in ['0' * 10] * (20 - len(rows)) + rows), go, float(a[2].split()[1])))
off = [abs(expected(w, r, g) - p) for r, g, p in boards if p is not None]; near = [abs(expected(w, r, g) - expected(small, r, g)) for r, g, _ in boards]
print(len(boards), 'boards; furthest from the program', max(off, default=0), 'pieces; 16 bits move them by at most', max(near), 'and on average', sum(near) / len(near))
keep = boards[:10] + boards[10::max(1, (len(boards) - 10) // 20)][:20]
json.dump({'pieces_per_unit': q, 'told': told, 'base': base, 'boards': [{'rows': [r[3 * y:3 * y + 3] for y in range(20)], 'to_go': g, 'pieces_left_told': told[g - 1], 'output': float(f'{base[g - 1] - expected(small, r, g) / q:.7g}'), 'expected_pieces': float(f'{expected(small, r, g):.7g}')} for r, g, _ in keep]}, open(out + '.json', 'w'), indent=1)
