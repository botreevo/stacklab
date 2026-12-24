"""The price on dying and the search threshold at which each network of tools/sought.sh makes 40% of its lines as Tetrises and searches as many moves as the start does above -14.6. WORK/settings: name, price, threshold. No lives are read.
Each try is 2M pieces of ordinary play with the search on, on the same pieces for all; WORK/tries.csv keeps them."""
import csv, math, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
W = sys.argv[1]; F = os.environ['FLAGS']; B = W + '/judge'; X = B + '/doomboth'
subprocess.run(['make', '-s', 'ARCH=native', 'CAP=1', 'WIDTH=24', 'SPATIAL=1', 'DELTA=2', f'BUILD={B}', f'CFLAGS={F} -DLONG_CYCLE=1', X], check=True)
def play(n, price, above, search=3):
    def one(i):
        e = {**os.environ, 'PRICE': repr(price), 'SEARCH_ABOVE': repr(above), 'TIMED': '1', **({'SEARCH': str(search), 'SEARCHED': '1'} if search else {})}
        r = subprocess.run([X, 'spells', f'{W}/{n}.bin', str(700 + i), '500000', '-13', f'{W}/spells-{i}'], env=e, text=True, capture_output=True, check=True); return [int(x) for x in r.stdout.split(',')] + [float(x) for x in r.stderr.split(',')]
    r = [sum(x) for x in zip(*ThreadPoolExecutor(4).map(one, range(4)))]; row = (n, search, price, above, r[0], 400 * r[2] / r[3], 100 * r[5] / 4, 1e6 * r[4] / r[0])
    csv.writer(open(W + '/tries.csv', 'a')).writerow(row); print(*row, flush=True); return row[5:7]
P0 = 2855364593.917567; rate, share = play('start', P0, -14.6); out = [('start', P0, -14.6)]; assert abs(rate - 40) <= .5
for n in ('sought', 'plain'):
    p, a = P0, -14.6
    for k in range(10):
        r, s = play(n, p, a)
        if abs(r - 40) <= .25 and abs(s / share - 1) <= .08: break
        # a point of rate is about 20% of price (the rate table of the start); the share grows about 2.2 times for each 0.5 of threshold
        p *= math.exp(.2 * max(-4, min(4, r - 40))); a += max(-.6, min(.6, math.log(s / share) * .5 / math.log(2.2)))
    else: sys.exit(n + ' did not settle')
    out.append((n, p, round(a, 3))); play(n, p, a, 0)
play('start', P0, -14.6, 0)
open(W + '/settings.tmp', 'w').write(''.join(f'{n} {p!r} {a}\n' for n, p, a in out)); os.rename(W + '/settings.tmp', W + '/settings')
