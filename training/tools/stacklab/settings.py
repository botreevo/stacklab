"""Writes endless/player.json in botreevo/stacklab for the two dial networks. usage: python3 settings.py STACKLAB
The table from Tetris rate to the price of dying and the estimated Tetrises a game come from the results here."""
import csv, json, math, sys, os
T = os.path.dirname(os.path.abspath(__file__))+'/../..'; sys.path.insert(0, T+'/tools'); from dialrates import lookup
FROM, TO, HIGH, START, BEST = 15, 44, 64, 40, 1200
sig = lambda x: float(f'{x:.4g}')
# Each rate was replayed on two seeds, pooled by precision on a log scale. Neighbours out of order can't be told apart, so
# they share one figure. With the thinking on, as on the page, at the slider's own settings.
LIFE = ('tetrises_per_life', 'pieces_per_life'); groups = []
for t in sorted({int(r['target_pct']) for r in csv.DictReader(open(T+'/results/tetris-larger-dial-demo.csv'))}):
    r = [r for r in csv.DictReader(open(T+'/results/tetris-larger-dial-demo.csv')) if int(r['target_pct']) == t]
    groups.append(([t], r))
def pool(rows):
    w = [float(r['rel_se'])**-2 for r in rows]; m = [math.exp(sum(x*math.log(float(r[k])) for x, r in zip(w, rows))/sum(w)) for k in LIFE]; e = 1.96*sum(w)**-.5
    return [sig(x) for x in (m[0], m[0]*math.exp(-e), m[0]*math.exp(e), m[1])]
i = 0
while i+1 < len(groups):  # a lower rate must not show fewer Tetrises a game
    if pool(groups[i][1])[0] < pool(groups[i+1][1])[0]: groups[i:i+2] = [(groups[i][0]+groups[i+1][0], groups[i][1]+groups[i+1][1])]; i = max(0, i-1)
    else: i += 1
lives = [[rate]+pool(rows) for rates, rows in groups for rate in rates]
table = T+'/results/dial/rate-table-larger-2.csv'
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
# From native, check.js and trainer, in stacklab's endless/src, and trainer.c here. rates: the target, and the rate over ratePieces with the thinking on.
CHECKED = dict(ratePieces=2000000, rates=[[15, 14.9], [20, 20.0], [30, 30.0], [40, 39.8], [44, 44.0]], pieces=200000, dial=.5, trainerPieces=200000, differ=0,
               highPieces=100000, highs=[[45, 44.2], [50, 50.0], [55, 54.6], [60, 59.4], [64, 63.4]])  # from rates.js, seed 5
# The long games' settings aren't on the slider and don't come from these tables, so they are kept as they are.
page = sys.argv[1]+'/endless/player.json'; long = {k: v for k, v in json.load(open(page)).items() if k == 'long'}
json.dump(dict(judge='judge.bin', id='dial-2', start=START, searchAbove=-10, searchTop=3,
    # Another network can take over part of the slider: give each its rates. They must meet without a gap.
    networks=[dict(program='player-large.wasm', network='network-large.bin', low=BEST*4e4, high=BEST*4e7, rates=[FROM, TO], prices=[round(BEST*lookup(table, r)) for r in range(FROM, TO+1)],
                   lives=sorted(lives)),
              dict(program='player.wasm', network='network-high.bin', low=BEST*3, high=BEST*6e4, discount=.997, reborn=1, searchAbove=-99, rates=[TO+1, HIGH], prices=[price(r) for r in range(TO+1, HIGH+1)],
                   lives=high)],
    checked=CHECKED, **long), open(page, 'w'), indent=1)
