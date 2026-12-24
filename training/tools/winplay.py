"""What each arm of winplay gate gains over today's win player: python tools/winplay.py 'OUT/*.csv'. Beside each .csv an .err with its times (or, for the kept .csv.gz, a .times.csv). Points of win share a game, one standard error over deals."""
import csv, glob, gzip, sys
import numpy as np

names, time, moves, used, places = [], {}, {}, {}, {}
deals, rows = {}, []
for f in sorted(glob.glob(sys.argv[1])):
    for l in open(f[:-7] + ".times.csv" if f.endswith(".gz") else f[:-4] + ".err"):
        n, m, s, u, p, _ = l.rsplit(",", 5)
        if n not in names:
            names.append(n)
        for d, v in ((moves, int(m)), (time, float(s)), (used, int(u)), (places, int(p))):
            d[n] = d.get(n, 0) + v
    for r in csv.DictReader(gzip.open(f, "rt") if f.endswith(".gz") else open(f)):
        deals.setdefault(int(r["start"]), len(deals))
        if r["turn"] != "0":
            rows.append((deals[int(r["start"])], int(r["arms"]), 100 * float(r["gain"]), 100 * float(r["gain_later"])))
n = len(deals)
v = {}
for i, a in enumerate(names[1:]):
    v[a] = np.zeros((3, n))
    for d, arms, g, l in rows:
        if arms >> i & 1:
            v[a][:, d] += 1, g, l
base = time["today"] / moves["today"]
print(f"{n} deals, today {1e3 * base:.2f} ms a move")
print("%-14s %6s %9s %9s %9s %16s %16s" % ("arm", "time", "places", "playouts", "changes", "after 10", "after 30"))
se = lambda x: x.std(ddof=1) / n**0.5
for a in names[1:]:
    c, g, l = v[a]
    print("%-14s %6.2f %9.1f %9.0f %9.1f %8.2f +- %.2f %8.2f +- %.2f" % (a, time[a] / moves[a] / base, places[a] / n, used[a] / n, c.mean(), g.mean(), se(g), l.mean(), se(l)))
for a, b in (x.split("-") for x in sys.argv[2:]):  # differences: ARM-ARM
    g, l = v[a][1] - v[b][1], v[a][2] - v[b][2]
    print("%s less %s: %+.2f +- %.2f after 10, %+.2f +- %.2f after 30" % (a, b, g.mean(), se(g), l.mean(), se(l)))
