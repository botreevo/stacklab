"""What another win player's landings are worth on today's games: python tools/wingate.py 'OUT/*.csv'. From winfit gate; points of win share a game, one standard error over deals."""
import csv, glob, gzip, sys
import numpy as np

deals = {}
for f in glob.glob(sys.argv[1]):
    for r in csv.DictReader((gzip.open if f.endswith(".gz") else open)(f, "rt")):
        d = deals.setdefault(int(r["start"]), [])
        if r["turn"] != "0":
            d.append((1, 100 * float(r["gain"]), 100 * float(r["gain_later"]), np.sign(int(r["tetrises"]) - int(r["rival_tetrises"])), int(r["lines"])))
n = len(deals)


def show(name, f):
    v = np.array([sum(map(f, d)) for d in deals.values()], float)
    print("%-28s %+.2f +- %.2f" % (name, v.mean(), v.std(ddof=1) / n**0.5))


print(n, "deals")
show("landings changed a game", lambda x: x[0])
show("gain after 10 pieces", lambda x: x[1])
show("gain after 30 pieces", lambda x: x[2])
for lead, name in ((-1, "behind"), (0, "level"), (1, "ahead")):
    show("  %s, after 30" % name, lambda x: x[2] * (x[3] == lead))
for a, b in ((131, 60), (60, 30), (30, 11), (11, 1)):
    show("  %d to %d lines, after 30" % (b, a - 1), lambda x: x[2] * (b <= x[4] < a))
