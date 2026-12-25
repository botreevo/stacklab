"""Writes endless/player.json in botreevo/stacklab for the slider's two networks. usage: python3 settings.py STACKLAB HANDOVER
HANDOVER is the last whole rate steady40-61-long plays; high-dial-1 plays above it. (Until 25 December this wrote the two dials' settings.)
Every rate's price, search and estimated life comes from the results here."""
import csv, json, math, os, sys
import numpy as np
T = os.path.dirname(os.path.abspath(__file__))+'/../..'; R = T+'/results/'; HAND = int(sys.argv[2]); LOW, TOP, START = 15, 64, 40
TAUGHT = 72000000  # the dearest life high-dial-1 was taught, where it plays about 56.3%
METHOD = .16  # the 95% error of the way of estimating itself, from real deaths against expected ones, on a log scale
rows = lambda f: list(csv.DictReader(open(R+f))) if os.path.exists(R+f) else []
two = lambda name: rows(f'two-networks/{name}.csv')
curve = lambda price: [r for r in rows('real-lives/curve.csv') if r['network'] == 'steady40-61-long' and abs(float(r['price'])/price-1) < 1e-6]
forty = [r for f in ('tetris-steady40-61-long-lives.csv', 'tetris-steady40-61-long-more-lives.csv', 'endless-pruner/lives-longer-55-56.csv') for r in rows(f) if r['setting'] == '3@-16+2x3@-12*1.81']
# Each measured point: its rows, and the log risk above which it looks two ahead and above which every reply is tried.
POINTS = [[(two('L15'), -11.8, -11.8), (two('L20'), -12.2, -12), (curve(16446227067.43535), -13, -12), (forty, -12, -10), (curve(967425121.6138442), -11, -9.7),
           (curve(127700116.053)+two('L55'), -9.5, -8.25), (two('L56'), -8.4, -7.4), (two('L57'), -8.4, -7), (two('L58'), -7.4, -6)],
          [(two('H56'), -8.5, -7.6), (two('H57'), -8.8, -8), (two('H58'), -7.9, -7), (two('H60'), -7.7, -6.8), (two('H64'), -6.7, -6)]]
sig = lambda x: float(f'{x:.4g}')
def pool(r):
    w = np.array([float(x['rel_se'])**-2 for x in r]); mean = lambda f: math.exp(sum(a*math.log(f(x)) for a, x in zip(w, r))/sum(w))
    life = mean(lambda x: float(x['tetrises_per_life'])); e = math.hypot(1.96*sum(w)**-.5, METHOD); rate = np.mean([float(x['tetris_rate_pct']) for x in r])
    return [round(float(rate), 2)]+[sig(x) for x in (life, life*math.exp(-e), life*math.exp(e), life/np.mean([float(x['tetrises_per_piece']) for x in r]))]
def prices(net, rates):
    """The price of dying for each rate: from games at many prices, on a log scale. For the first network straight lines between the long ones, for the second a smooth curve."""
    data = [(100*4*int(r['tetrises'])/int(r['lines']), math.log(float(r['price'])), int(r['lines'])) for r in rows('two-networks/prices.csv') if r['network'] == 'LH'[net]]
    data += [(float(r['tetris_rate_pct']), math.log(float(r['price'])), .4*float(r['pieces'])) for p, *_ in POINTS[net] for r in p]
    data += [(float(r['rate_pct']), math.log(float(r['price'])), .4*float(r['pieces'])) for r in rows('two-networks/page-rates.csv') if r['network'] == 'LH'[net]]  # the page's own player
    x, y, n = map(np.array, zip(*data)); out = []
    long = sorted((np.average(x[(y == p) & (n > 3e5)], weights=n[(y == p) & (n > 3e5)]), p) for p in set(y[n > 3e5]))
    for t in rates:
        if net == 0: out.append(math.exp(np.interp(t, *zip(*long)))); continue  # straight between the long measurements, a few points apart
        w = np.sqrt(n*np.exp(-.5*((x-t)/3)**2)); A = np.vander(x-t, 3)
        out.append(math.exp(np.linalg.lstsq(A*w[:, None], y*w, rcond=None)[0][-1]))
    if net == 1: out = [min(p, TAUGHT) for p in out]
    assert all(a > b for a, b in zip(out, out[1:])), out
    return out
networks = []
for k, (first, last, told) in enumerate(((LOW, HAND, dict(low=1, high=10, discount=.99, reborn=0)), (HAND+1, TOP, dict(low=3600, high=72000000, discount=.997, reborn=1)))):
    rates = range(first, last+1); at = [(pool(r), a, b) for r, a, b in POINTS[k] if r]; x = [p[0] for p, *_ in at]
    levels = [np.interp(rates, x, [q[i] for q in at]).round(2).tolist() for i in (1, 2)]
    pr = prices(k, rates); plays = {}
    if k and pr[0] == TAUGHT: plays = dict(plays={first: round(pool(two('H56'))[0], 1)})  # the slider's lowest stop here is called what it really plays
    networks.append(dict(network=f'network-{k+1}.bin', pruner=f'pruner-{k+1}.bin', **told, rates=[first, last], **plays, settings=[[sig(p), float(a), float(b)] for p, a, b in zip(pr, *levels)], lives=[p for p, *_ in at]))
page = sys.argv[1]+'/endless/player.json'
checked = json.load(open(page)).get('checked', {}) if os.path.exists(page) else {}  # kept as it is: from rates.js in stacklab's endless/src
json.dump(dict(judge='judge.bin', id='two-1', start=START, keep=3, next=3, odds=.9, networks=networks, checked=checked), open(page, 'w'), indent=1)
for n in networks:
    print(n['network'], n['rates'])
    for t, s in zip(range(n['rates'][0], 99), n['settings']): print(' ', t, s)
    for l in n['lives']: print('  lives', l)
