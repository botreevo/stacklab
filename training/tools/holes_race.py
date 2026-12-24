"""python3 tools/holes_race.py WORK [OUT.csv.gz] : the races of tools/holes_race.sh. PLAN.md, "More thinking on boards with holes"."""
import csv, glob, gzip, os, sys, numpy as np
W = sys.argv[1]; D = {}; FROM = int(os.environ.get('FROM', 300)) # FROM=348: the two small gains together, "both"; FROM=800: its confirmation
for name, blocks in (('record', 48), ('both', 48)) if FROM == 348 else (('record', 96), ('both', 96)) if FROM == 800 else (('record', 48), ('A', 48), ('B', 24), ('pruner', 48))[:4 if glob.glob(W + '/pruner-*.csv') else 3]:
    d = {}
    for f in glob.glob(f'{W}/{name}-*-*.csv'):
        for r in csv.reader(open(f)):
            if r[0].isdigit(): d[int(r[0]), int(r[1])] = [float(x) for x in r[2:9]] # points topped tetrises lines pieces nes luck
    assert len(d) == blocks * 256 and min(d)[0] == FROM, (name, len(d)); D[name] = d
if len(sys.argv) > 2:
    with gzip.open(sys.argv[2], 'wt') as f:
        f.write('player,block,race,topped,tetrises,lines,pieces,nes,luck\n')
        for n in D:
            for k in sorted(D[n]): p, t, x, l, m, s, u = D[n][k]; f.write(f'{n},{k[0]},{k[1]},{t:.0f},{x:.0f},{l:.0f},{m:.0f},{s:.0f},{u:.2f}\n')
se = lambda x: x.std(ddof=1) / len(x) ** .5
def cols(n, keys): a = np.array([D[n][k] for k in keys]); return dict(plain=a[:, 2], fair=a[:, 2] - a[:, 6] / 1200, nes=a[:, 5] / 408, topped=100 * a[:, 1], luck=a[:, 6], lines=a[:, 3])
for n in list(D)[1:]:
    keys = sorted(D[n]); a, b = cols(n, keys), cols('record', keys); print(f'\n{n} against the record player, {len(keys)} races')
    for x, c in ((n, a), ('record', b)): print(f"  {x:7} Tetrises luck out {c['fair'].mean():.3f} ± {se(c['fair']):.3f}, plain {c['plain'].mean():.3f}, rate {400 * c['plain'].sum() / c['lines'].sum():.2f}%, NES {c['nes'].mean():.2f}% of max, topped {c['topped'].mean():.2f}%, average luck {c['luck'].mean():+.0f} ± {se(c['luck']):.0f}")
    for m in ('fair', 'plain', 'nes', 'topped'): d = a[m] - b[m]; print(f'  {m:7} {d.mean():+.4f} ± {se(d):.4f}  ({d.mean() / se(d):+.1f} errors)')
    print(f"  same race to the end: {100 * np.mean([D[n][k][:6] == D['record'][k][:6] for k in keys]):.1f}%")
