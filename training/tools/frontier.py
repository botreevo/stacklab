"""Test new players against the frontier of 340-piece score and time per move.

    python3 tools/frontier.py            # reads results/frontier.csv

The old frontier (status "base") is interpolated linearly in score against
log(time), race by race, so errors are paired. A player faster than every old
one cannot be tested, and one slower than every old one is compared with the
slowest. Each test is repeated with the new player's time raised by 40%, the
most that times have varied between runs. A point counts as new when it leads
by two standard errors both ways. Only confirmed races (blocks 100-115) belong
here. To add a player, append it with status "new"; once it is reported, make it
"base".
"""
import csv, math, statistics as st, sys
from pathlib import Path

R = Path(__file__).resolve().parent.parent / 'results'

def races(name, key):
    out = {}
    for r in csv.DictReader(open(R / name)):
        if r.get('player', key) == key:
            out[r['block'], r['race']] = int(r['points'])
    return out

def mean(v):
    return st.mean(v), st.stdev(v) / math.sqrt(len(v))

rows = [dict(r, us=float(r['us_per_move']), races=races(r['file'], r['key']))
        for r in csv.DictReader(open(R / 'frontier.csv'))]
base = []
for r in sorted((r for r in rows if r['status'] == 'base'), key=lambda r: r['us']):
    if not base or st.mean(r['races'].values()) > st.mean(base[-1]['races'].values()):
        base.append(r)

def old(us):
    """Old frontier at this time: {race: points}, or None if nothing is as fast."""
    if us < base[0]['us']:
        return None
    if us >= base[-1]['us']:
        return base[-1]['races']
    a, b = next((a, b) for a, b in zip(base, base[1:]) if a['us'] <= us < b['us'])
    w = math.log(us / a['us']) / math.log(b['us'] / a['us'])
    return {k: (1 - w) * a['races'][k] + w * b['races'][k] for k in a['races']}

print('| player | µs a move | points | old frontier there | lead | lead if 40% slower | new point |')
print('|---|---:|---:|---:|---:|---:|---|')
for r in rows:
    m, s = mean(list(r['races'].values()))
    line = f"| {r['player']} | {r['us']:,.0f} | {m:,.0f} ± {s:.0f} |"
    if r['status'] == 'base':
        print(line + ' | | | |')
        continue
    cells, ok = [], True
    for f in (1, 1.4):
        o = old(r['us'] * f)
        if o is None:
            cells, ok = ['none as fast', '', ''], None
            break
        if o.keys() != r['races'].keys():
            sys.exit(f"{r['player']}: not the same races as the frontier")
        d, e = mean([r['races'][k] - o[k] for k in o])
        ok = ok and d > 2 * e
        cells += [f'{st.mean(o.values()):,.0f}'] * (f == 1) + [f'{d:+,.0f} ± {e:.0f}']
    print(line + ' ' + ' | '.join(cells) + ' | ' + {True: 'yes', False: 'no', None: 'untested'}[ok] + ' |')
