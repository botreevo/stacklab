"""How far each strength of the game mode cuts the best network's Tetrises a life, from the best normal player. Greedy on both sides.

usage: python3 tools/cuts.py ["PLAYER in endless-frontier.csv"]     the best row by Tetrises a life if not given
For each strength in strength-fresh.csv the best trained network is used. Ranges are 95%, joining both sides' errors as
if independent on a log scale. Writes results/strength-cuts.csv."""
import csv, math, sys
from pathlib import Path
R = Path('results'); normal = [r for r in csv.DictReader((R / 'endless-frontier.csv').open()) if r['search'] == 'none' and r['tetrises_per_life'] and int(r['pieces']) >= 100000000]
n = next(r for r in normal if r['player'] == sys.argv[1]) if len(sys.argv) > 1 else max(normal, key=lambda r: float(r['tetrises_per_life']))
T, life = float(n['tetrises_per_life']), float(n['pieces_per_life']); low, high = math.log(life / float(n['life_lo95'])), math.log(float(n['life_hi95']) / life)
best = {}
for r in csv.DictReader((R / 'strength-fresh.csv').open()):
    if r['player'].startswith('trained') and float(r['tetrises_per_life']) > float(best.get(r['strength'], {}).get('tetrises_per_life', 0)): best[r['strength']] = r
rows = []
for s, r in sorted(best.items()):
    t = float(r['tetrises_per_life']); e = math.log(float(r['tetrises_per_life_high']) / float(r['tetrises_per_life_low'])) / 2; c = T / t
    rows.append(dict(strength=s, network=r['player'], tetrises_per_life=t, normal_player=n['player'], normal_tetrises_per_life=round(T), normal_deaths=n['deaths'], cut=f'{c:.3g}', cut_low=f'{c * math.exp(-math.hypot(low, e)):.3g}', cut_high=f'{c * math.exp(math.hypot(high, e)):.3g}')); print(*rows[-1].values())
with (R / 'strength-cuts.csv').open('w', newline='') as f: w = csv.DictWriter(f, rows[0].keys(), lineterminator='\n'); w.writeheader(); w.writerows(rows)
