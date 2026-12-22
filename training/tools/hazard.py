"""Do deaths come from boards that get worse with age, or at a steady rate? Uses results/long-races.csv.

Splits each player's 10,000-piece races into stages and writes results/long-races-hazard.csv: deaths per
million pieces in each stage, with a Poisson error, and a test of a steady rate:
z compares deaths after piece 5,000 with their share of the pieces played there. Positive z is ageing.
"""
import csv, math
import numpy as np
rows = [r for r in csv.DictReader(open('results/long-races.csv')) if r['race_pieces'] == '10000']
edges = [0, 1000, 2500, 5000, 7500, 9950]; out = []
for player in dict.fromkeys(r['player'] for r in rows):
    r = [x for x in rows if x['player'] == player]
    n = np.array([int(x['pieces']) for x in r]); dead = np.array([x['topped'] == '1' for x in r]); pts = np.array([int(x['points']) for x in r])
    k, e = [], []
    for a, b in zip(edges, edges[1:]):
        k.append(int((dead & (n > a) & (n <= b)).sum())); e.append(int((np.clip(n, a, b) - a).sum()))
    late, share = sum(k[3:]), sum(e[3:]) / sum(e); z = (late - sum(k) * share) / math.sqrt(sum(k) * share * (1 - share))
    long = n > 1000; early = dead & (n <= 9950)
    for i, (a, b) in enumerate(zip(edges, edges[1:])):
        out.append(dict(player=player, start=a, end=b, deaths=k[i], pieces=e[i], deaths_per_million=round(1e6 * k[i] / e[i], 1),
                        se=round(1e6 * max(k[i], 1) ** .5 / e[i], 1), late_z=round(z, 2)))
    print(f"{player:32}", *(f"{1e6*a/b:5.0f}±{1e6*max(a,1)**.5/b:<3.0f}" for a, b in zip(k, e)), f"z={z:+.2f}",
          f"| points/100 of games that died {100*pts[early&long].sum()/n[early&long].sum():.0f}, survived {100*pts[~early].sum()/n[~early].sum():.0f}")
with open('results/long-races-hazard.csv', 'w', newline='') as f:
    w = csv.DictWriter(f, out[0].keys(), lineterminator='\n'); w.writeheader(); w.writerows(out)
