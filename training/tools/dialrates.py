#!/usr/bin/env python3
"""Turns a dial's setting (what a life is worth, in Tetrises) into the Tetris rate it plays.
  dialrates.py table PLAYER MODEL OUT.csv   measures the rate over the range, halving any step where it moves more than STEP points
  dialrates.py price OUT.csv RATE           prints the price (in points) for a target rate, or fails if the dial can't reach it
  dialrates.py check PLAYER MODEL OUT.csv CHECK.csv RATE...  plays each target on pieces the table never saw
PLAYER is a both.c build. Environment: LOW and HIGH (Tetrises), PIECES, WORKERS, SEED, STEP."""
import csv, math, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
E = os.environ; step = float(E.get('STEP', 2)); workers = int(E.get('WORKERS', 2))

def play(player, model, value, seed, pieces):
    out = subprocess.run([player, 'play', model, repr(value*1200), str(seed), str(pieces), '1000000'], capture_output=True, text=True, check=True).stdout
    f = out.strip().splitlines()[-1].split(','); n, deaths = int(f[3]), int(f[4]); a, b, c, t = map(int, f[6:10])
    return dict(value_of_life=round(value, 3), seed=seed, pieces=n, deaths=deaths, tetrises=t, rate_pct=round(400*t/max(1, a+2*b+3*c+4*t), 3))

def write(path, rows):
    with open(path, 'w', newline='') as f:
        w = csv.DictWriter(f, rows[0].keys(), lineterminator='\n'); w.writeheader(); w.writerows(rows)

def lookup(path, rate):
    """Only steps where the rate falls by at most twice STEP count: across a jump the rates between aren't played by any setting."""
    rows = sorted(({k: float(v) for k, v in r.items()} for r in csv.DictReader(open(path))), key=lambda r: r['value_of_life'])
    for a, b in zip(rows[::-1][1:], rows[::-1]):  # from the longest life down, so a rate played twice gets the longer one
        hi, lo = a['rate_pct'], b['rate_pct']
        if lo <= rate <= hi and hi > lo:
            if hi-lo > 2*step: raise ValueError(f'{rate}% falls in a jump: {lo}% at {b["value_of_life"]:.0f}, {hi}% at {a["value_of_life"]:.0f}')
            f = (rate-lo)/(hi-lo); return math.exp(math.log(b['value_of_life'])*(1-f)+math.log(a['value_of_life'])*f)
    raise ValueError(f'{rate}% is outside {min(r["rate_pct"] for r in rows)}-{max(r["rate_pct"] for r in rows)}%')

if __name__ == '__main__':
    what = sys.argv[1]
    if what == 'price': print(repr(1200*lookup(sys.argv[2], float(sys.argv[3]))))
    elif what == 'table':
        _, _, player, model, path = sys.argv; low, high = float(E.get('LOW', 5)), float(E.get('HIGH', 6e6)); pieces = int(E.get('PIECES', 1000000)); seed = int(E.get('SEED', 71))
        n = 14; todo = [low*(high/low)**(i/(n-1)) for i in range(n)]; rows = {}
        with ThreadPoolExecutor(workers) as pool:
            for _ in range(5):  # at most four halvings
                for r in pool.map(lambda v: play(player, model, v, seed, pieces), todo): rows[r['value_of_life']] = r
                v = sorted(rows); todo = [math.sqrt(a*b) for a, b in zip(v, v[1:]) if abs(rows[a]['rate_pct']-rows[b]['rate_pct']) > step]
                write(path, [rows[k] for k in v]); print(len(rows), 'settings', flush=True)
                if not todo: break
        r = [rows[k] for k in sorted(rows)]
        for a, b in zip(r, r[1:]):
            d = b['rate_pct']-a['rate_pct']
            if d > 0: print(f"rises {d:.2f} from {a['value_of_life']:.0f} to {b['value_of_life']:.0f}")
            if d < -2*step: print(f"jumps {-d:.2f} from {a['value_of_life']:.0f} to {b['value_of_life']:.0f}")
    elif what == 'check':
        _, _, player, model, path, out, *rates = sys.argv; pieces = int(E.get('PIECES', 5000000)); seed = int(E.get('SEED', 81)); jobs = []
        for r in map(float, rates):
            try: jobs.append((r, lookup(path, r)))
            except ValueError as e: print(e)
        with ThreadPoolExecutor(workers) as pool: got = list(pool.map(lambda j: dict(target_pct=j[0], **play(player, model, j[1], seed, pieces)), jobs))
        if got: write(out, got)
        for g in got: print(g)
