"""Test new players against the frontier of 340-piece score and time per move.

    python3 tools/frontier.py            # reads results/frontier.csv

The old frontier (status "base") is interpolated linearly in score against
log(time), race by race, so errors are paired. A player faster than every old
one is compared with the fastest, and one slower with the slowest. Each test is
repeated with the new player's time raised by its time_margin: 1.4 normally, the
most that times have varied between runs, or 1.1 if it was timed side by side
with an old player, on the same machine at the same load. A point counts as new
when it leads by two standard errors both ways. (A faster player that scores
lower than every old one also extends the frontier, but this doesn't test it.) Only confirmed races (blocks 100-115) belong
here. Times are from an idle machine (results/timing), or taken beside a listed
player with the ratio applied. To add a player, append it with status "new"; once it is reported, make it
"base".

The Tetris rate is the share of all lines cleared that went in Tetrises, pooled
over the races. Its error counts each race as one sample.
"""
import csv, math, statistics as st, sys
from pathlib import Path

R = Path(__file__).resolve().parent.parent / 'results'

def races(name, key):
    out, clears = {}, []
    for r in csv.DictReader(open(R / name)):
        if r.get('player', key) == key:
            out[r['block'], r['race']] = int(r['points'])
            clears.append((4 * int(r['tetrises']), int(r['lines'])))
    return out, tetris_rate(clears)

def tetris_rate(clears):
    """Percent of lines cleared in Tetrises, with its standard error, from (Tetris lines, lines) a race."""
    n, lines = len(clears), sum(l for _, l in clears)
    p = sum(t for t, _ in clears) / lines
    return 100 * p, 100 * math.sqrt(n / (n - 1) * sum((t - p * l) ** 2 for t, l in clears)) / lines

def mean(v):
    return st.mean(v), st.stdev(v) / math.sqrt(len(v))

rows = []
for r in csv.DictReader(open(R / 'frontier.csv')):
    points, rate = races(r['file'], r['key'])
    rows.append(dict(r, us=float(r['us_per_move']), races=points, rate=rate))
base = []
for r in sorted((r for r in rows if r['status'] == 'base'), key=lambda r: (r['us'], -st.mean(r['races'].values()))):
    if not base or st.mean(r['races'].values()) > st.mean(base[-1]['races'].values()):
        base.append(r)

def old(us):
    """Old frontier at this time: {race: points}."""
    if us <= base[0]['us']:
        return base[0]['races']
    if us >= base[-1]['us']:
        return base[-1]['races']
    a, b = next((a, b) for a, b in zip(base, base[1:]) if a['us'] <= us < b['us'])
    w = math.log(us / a['us']) / math.log(b['us'] / a['us'])
    return {k: (1 - w) * a['races'][k] + w * b['races'][k] for k in a['races']}

print('| player | µs a move | points | Tetris rate | old frontier there | lead | lead if slower | new point |')
print('|---|---:|---:|---:|---:|---:|---:|---|')
for r in rows:
    m, s = mean(list(r['races'].values()))
    line = f"| {r['player']} | {r['us']:,.0f} | {m:,.0f} ± {s:.0f} | {r['rate'][0]:.1f}% ± {r['rate'][1]:.1f} |"
    if r['status'] == 'base':
        print(line + ' | | | |')
        continue
    cells, ok = [], True
    for f in (1, float(r['time_margin'])):
        o = old(r['us'] * f)
        if o.keys() != r['races'].keys():
            sys.exit(f"{r['player']}: not the same races as the frontier")
        d, e = mean([r['races'][k] - o[k] for k in o])
        ok = ok and d > 2 * e
        cells += [f'{st.mean(o.values()):,.0f}'] * (f == 1) + [f'{d:+,.0f} ± {e:.0f}' + f' (x{f:g})' * (f > 1)]
    print(line + ' ' + ' | '.join(cells) + ' | ' + ('yes' if ok else 'no') + ' |')
