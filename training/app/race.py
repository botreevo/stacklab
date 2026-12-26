"""The race network for the app: one 16-bit file with two outputs, the numbers beside it, and test boards.
usage, from training/app/: python3 race.py NET.bin NET.rule HONEST.npz DUMP PICK.csv OUT_PREFIX     HONEST.npz from tools/racetrue.py, DUMP one it was fitted on, PICK.csv from `totens pick`
Output 0 makes the moves: pieces = q x (base[to go] - output 0), a top-out priced 150 pieces above starting over. Output 1 is the honest number: q x (honest_base[to go] - output 1).
Both are read on whichever of the board and its mirror image has the higher output 0. The input for pieces left is told[to go]."""
import csv, json, os, subprocess, sys
import numpy as np
from export import NAMES, clock, forward, value, walled, write
net, rule, honest, dump, picks, out = sys.argv[1:7]; lines = open(rule).read().split('\n'); q = float(lines[0]); told, base = zip(*((int(a), float(b)) for a, b in (x.split() for x in lines[1:11])))
w = value(net); h = np.load(honest); d = np.fromfile(dump, np.dtype([('game', '<i4'), ('t', '<i4'), ('go', '<i4'), ('sum', '<f4', 64), ('y', '<f4')]))[:100000]
print('the last hidden sums are in the same order: output 0 from them is off by at most', abs(d['sum'].astype(float) @ w[10][:, 0] + w[11][0] - d['y']).max())
w[10] = np.stack([w[10][:, 0], (-h['sums'] / q).astype('<f4')], 1); w[11] = np.array([w[11][0], 0], '<f4'); honest_base = [round(float(x) / q, 6) for x in h['to_go']]
write(out + '-32.weights', w); subprocess.run([sys.executable, '../tools/pack16.py', out + '-32.weights', out + '.weights'], check=True); os.remove(out + '-32.weights')
small = [np.rint(a / (u := np.float32(max(abs(a).max(), 1e-30) / 32767))).astype('<i2') * u for a in w]  # as pack16.py stores them, read back
def both(w, rows, go):
    b = walled(rows); x = clock(told[go - 1]); a, m = forward(w, b, x, .05), forward(w, b[:, ::-1], x, .05); s = m if m[0] > a[0] else a
    return q * (base[go - 1] - s[0]), q * (honest_base[go - 1] - s[1]), bool(m[0] > a[0]), a, m
r7 = lambda x: float(f'{x:.7g}'); off = []; moved = [[], []]; tests = {}; top_out = both(small, '0' * 60, 10)
for i, go, piece, before, after, then, dead, now, further, picked in csv.reader(open(picks)):
    go, then, dead = int(go), int(then), int(dead); t = tests.setdefault(int(i), {'to_go': go, 'piece': 'IOJLSZT'[int(piece)], 'rows': before, 'landings': []})
    l = {'rows': after, 'to_go': then, 'topped_out': dead}
    if dead: l |= {'pieces': r7(top_out[0] + 150), 'honest_pieces': r7(top_out[1])}
    elif not then: l |= {'pieces': 0, 'honest_pieces': 0}
    else:
        f, s = both(w, after, then), both(small, after, then); off.append(abs(f[0] - float(now))); moved[0].append(abs(f[0] - s[0])); moved[1].append(abs(f[1] - s[1]))
        l |= {'pieces': r7(s[0]), 'honest_pieces': r7(s[1]), 'mirror_used': int(s[2]), 'outputs': [r7(x) for x in s[3]], 'outputs_of_mirror': [r7(x) for x in s[4]]}
    l |= {'one_piece_further': float(further), 'picked': int(picked)}; t['landings'].append(l)
print(len(off), 'landings; furthest from the program', max(off), 'pieces; 16 bits move output 0 by at most', max(moved[0]), 'pieces and output 1 by', max(moved[1]), '; mirror used on', sum(l.get('mirror_used', 0) for t in tests.values() for l in t['landings']))
empty = [{'to_go': g, 'pieces': r7(both(small, '0' * 60, g)[0]), 'honest_pieces': r7(both(small, '0' * 60, g)[1])} for g in range(1, 11)]
json.dump({'pieces_per_unit': q, 'told': told, 'base': base, 'honest_base': honest_base, 'top_out_extra': 150, 'empty_board': empty, 'tests': list(tests.values())}, open(out + '.json', 'w'), separators=(',', ':'))
