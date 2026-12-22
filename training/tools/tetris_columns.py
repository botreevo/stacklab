#!/usr/bin/env python3
"""Where Tetrises are made: which column, how the column moves, and how far from the floor.

  tetris_columns.py OUT PLAYER=FILE,FILE... [PLAYER=...]   write shares.csv, moves.csv and heights.csv to OUT
  tetris_columns.py show FILE [N]                          print N Tetrises as boards, before and after

FILE is either what `TETRISES=file both play` writes (life, pieces so far, piece, rows before, rows after) or the
`TIMES=file race` lines of moves that scored 1200, each with the next move's rows added at the end. Rows are three hex
digits each, top first, and bit 9 is the leftmost cell. Columns are numbered 1 to 10 from the left.

The column is found from the board before: four rows full but for the same column, resting on something. Removing them
has to give the board after, or the tool stops. A row "underneath" is any row below the lowest one cleared. Moves are
counted only between Tetrises of one life or one race, and never across two files.
"""
import csv, os, sys

def rows(text): return [0] * (20 - len(text) // 3) + [int(text[i:i + 3], 16) for i in range(0, len(text), 3)]

def read(path):
    """Yields (life, piece number, rows before, rows after or None)."""
    for line in open(path):
        f = line.strip().split(",")
        if len(f) == 5:
            assert f[2] == "0" and len(f[3]) == len(f[4]) == 60, line  # an unfinished file ends mid-line
            yield f[0], int(f[1]), rows(f[3]), rows(f[4])
        else:
            assert len(f) == 9 and f[3] == "0" and f[6] == "1200", line
            # The next line belongs to another race when this was the last piece.
            yield (f[0], f[1]), -int(f[2]), rows(f[7]), rows(f[8]) if int(f[2]) > 1 else None

def place(before, after):
    """(column from 1, rows underneath) of the one landing that clears four rows and leaves `after`."""
    found = []
    for low in range(3, 20):
        missing = 0x3FF ^ before[low]
        if missing == 0 or missing & (missing - 1): continue
        if any(before[y] != before[low] for y in range(low - 3, low)): continue
        if low < 19 and not before[low + 1] & missing: continue
        # With no board after (a race's last piece), take the landing that is open from above.
        if after is None and any(row & missing for row in before[:low]): continue
        if after is not None and [0] * 4 + before[:low - 3] + before[low + 1:] != after: continue
        found.append((10 - missing.bit_length() + 1, 19 - low))
    assert len(found) == 1, (found, before, after)
    return found[0]

def show(path, count):
    for n, (life, piece, before, after) in enumerate(read(path)):
        if n >= count: break
        column, under = place(before, after)
        print(f"\nlife {life}, piece {piece}: column {column}, {under} rows underneath\n  1234567890    1234567890")
        for y in range(20):
            if before[y]:
                cells = lambda r: "".join("#" if r >> (9 - j) & 1 else "." for j in range(10))
                print(f"  {cells(before[y])}    {cells(after[y]) if after else ''}")

def main():
    if sys.argv[1] == "show": return show(sys.argv[2], int(sys.argv[3]) if len(sys.argv) > 3 else 5)
    out = sys.argv[1]; os.makedirs(out, exist_ok=True)
    shares, moves, heights = [], [], []
    for arg in sys.argv[2:]:
        player, files = arg.split("="); made = [0] * 11; table = [[0] * 11 for _ in range(11)]; under = [0] * 20
        for path in files.split(","):
            last = None
            for life, _, before, after in read(path):
                column, below = place(before, after); made[column] += 1; under[below] += 1
                if last and last[0] == life: table[last[1]][column] += 1
                last = life, column
        n = sum(made)
        shares += [[player, c, made[c], f"{100 * made[c] / n:.3f}"] for c in range(1, 11)]
        for a in range(1, 11):
            total = sum(table[a])
            moves += [[player, a, b, table[a][b], total, f"{100 * table[a][b] / total:.3f}" if total else ""] for b in range(1, 11)]
        heights += [[player, k, under[k], f"{100 * under[k] / n:.3f}"] for k in range(16)]
        kept = sum(table[c][c] for c in range(1, 11)); chained = sum(map(sum, table))
        print(f"{player}: {n} Tetrises, {100 * under[0] / n:.1f}% clean; underneath 1: {100 * under[1] / n:.1f}%, 2: {100 * under[2] / n:.1f}%, "
              f"3: {100 * under[3] / n:.1f}%, 4+: {100 * sum(under[4:]) / n:.1f}%; same column next {100 * kept / chained:.1f}%")
        print("  by column: " + " ".join(f"{100 * c / n:.1f}" for c in made[1:]))
        for a in range(1, 11): print(f"  {a:2} -> " + " ".join(f"{100 * x / max(1, sum(table[a])):5.1f}" for x in table[a][1:]) + f"   ({sum(table[a])})")
    for name, head, data in (("shares", "player,column,tetrises,pct", shares), ("moves", "player,from_column,to_column,count,from_total,pct", moves),
                             ("heights", "player,rows_underneath,tetrises,pct", heights)):
        with open(f"{out}/{name}.csv", "w") as f:
            w = csv.writer(f, lineterminator="\n"); w.writerow(head.split(",")); w.writerows(data)

main()
