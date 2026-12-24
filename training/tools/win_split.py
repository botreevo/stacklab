"""Where playing to win gets its edge: reads what tools/win_split.sh wrote.

    python tools/win_split.py 'OUT/split.*.csv'

Everything is in points of win share, with one standard error. The last three columns are for each
50 pieces spent there: the edge, Tetrises made (hundredths), and the chance to top out. The plan is in PLAN.md, "Where does
playing to win get its edge?".
"""
import csv, glob, sys
import numpy as np

F = float
deals = {}
for f in glob.glob(sys.argv[1]):
    for r in csv.DictReader(open(f)):
        deals.setdefault(int(r["start"]), []).append(r)
deals = [deals[k] for k in sorted(deals)]
n = len(deals)


def show(v):
    return "%+6.2f +- %.2f" % (100 * np.mean(v), 100 * np.std(v, ddof=1) / len(v) ** 0.5)


def value(r):
    return F(r["win"]) - F(r["luck"])


# The first line of a deal is the rival's twin: an exact draw, so only its luck matters.
twin = np.array([F(d[0]["luck"]) for d in deals])
edge = np.array([value(d[-1]) - 0.5 for d in deals])
b = np.cov(edge, twin)[0, 1] / twin.var(ddof=1)
col = lambda k: np.mean([F(d[-1][k]) for d in deals])
print(n, "deals")
print("plain               ", show([F(d[-1]["win"]) - 0.5 for d in deals]))
print("luck out            ", show(edge))
print("and the twin's luck ", show(edge - b * twin), " coefficient %.3f" % b)
print("Tetrises %.2f v %.2f, topped out %.1f%% v %.1f%%" % (
    col("final"), col("rival_final"), 100 * col("topped"), 100 * col("rival_topped")))


def split(title, key, names):
    part = {g: np.zeros(n) for g in names}
    plain = {g: np.zeros(n) for g in names}
    spent = {g: np.zeros(n) for g in names}
    more = {g: np.zeros((2, n)) for g in names}  # Tetrises and topping out at the end of the game
    for i, d in enumerate(deals):
        for a, c in zip(d, d[1:]):
            g = key(a)
            first = a["steps"] == "0"
            part[g][i] += value(c) - (0.5 + b * twin[i] if first else value(a))
            plain[g][i] += F(c["win"]) - F(a["win"])
            spent[g][i] += 1
            more[g][:, i] += [int(c[k]) - int(a[k]) for k in ("final", "topped")]
    print("\n%-14s %8s %16s %16s %18s %18s %18s" % (title, "50s/game", "plain", "part", "for each 50", "Tetrises x100", "topped out"))
    for g in names:
        s = spent[g].mean()
        if s == 0:
            continue
        each = []
        for v in (part[g], *more[g]):
            rate = v.mean() / s
            each.append("%+6.2f +- %.2f" % (100 * rate, 100 * np.std(v - rate * spent[g], ddof=1) / n**0.5 / s))
        print("%-14s %8.2f %16s %16s %18s %18s %18s" % (g, s, show(plain[g]), show(part[g]), *each))
    assert abs(sum(p.mean() for p in part.values()) - (edge - b * twin).mean()) < 1e-9


lead = lambda r: int(r["tetrises"]) - int(r["rival_tetrises"])
split("standing", lambda r: "behind" if lead(r) < 0 else "ahead" if lead(r) > 0 else "level", ["behind", "level", "ahead"])
split("chance", lambda r: "under 40%" if F(r["chance"]) < 0.4 else "over 60%" if F(r["chance"]) > 0.6 else "40 to 60%",
      ["under 40%", "40 to 60%", "over 60%"])
split("lead", lambda r: "%+d" % max(-4, min(4, lead(r))), ["%+d" % k for k in range(-4, 5)])
split("pieces", lambda r: "%d on" % (50 * min(6, int(r["steps"]) // int(deals[0][1]["steps"]))), ["%d on" % (50 * k) for k in range(7)])
