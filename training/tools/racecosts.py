"""Which number says best what a move costs in the race? From `totens costs`: a board's best landing and another, both played on many times on the same pieces.
usage, from training/app/: python3 ../tools/racecosts.py COSTS.csv RACE.json RACE.weights     the two files of app/race.py
Costs by output 0, output 1, and one piece further, each against what came. slope: came for each piece said, a straight line through zero; left: the typical miss once the luck of the plays is out."""
import csv, json, sys
import numpy as np
sys.path.insert(0, '.')
from export import clock, forward, walled
def read16(path):
    import struct
    b = open(path, 'rb').read(); at = 12; out = []
    for _ in range(12):
        n = struct.unpack_from('<I', b, at)[0]; at += 4 + n; d = struct.unpack_from('<I', b, at)[0]; shape = struct.unpack_from(f'<{d}I', b, at + 4); at += 4 + 4 * d
        u = np.frombuffer(b, '<f4', 1, at)[0]; k = int(np.prod(shape)); out.append(np.frombuffer(b, '<i2', k, at + 4).reshape(shape) * float(u)); at += 4 + 2 * k
    assert at == len(b); return out
j = json.load(open(sys.argv[2])); w = read16(sys.argv[3]); q = j['pieces_per_unit']
def both(rows, go):
    if not go: return 0, 0
    b = walled(rows); x = clock(j['told'][go - 1]); s = max((forward(w, v, x, .05) for v in (b, b[:, ::-1])), key=lambda s: s[0]); return q * (j['base'][go - 1] - s[0]), q * (j['honest_base'][go - 1] - s[1])
rows = [r for r in csv.reader(open(sys.argv[1])) if r[0] != "board"]; D = []; off = 0
for a, b in zip(rows[::2], rows[1::2]):
    A, B = both(a[5], int(a[4])), both(b[5], int(b[4])); off = max(off, abs(A[0] - float(a[6])), abs(B[0] - float(b[6])))
    D.append([B[0] - A[0], B[1] - A[1], float(b[7]) - float(a[7]), float(b[11]), float(b[12]), float(b[10]) - float(a[10]), int(b[4]) != int(a[4]), A[1], float(a[8]), float(a[9])])
D = np.array(D); came, se = D[:, 3], D[:, 4]; print('furthest from the program', off, 'pieces;', len(D), 'moves')
print('said_by,moves,said,came,error,slope,miss_after_luck,order_right_when_clear')
for name, i in (('output 0', 0), ('output 1', 1), ('one piece further', 2)):
    for what, m in (('all', came == came), ('said under 5', D[:, i] < 5), ('said 5 to 15', (D[:, i] >= 5) & (D[:, i] < 15)), ('said 15 to 40', (D[:, i] >= 15) & (D[:, i] < 40)), ('said over 40', D[:, i] >= 40)):
        x, y = D[m, i], came[m]; clear = abs(y) > 3 * se[m]
        print(f"{name}: {what},{m.sum()},{x.mean():.2f},{y.mean():.2f},{(y - x).std() / m.sum() ** .5:.2f},{(x * y).sum() / (x * x).sum():.2f},{max(0, ((y - x) ** 2 - se[m] ** 2).mean()) ** .5:.2f},{100 * (np.sign(x[clear]) == np.sign(y[clear])).mean():.0f}%")
