"""Room left in playing to win: python tools/winroom.py 'OUT/*.csv' [EVERY], or results/win/room.csv.gz. Points of win share a game, one standard error over deals."""
import csv, glob, gzip, sys
import numpy as np

F = float
every = F(sys.argv[2]) if len(sys.argv) > 2 else 10
moves, places = {}, {}
for f in glob.glob(sys.argv[1]):
    for r in csv.DictReader((gzip.open if f.endswith(".gz") else open)(f, "rt")):
        moves[int(r["start"])] = int(r["moves"])
        if r["turn"] != "0":
            places.setdefault((int(r["start"]), int(r["turn"])), []).append(r)
deals = sorted(moves)
at = {d: i for i, d in enumerate(deals)}
n = len(deals)


def total(f, scale=100, keep=lambda r: True):
    v = np.zeros(n)
    for (d, _), c in places.items():
        if keep(c[0]):
            v[at[d]] += f(c) * every * scale
    return v


def show(v):
    return "%+6.2f +- %.2f" % (v.mean(), v.std(ddof=1) / n**0.5)


def row(c, k):
    return next((r for r in c if r[k] == "1"), None)


chosen = lambda k: lambda c: F(row(c, "chosen")[k])
own = lambda k: lambda c: -F(row(c, "tetris")[k]) if row(c, "tetris") else 0
changed = lambda c: row(c, "chosen")["own"] == "0"
print("%d deals, %d positions, %.1f moves a game, %.0f%% with a choice" % (
    n, len(places), np.mean(list(moves.values())), 100 * np.mean([sum(int(r["k"]) > 0 for r in c) > 1 for c in places.values()])))
print("changes a game", show(total(changed, 1)))
print("room, after 10 pieces ", show(total(chosen("gain"))))
print("room, after 30 pieces ", show(total(chosen("gain_later"))), "  difference", show(total(chosen("gain_later")) - total(chosen("gain"))))
print("check: own landings over the Tetris player's, 10 and 30 pieces", show(total(own("gain"))), show(total(own("gain_later"))))
lead = lambda r: int(r["tetrises"]) - int(r["rival_tetrises"])
cuts = [("behind", lambda r: lead(r) < 0), ("level", lambda r: lead(r) == 0), ("ahead", lambda r: lead(r) > 0)]
cuts += [("%d to %d lines left" % (b, a - 1), lambda r, a=a, b=b: b <= int(r["lines"]) < a) for a, b in ((131, 100), (100, 60), (60, 30), (30, 1))]
print("%-20s %8s %16s %16s %14s %16s" % ("", "of moves", "10 pieces", "30 pieces", "changes", "over Tetris pl."))
for name, f in cuts:
    print("%-20s %7.0f%% %16s %16s %14s %16s" % (name, 100 * np.mean([f(c[0]) for c in places.values()]), show(total(chosen("gain"), keep=f)),
          show(total(chosen("gain_later"), keep=f)), show(total(changed, 1, f)), show(total(own("gain"), keep=f))))
print("last pieces, whoever's they are to the end of the game: positions, room after 10 and 30 pieces, changes a game, positions with a choice")
left = lambda r: moves[int(r["start"])] - int(r["turn"])
for m in (3, 6, 10, 15, 20, 30, 50, 75):
    f = lambda r, m=m: left(r) < m
    print("%4d %6d %16s %16s %14s %6.0f%%" % (m, sum(f(c[0]) for c in places.values()), show(total(chosen("gain"), keep=f)), show(total(chosen("gain_later"), keep=f)), show(total(changed, 1, f)),
          100 * np.mean([len(c) > 1 for c in places.values() if f(c[0])])))
for a, b in ((4, 1), (8, 1), (15, 1), (30, 1)):
    f = lambda r, a=a, b=b: b <= int(r["lines"]) < a
    print("%d to %d lines left %6d %16s %16s" % (b, a - 1, sum(f(c[0]) for c in places.values()), show(total(chosen("gain"), keep=f)), show(total(chosen("gain_later"), keep=f))))
