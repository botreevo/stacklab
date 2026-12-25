"""What the fits of tools/shared.sh came to: one line a fit, and its share of the way from the random first part to nothing frozen.
usage: python3 tools/sharedread.py WORK [OUT.csv]"""
import csv, glob, math, os, sys
sys.path.insert(0, os.path.dirname(__file__)); import luck
W = sys.argv[1]; rows = {}
judge = {r['net'][:-6]: r for r in csv.DictReader(open(f'{W}/lost.csv')) if r['net'].endswith('-4.bin')}
for f in sorted(glob.glob(f'{W}/play/*.csv')):
    n = os.path.basename(f)[:-4]; goal = n.split('-')[0]
    if goal == 't340':
        g = luck.load(f); k = sorted(g); l = [float(g[x]['luck']) for x in k]; v, e = luck.stat(luck.less([float(g[x]['tetrises']) for x in k], l)[0])
    elif goal == 'ten': v, e = luck.stat([100 * float(r['chance']) for r in csv.DictReader(open(f))])
    else:
        r = open(f).read().splitlines()
        if r[0].startswith('player'): r = dict(zip(r[0].split(','), r[1].split(','))); v = float(r['pieces_per_life']); e = v * float(r['rel_se'])
        else: r = r[0].split(','); v = float(r[3]) / float(r[4]); e = v / math.sqrt(float(r[4]))
        v /= 10; e /= 10 # Tetrises a life
    rows[n] = v, e
out = [['goal', 'cut', 'first_part_from', 'result', 'error', 'share_of_way', 'share_error', 'share_of_way_in_logs', 'value_lost_a_move', 'share_by_value_lost']]
for goal in 't340', 'ten', 'live':
    T = rows[f'{goal}-teacher']; out.append([goal, '', 'teacher', f'{T[0]:.5g}', f'{T[1]:.2g}', '', '', '', 0, '']); C = rows[f'{goal}-0-none-s1']; J = lambda n: float(judge[n + '-s1']['lost'])
    out.append([goal, 0, 'nothing frozen', f'{C[0]:.5g}', f'{C[1]:.2g}', 1, '', 1, J(f'{goal}-0-none'), 1])
    for cut in 592, 64:
        F = rows[f'{goal}-{cut}-random-s1']; d = C[0] - F[0]
        for frm in 'random', 't340', 'ten', 'live':
            n = f'{goal}-{cut}-{frm}'; v, e = rows[n + '-s1']; s = (v - F[0]) / d
            se = math.sqrt(e * e + (s * C[1]) ** 2 + ((1 - s) * F[1]) ** 2) / d if frm != 'random' else 0
            lg = math.log(v / F[0]) / math.log(C[0] / F[0]) if v > 0 and F[0] > 0 else float('nan')
            a, b = J(f'{goal}-{cut}-random'), J(f'{goal}-0-none')
            out.append([goal, cut, frm + (' (its own)' if frm == goal else ''), f'{v:.5g}', f'{e:.2g}', f'{s:.2f}', f'{se:.2f}', f'{lg:.2f}', J(n), f'{(a - J(n)) / (a - b):.2f}'])
w = open(sys.argv[2], 'w', newline='') if len(sys.argv) > 2 else sys.stdout; csv.writer(w, lineterminator='\n').writerows(out)
