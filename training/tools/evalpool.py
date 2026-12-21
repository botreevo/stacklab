"""Evaluate every final model of one or more pools with build/eval, one model at a time.

usage: python3 tools/evalpool.py OUT.csv BUILD:RUNS [BUILD:RUNS ...]
  e.g. python3 tools/evalpool.py eval.csv build-e500-h500:runs/w16-c500 build-e100-r500:runs/w16-c100

Each model plays blocks 0-15 (BLOCKS=n to change), so every model sees the same piece streams.
Per block: eight continuous slots for 2,500 pieces after 1,000 warm-up rounds, then 256 races.
Raw eval output is cached in EVAL_CACHE (default eval-cache) so an interrupted run resumes.
"""
import csv, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import numpy as np

out = sys.argv[1]; pairs = [a.split(':', 1) for a in sys.argv[2:]]
blocks = int(os.environ.get('BLOCKS', 16)); cache = Path(os.environ.get('EVAL_CACHE', 'eval-cache'))
cache.mkdir(exist_ok=True)
jobs = []
for build, runs in pairs:
    runs = Path(runs)
    for run in sorted(runs.glob('run-*')):
        model = max(run.glob('model-*.bin'), key=lambda p: int(p.stem.split('-')[1]))
        for b in range(blocks):
            jobs.append((build, runs.name, run.name, model, b))

def path(build, group, run, b): return cache / f'{group}.{run}.{Path(build).name}.{b}.csv'

def go(job):
    build, group, run, model, b = job; f = path(build, group, run, b)
    if f.exists(): return
    text = subprocess.run([str(Path(build) / 'eval'), str(b), str(model)], capture_output=True, text=True, check=True).stdout
    tmp = f.with_suffix('.tmp'); tmp.write_text(text); tmp.replace(f)

with ThreadPoolExecutor(int(os.environ.get('WORKERS', 4))) as pool: list(pool.map(go, jobs))

rows = {}
for build, group, run, model, b in jobs:
    key = (group, Path(build).name, run)
    e = rows.setdefault(key, dict(points=0, pieces=0, deaths=0, races=[], race_topouts=0))
    for row in csv.reader(open(path(build, group, run, b))):
        if row[0] == 'pop': e['points'] += int(row[2]); e['pieces'] += 800; e['deaths'] += int(row[3])
        else: e['races'].append(int(row[2])); e['race_topouts'] += int(row[3])
table = [dict(group=g, evaluator=ev, run=run,
              continuous_points_per_100=round(100 * e['points'] / e['pieces'], 1),
              deaths_per_million=round(1e6 * e['deaths'] / e['pieces'], 1),
              race_mean=round(float(np.mean(e['races'])), 1),
              race_topout_pct=round(100 * e['race_topouts'] / len(e['races']), 2),
              races=len(e['races']), continuous_pieces=e['pieces'])
         for (g, ev, run), e in sorted(rows.items())]
with open(out, 'w', newline='') as f:
    w = csv.DictWriter(f, table[0].keys()); w.writeheader(); w.writerows(table)
for key in dict.fromkeys((r['group'], r['evaluator']) for r in table):
    s = [r for r in table if (r['group'], r['evaluator']) == key]
    print(*key, f'n={len(s)}', *(f"{m} {np.mean([r[m] for r in s]):.1f} ± {np.std([r[m] for r in s], ddof=1) / len(s) ** .5:.1f}"
                                for m in ('continuous_points_per_100', 'deaths_per_million', 'race_mean', 'race_topout_pct')))
