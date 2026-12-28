"""Games that a top-out ends, by what the player is told a top-out costs: python3 tools/raceprices.py LABEL=GAMES.csv[,MORE.csv] ...     from src/anyrace.c's games to 100 with MARKS=1
For each length: races finished, and pieces in those that every player listed finished. Then the mean Tetrises made, up to 100, less the first player's on the same deals. ± is one standard error."""
import csv, sys
import numpy as np
P = {}
for a in sys.argv[1:]:
    n, f = a.split('='); rows = [r for x in f.split(',') for r in csv.reader(open(x))]; rows.sort(key=lambda r: int(r[0])); d = np.array(rows, float); P[n] = (d[:, 0], np.concatenate([d[:, 6:9], (d[:, 2] * d[:, 1])[:, None]], 1), d[:, 3])
def e(v): return v.std(ddof=1) / len(v) ** .5
first = next(iter(P)); assert all((p[0] == P[first][0]).all() for p in P.values()); both = np.all([p[1] > 0 for p in P.values()], 0); out = csv.writer(sys.stdout, lineterminator='\n')
out.writerow(['told', 'games'] + [x for n in (10, 25, 50, 100) for x in (f'past_{n}_pct', 'error', f'pieces_to_{n}', 'less_first', 'error')] + ['tetrises', 'less_first', 'error'])
for n, (_, m, t) in P.items():
    row = [n, len(t)]
    for j in range(4):
        w = m[:, j] > 0; b = both[:, j]; d = m[b, j] - P[first][1][b, j]; row += [f'{100 * w.mean():.2f}', f'{100 * e(w):.2f}'] + ([f'{m[b, j].mean():.1f}', f'{d.mean():+.1f}', f'{e(d):.1f}'] if b.sum() > 1 else ['', '', ''])
    d = t - P[first][2]; out.writerow(row + [f'{t.mean():.2f}', f'{d.mean():+.2f}', f'{e(d):.2f}'])
