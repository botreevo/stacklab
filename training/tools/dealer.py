"""For tools/dealer.sh. strengths OUT: level, the trained dealer's strength, today's rule's (results/luck/strengths/points.csv). read OUT: both beside each other."""
import csv, glob, os, sys, numpy as np
O = sys.argv[2]; levels = [-20, -10, -5, -2, -1, 0, 1, 2, 5, 10, 20]
load = lambda pat: np.array(sorted([float(x) for x in r] for f in glob.glob(pat) for r in csv.reader(open(f))))
if sys.argv[1] == "strengths":
    old = {int(r["level"]): float(r["strength"]) for r in csv.DictReader(open("results/luck/strengths/points.csv"))}; at = {}
    for f in os.listdir(O + "/cal"): f = O + "/cal/" + f; at.setdefault(float(os.path.basename(f).rsplit(".", 2)[0]), []).append(f)
    push = {s: (lambda v: (v[:, 7].sum() / v[:, 6].sum()) ** .5)(np.array([[float(x) for x in r] for f in fs for r in csv.reader(open(f))])) for s, fs in at.items()}
    for s in sorted(push): print(f"push {push[s]:.4f} at {s}", file=sys.stderr)
    for l in levels:
        if not l: print("0 0 0"); continue
        ss = sorted((s for s in push if s * l > 0), key=abs); x = np.log([push[s] for s in ss]); y = np.log(np.abs(ss)); w = np.log(.0425 * abs(l))
        assert (np.diff(x) > 0).all(), "push must rise with strength"
        if w > x[-1]: print(f"level {l}: beyond the strengths tried", file=sys.stderr)
        s = np.sign(l) * np.exp(np.interp(w, x, y) if len(x) < 5 else np.polyval(np.polyfit(x, y, 4), w)); print(l, "%.5g" % s, old.get(l, 0))
else:
    print("level | rule | push | Tetrises | points | ended early | luck dealt, 1 in | pieces | total push^2 | ")
    for l in levels:
        v = {k: load(f"{O}/test/{k}.{l}.*.csv") for k in ("old", "new")}
        for k in v:
            a = v[k]
            if not len(a): continue
            se = lambda x: x.std() / len(x) ** .5
            print(f"{l:4d} {k} push {(a[:, 7].sum() / a[:, 6].sum()) ** .5:.4f}  Tetrises {a[:, 2].mean():.2f} ± {se(a[:, 2]):.2f}  points {a[:, 1].mean():.0f} ± {se(a[:, 1]):.0f}  early {100 * (a[:, 5] > 0).mean():.1f}%  luck {a[:, 8].mean():.2f} = 1 in {np.exp(min(a[:, 8].mean(), 50)):.3g}  pieces {a[:, 4].mean():.0f}  push spent {a[:, 7].mean():.2f}")
        if len(v["new"]) and len(v["old"]) == len(v["new"]):
            assert (v["new"][:, 0] == v["old"][:, 0]).all(); e = v["new"] - v["old"]; se = lambda x: x.std() / len(x) ** .5
            print(f"          new less old: Tetrises {e[:, 2].mean():+.2f} ± {se(e[:, 2]):.2f}, points {e[:, 1].mean():+.0f} ± {se(e[:, 1]):.0f}")
