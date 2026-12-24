"""What aiming to win is worth at three speeds: python tools/win_speeds.py OUT (from tools/win_speeds.sh), or the kept .csv.gz. Points of win share over 50, one standard error over deals."""
import csv, glob, gzip, os, sys
import numpy as np

d = {}
if os.path.isdir(sys.argv[1]):
    for n in ("fast", "usual", "slow"):
        for f in glob.glob(sys.argv[1] + "/" + n + ".*.csv"):
            for r in csv.DictReader(open(f)):
                d.setdefault(n, {})[int(r["start"])] = r
else:
    for r in csv.DictReader(gzip.open(sys.argv[1], "rt")):
        d.setdefault(r["speed"], {})[int(r["start"])] = r
deals = sorted(set.intersection(*(set(x) for x in d.values())))
print(len(deals), "deals")
v = {}
for n in ("fast", "usual", "slow"):
    c = lambda k: np.array([float(d[n][i][k]) for i in deals])
    v[n] = 100 * np.array([c("win") - c("luck") - 0.5, c("win") - 0.5])
    print("%-6s luck out %+.2f +- %.2f, plain %+.2f +- %.2f, Tetrises %.2f v %.2f, topped out %.1f%% v %.1f%%, luck %+.2f" % (
        n, *(x for w in v[n] for x in (w.mean(), w.std(ddof=1) / len(deals) ** 0.5)), c("tetrises").mean(), c("rival_tetrises").mean(),
        100 * c("topped").mean(), 100 * c("rival_topped").mean(), 100 * c("luck").mean()))
for a, b in (("slow", "fast"), ("slow", "usual"), ("usual", "fast")):
    x = v[a] - v[b]
    print("%s less %s: luck out %+.2f +- %.2f, plain %+.2f +- %.2f" % (a, b, *(y for w in x for y in (w.mean(), w.std(ddof=1) / len(deals) ** 0.5))))
