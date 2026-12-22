"""Writes ../player.json for a dial network. usage: python3 settings.py TRAINING
The table from Tetris rate to the price of dying and the estimated Tetrises a game come from the training repo's results."""
import csv, json, sys, os
T = sys.argv[1]; sys.path.insert(0, T+'/tools'); from dialrates import lookup
FROM, TO, START, BEST = 15, 44, 40, 1200
sig = lambda x: float(f'{x:.4g}')
lives = []
for r in csv.DictReader(open(T+'/results/tetris-high-prices.csv')):
    if r['player'].startswith('dial-') and r['player'].endswith('-s2') and r['search'] == '3 above -10':
        lives.append([float(r['tetris_rate_pct'])]+[sig(float(r[k])) for k in ('tetrises_per_life', 'tetrises_per_life_low', 'tetrises_per_life_high', 'pieces_per_life')])
table = T+'/results/dial/rate-table-older-2.csv'
# From native, check.js and trainer, in this folder. rates: the target, and the rate over ratePieces with the thinking on.
CHECKED = dict(ratePieces=2000000, rates=[[15, 15.1], [20, 19.7], [30, 30.1], [40, 40.2], [44, 43.9]], pieces=200000, dial=.5, trainerPieces=100000, differ=2)
json.dump(dict(judge='judge.bin', id='dial-1', start=START, searchAbove=-10, searchTop=3,
    # Another network can take over part of the slider: give each its rates. They must meet without a gap.
    networks=[dict(network='network.bin', low=BEST*4e4, high=BEST*1.2e7, rates=[FROM, TO], prices=[round(BEST*lookup(table, r)) for r in range(FROM, TO+1)],
                   nes=[[15, 1.80], [20, 1.81], [30, 1.84], [40, 1.87], [44, 1.89]],  # pieces a second at NES level 29
                   lives=sorted(lives))],
    checked=CHECKED, marks=[]), open(os.path.dirname(os.path.abspath(__file__))+'/../player.json', 'w'), indent=1)
