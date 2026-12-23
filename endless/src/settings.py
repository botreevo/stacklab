"""Writes ../player.json for the two dial networks. usage: python3 settings.py TRAINING
The table from Tetris rate to the price of dying and the estimated Tetrises a game come from the training repo's results."""
import csv, json, math, sys, os
T = sys.argv[1]; sys.path.insert(0, T+'/tools'); from dialrates import lookup
FROM, TO, HIGH, START, BEST = 15, 44, 64, 40, 1200
sig = lambda x: float(f'{x:.4g}')
lives = []
for r in csv.DictReader(open(T+'/results/tetris-high-prices.csv')):
    if r['player'].startswith('dial-') and r['player'].endswith('-s2') and r['search'] == '3 above -10':
        lives.append([float(r['tetris_rate_pct'])]+[sig(float(r[k])) for k in ('tetrises_per_life', 'tetrises_per_life_low', 'tetrises_per_life_high', 'pieces_per_life')])
table = T+'/results/dial/rate-table-older-2.csv'
# The high dial thinks on every move, and its table was measured that way, so the slider shows the rate it really plays.
def price(rate):  # its rate falls fast near its end, so this reads across steps that dialrates.lookup would refuse
    rows = sorted((float(r['value_of_life']), float(r['rate_pct'])) for r in csv.DictReader(open(T+'/results/dial/rate-table-high-search-1.csv')))
    for (a, hi), (b, lo) in zip(rows, rows[1:]):
        if lo <= rate <= hi: f = (rate-lo)/(hi-lo); return round(BEST*math.exp(math.log(b)*(1-f)+math.log(a)*f))
    raise ValueError(rate)
keys = ('tetrises_per_life', 'low', 'high', 'pieces_per_life')
games = {round(float(r['value_of_life'])): r for r in csv.DictReader(open(T+'/results/dial/high-rate-games.csv')) if r['seed'] == '1' and r['dial'] == 'high' and r['search'] != 'none'}
point = lambda v: [float(games[v]['tetris_rate_pct'])]+[sig(float(games[v][k])) for k in keys]
# These three can't be told apart, so the page gives them one figure: their mean on a log scale, weighted by precision.
level = [games[v] for v in (98000, 80000, 60000)]; w = [float(r['rel_se'])**-2 for r in level]
mean = lambda k: math.exp(sum(x*math.log(float(r[k])) for x, r in zip(w, level))/sum(w)); e = 1.96*sum(w)**-.5
pooled = [sig(x) for x in (mean(keys[0]), mean(keys[0])*math.exp(-e), mean(keys[0])*math.exp(e), mean(keys[3]))]
high = [[float(level[0]['tetris_rate_pct'])]+pooled, [float(level[2]['tetris_rate_pct'])]+pooled, point(22665), point(5605), point(728)]
# From native, check.js and trainer, in this folder. rates: the target, and the rate over ratePieces with the thinking on.
CHECKED = dict(ratePieces=2000000, rates=[[15, 15.1], [20, 19.7], [30, 30.1], [40, 40.2], [44, 43.9]], pieces=200000, dial=.5, trainerPieces=100000, differ=2,
               highPieces=100000, highs=[[45, 44.2], [50, 50.0], [55, 54.6], [60, 59.4], [64, 63.4]])  # from rates.js, seed 5
json.dump(dict(judge='judge.bin', id='dial-1', start=START, searchAbove=-10, searchTop=3,
    # Another network can take over part of the slider: give each its rates. They must meet without a gap.
    networks=[dict(network='network.bin', low=BEST*4e4, high=BEST*1.2e7, rates=[FROM, TO], prices=[round(BEST*lookup(table, r)) for r in range(FROM, TO+1)],
                   nes=[[15, 1.80], [20, 1.81], [30, 1.84], [40, 1.87], [44, 1.89]],  # pieces a second at NES level 29
                   lives=sorted(lives)),
              dict(network='network-high.bin', low=BEST*3, high=BEST*6e4, discount=.997, reborn=1, searchAbove=-99, rates=[TO+1, HIGH], prices=[price(r) for r in range(TO+1, HIGH+1)],
                   nes=[[45, 1.90], [50, 1.91], [55, 1.93], [60, 1.94], [64, 1.96]], lives=high)],
    checked=CHECKED, marks=[]), open(os.path.dirname(os.path.abspath(__file__))+'/../player.json', 'w'), indent=1)
