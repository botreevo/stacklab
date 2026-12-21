"""Summarise and plot the horizon-500 pool against its horizon-100 controls.

usage: python3 tools/horizon.py RUNS/w16-c500 RUNS/w16-c100 --csv results/horizon-500.csv --plot results/horizon-500-v1.png
Scores are points per 100 training pieces. Each directory is a tools/pool.py output.
"""
import argparse, csv, gzip, json
from pathlib import Path
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

p = argparse.ArgumentParser()
p.add_argument("directories", nargs="+", type=Path)
p.add_argument("--csv", default="horizon.csv")
p.add_argument("--plot", default="horizon.png")
args = p.parse_args()

def trailing(points, w):
    s = np.r_[0., np.cumsum(points)]
    end = np.arange(1, len(s)); start = np.maximum(0, end - w)
    return (s[end] - s[start]) / (10 * (end - start))

groups = []
for d in args.directories:
    config = json.loads((d / "config.json").read_text()); cap = config["cap"]; width = config["width"]
    runs = []
    for path in sorted(d.glob("run-*/training.csv.gz")):
        meta = json.loads(path.with_name("metadata.json").read_text())
        if meta["status"] != "complete": continue
        a = np.genfromtxt(gzip.open(path, "rt"), delimiter=",", names=True)
        assert len(a) == meta["updates"]
        pts = a["points"]; t100 = trailing(pts, 100); t1000 = trailing(pts, 1000)
        hit = np.flatnonzero(t100 >= 5000)
        best = 999 + int(np.argmax(t1000[999:]))
        runs.append(dict(horizon=cap, id=meta["id"], seed=meta["seed"], retries=len(meta["collapsed_attempts"]),
            seconds=round(float(a["seconds"][-1]), 1), last1000=round(float(t1000[-1]), 1),
            topouts_last1000=int(a["topouts"][-1000:].sum()), tetrises_last1000=int(a["tetrises"][-1000:].sum()),
            updates_to_5000=int(a["update"][hit[0]]) if len(hit) else "",
            best1000=round(float(t1000[best]), 1), best1000_end=int(a["update"][best]),
            _u=a["update"], _s=a["seconds"], _t100=t100, _t1000=t1000))
    groups.append((cap, runs))

cols = [k for k in groups[0][1][0] if k[0] != "_"]
with open(args.csv, "w", newline="") as f:
    w = csv.DictWriter(f, cols, extrasaction="ignore"); w.writeheader()
    for cap, runs in groups: w.writerows(runs)

stats = {}
for cap, runs in groups:
    x = np.array([r["last1000"] for r in runs]); n = len(x)
    b = np.array([r["best1000"] for r in runs])
    hit = [r["updates_to_5000"] for r in runs if r["updates_to_5000"] != ""]
    stats[cap] = x
    print(f"horizon {cap}: n={n} final {x.mean():.0f} SD {x.std(ddof=1):.0f} SE {x.std(ddof=1)/n**.5:.0f} "
          f"range {x.min():.0f}-{x.max():.0f} median {np.median(x):.0f} | retries {sum(r['retries'] for r in runs)} "
          f"topouts {np.mean([r['topouts_last1000'] for r in runs]):.0f} tetrises {np.mean([r['tetrises_last1000'] for r in runs]):.0f} | "
          f"to5000 median {np.median(hit):.0f} ({len(hit)}/{n} reached) | seconds mean {np.mean([r['seconds'] for r in runs]):.0f} "
          f"median {np.median([r['seconds'] for r in runs]):.0f} | best1000 {b.mean():.0f}, best-final mean {np.mean(b-x):.0f} "
          f"median {np.median(b-x):.0f} max {np.max(b-x):.0f}, >100 lost: {int(np.sum(b-x>100))}, >300: {int(np.sum(b-x>300))}, "
          f"median best window end {np.median([r['best1000_end'] for r in runs]):.0f}")
if len(groups) == 2:
    (c0, a), (c1, b) = stats.items()
    se = (a.var(ddof=1)/len(a) + b.var(ddof=1)/len(b)) ** .5
    print(f"difference {c0} - {c1}: {a.mean()-b.mean():.0f} +/- {se:.0f} (SE)")

plt.rcParams.update({"font.size": 19, "axes.spines.top": False, "axes.spines.right": False,
    "axes.edgecolor": "#999999", "text.color": "#191919", "axes.labelcolor": "#191919",
    "xtick.color": "#666666", "ytick.color": "#666666"})
colours = ["#257de0", "#f47230"]
fig, axes = plt.subplots(3, 1, figsize=(9, 21), layout="constrained")
panels = [("_u", "_t100", "Updates (log scale)", "Trailing 100 updates, by updates", True, None),
          ("_s", "_t100", "Seconds per run (log scale)", "Trailing 100 updates, by wall-clock time", True, None),
          ("_u", "_t1000", "Updates", "Late training: trailing 1,000 updates", False, 5000)]
for ax, (xk, yk, xl, title, log, lo) in zip(axes, panels):
    for (cap, runs), c in zip(groups, colours):
        a = max(r[xk][0] for r in runs) if lo is None else lo
        b = min(r[xk][-1] for r in runs)
        grid = np.geomspace(a, b, 3000) if log else np.linspace(a, b, 3000)
        ys = np.array([np.interp(grid, r[xk], r[yk]) for r in runs])
        for y in ys: ax.plot(grid, y, color=c, alpha=.10, lw=.7, zorder=1)
        ax.fill_between(grid, *np.percentile(ys, [10, 90], axis=0), color=c, alpha=.22, lw=0, zorder=2)
        ax.plot(grid, ys.mean(0), color=c, lw=3.5, zorder=3, label=f"Horizon {cap}, mean of {len(runs)} seeds")
    ax.set(xlabel=xl, ylabel="Points per 100 training pieces")
    ax.set_title(title, loc="left", fontweight="bold")
    if log: ax.set_xscale("log")
    else: ax.set_ylim(5000, 7000)
    ax.grid(alpha=.25, lw=.8)
axes[0].legend(loc="upper left", frameon=False)
fig.suptitle(f"Width {width}, countdown: horizon 500 vs 100\nBold: mean. Band: 10th–90th percentile. Faint: seeds.", fontsize=20, x=.02, ha="left")
fig.savefig(args.plot, dpi=110)
