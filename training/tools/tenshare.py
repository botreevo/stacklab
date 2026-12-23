"""What share of deals allow ten Tetrises: the rounds of tools/tenshare.cpp, each on what the round before left open, put together.

usage: python3 tools/tenshare.py OUT.csv DEALS.csv.gz KIND=ROUND1.csv,ROUND2.csv,... ...      ranges are 95% (Wilson) from the number of deals"""
import csv, gzip, math, sys
NAME = {'0': 'any deal', '1': 'an I last', '2': 'an I last, at least 10 I, an even number of T', '3': 'the same, and no S or Z second last'}
def wilson(k, n): p = k / n; z = 1.96; c = p + z * z / 2 / n; d = z * math.sqrt(p * (1 - p) / n + z * z / 4 / n / n); return 100 * (c - d) / (1 + z * z / n), 100 * (c + d) / (1 + z * z / n)
rows = []; final = {}
for a in sys.argv[3:]:
    kind, files = a.split('='); D = {}
    for r, f in enumerate(files.split(','), 1):
        for l in open(f): x = l.strip().split(','); D[int(x[1])] = x
        n = len(D); c = {k: sum(x[4] == k for x in D.values()) for k in ('counts', 'end', 'solved', 'open')}; top = c['solved'] + c['open']
        rows.append(dict(kind=NAME[kind], round=r, deals=n, ruled_out_by_counts=c['counts'], ruled_out_from_the_end=c['end'], solved=c['solved'], open=c['open'], floor_pct=f"{100 * c['solved'] / n:.2f}", floor_lo=f"{wilson(c['solved'], n)[0]:.2f}", ceiling_pct=f'{100 * top / n:.2f}', ceiling_hi=f'{wilson(top, n)[1]:.2f}'))
    final[kind] = D
with open(sys.argv[1], 'w', newline='') as f: w = csv.DictWriter(f, list(rows[0]), lineterminator='\n'); w.writeheader(); w.writerows(rows)
with gzip.open(sys.argv[2], 'wt') as f:
    f.write('kind,deal,i_pieces,t_pieces,answer,seconds,furthest,pieces,moves\n')
    for D in final.values(): f.writelines(','.join(D[i]) + '\n' for i in sorted(D) if D[i][4] != 'counts')
for r in rows: print(*r.values())
for kind, D in final.items():
    by = {}
    for x in D.values(): b = by.setdefault(min(int(x[2]), 24) // 2 * 2, [0, 0, 0]); b[0] += 1; b[1] += x[4] == 'solved'; b[2] += x[4] in ('solved', 'open')
    print(NAME[kind], ' '.join(f'{k}-{k + 1}I:{100 * v[1] / v[0]:.0f}-{100 * v[2] / v[0]:.0f}%/{v[0]}' for k, v in sorted(by.items())))
