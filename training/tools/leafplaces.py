"""Landing lines (as for src/leaves.c) -> "position weight" a line, for fitted/leaffit.c.

  python3 tools/leafplaces.py LANDINGS [WEIGHT]    WEIGHT (1) for positions where a landing makes a new hole, or the board has two or more

A hole is an empty cell with a filled one above it in its column. 'New' means more holes than before the landing."""
import sys
def holes(x):
    seen = n = 0
    for i in range(20):
        row = int(x[3 * i:3 * i + 3], 16); n += bin(seen & ~row & 1023).count('1'); seen |= row
    return n
weight = sys.argv[2] if len(sys.argv) > 2 else '1'; at = -1; last = None; group = []; hard = 0
def flush():
    for _ in group: print(at, weight if hard else 1)
for line in open(sys.argv[1]):
    f = line.split(',')
    if f[:4] != last: flush(); at += 1; last = f[:4]; group = []; hard = 0
    a, b = holes(f[7]), holes(f[8]); hard |= a >= 2 or b > a; group.append(1)
flush()
