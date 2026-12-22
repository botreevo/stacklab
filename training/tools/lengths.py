"""Race a fixed set of players at several lengths, on the same pieces, and summarise the frontier by length.

usage: GEN=<turbostack-gen checkout> RUN1=<run1-gen11900.weights> python3 tools/lengths.py play LENGTH FIRST LAST PLAYER [PLAYER ...]
       python3 tools/lengths.py table OUT.csv        every race found so far, by player and length
       python3 tools/lengths.py take                 first copy in races other tools saved: see TAKE

Players are in PLAYERS below. Finished pieces of work are kept in RACES (default runs-lengths), so the same command
resumes. A Zen network plans at most its own horizon ahead, and the 27K network is shown at
most its 130 lines (about 340 pieces), as in RESULTS.md.
pct_of_max is points over 120 a piece for the race's full length, which is what all Tetrises would earn.
Blocks 100-131 are for confirming players already chosen, and are refused without CONFIRM=1. Give those a RACES_DIR of their own.
"""
import csv, math, os, re, statistics as st, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
RACES = Path(os.environ.get('RACES_DIR', ROOT / 'runs-lengths')).resolve()
RC = 'SPATIAL=1 WIDTH=16 DELTA=2'
SEARCH = '-DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3'
OWN = dict(PRUNER_NET='models/pruner/student-medium.net', PRUNE='99,.8', ADAPT='models/adaptive/student-two-ahead.txt')
THREE = {**OWN, 'ADAPT': 'models/adaptive/run1-three-ahead.txt'}
OLD = dict(PRUNER_NET='models/pruner/run1-medium.net', PRUNE='99,.8', ADAPT='models/adaptive/run1-two-ahead.txt')
STUDENT, SCRATCH = 'models/student-selfplay-14596.bin', 'models/onephase-642556484-27800.bin'
PLAYERS = {}  # name: (make options, CFLAGS, environment, model, µs a move on an idle machine)
def add(name, options, model, us, dial=None, env=None, cflags=''):
    PLAYERS[name] = (options, f'{cflags} {SEARCH}' if dial else cflags, {**env, 'PRICE': str(dial)} if dial else env or {}, model, us)
add('27K greedy', 'GEN', 'RUN1', 47.3)
add('27K adaptive .004', 'GEN', 'RUN1', 658, .004, OLD)
add('27K adaptive .01', 'GEN', 'RUN1', 450, .01, OLD)
add('student greedy', RC + ' CAP=340', STUDENT, 43.5)
for price, us in ((.1, 85), (.01, 315), (.002, 647)): add(f'student dial {price:g}'.replace('0.', '.'), RC + ' CAP=340', STUDENT, us, price, OWN)
add('student three ahead .001', RC + ' CAP=340', STUDENT, 1826, .001, THREE)
for s in 1, 2:
    m = f'models/student-h500-seed{s}-20596.bin'
    add(f'student h500 s{s} greedy', RC + ' CAP=500', m, 43.5, cflags='-DCLOCK=340')
    for price, us in ((.01, 315), (.002, 647)): add(f'student h500 s{s} dial {price:g}'.replace('0.', '.'), RC + ' CAP=500', m, us, price, OWN, '-DCLOCK=340')
add('scratch greedy', RC + ' CAP=340', SCRATCH, 43.5)
add('scratch dial .01', RC + ' CAP=340', SCRATCH, 315, .01, OWN)
# Endless players: no clock, so they don't know a race ends.
PLAYERS['points 3e7 greedy'] = (RC + ' CAP=1 both', '-DSTART=-10', dict(PRICE='3e7'), 'models/both-rc-3e7.bin', None)
PLAYERS['Tetris-only 150k'] = ('WIDTH=32 CAP=1 both', '-DSTART=-10 -DTETRIS_ONLY=1', dict(PRICE='1.8e8', SEARCH='3', SEARCH_ABOVE='-10'), 'models/tetris-150000-1.bin', 15.2)
# Is the student's pruner fair to a network it wasn't fitted to? Best 3, one ahead, with and without it. Not in the table.
CHECKS = {'check scratch best 3', 'check scratch best 3 unpruned'}
for n in CHECKS: add(n, RC + ' CAP=340', SCRATCH, None, env={} if 'unpruned' in n else OWN, cflags='-DPRUNER=1 -DSEARCH=3')

def horizon(name, length): # pieces it plans ahead, never more than it was trained for. Endless players have no clock.
    o = PLAYERS[name][0]; return '' if o.endswith('both') else min(length, 340 if o == 'GEN' else int(o.split('CAP=')[1]))
def slug(name): return name.replace(' ', '-').replace('.', '')
def build(name, length):
    options, cflags, *_ = PLAYERS[name]; d = RACES / 'build' / f'{slug(name)}-{length}'
    kind = 'both' if options.endswith(' both') else 'race'
    options = f"GENERATOR={os.environ['GEN']}" if options == 'GEN' else options.removesuffix(' both')
    flags = cflags if kind == 'both' else f'{cflags} -DRACE_H={length}'
    subprocess.run(['make', '-s', 'ARCH=native', *options.split(), f'BUILD={d}', f'CFLAGS={flags}', f'{d}/{kind}'], check=True, cwd=ROOT)
    return d / kind
def play(job):
    name, length, block, part, binary = job
    out = RACES / slug(name) / str(length) / f'{block}-{part}.csv'
    if out.exists(): return
    out.parent.mkdir(parents=True, exist_ok=True); _, _, env, model, _ = PLAYERS[name]
    model = os.environ['RUN1'] if model == 'RUN1' else model
    args = [binary, 'race', str(block), str(block), model, env['PRICE'], str(length)] if binary.name == 'both' else [binary, str(block), str(block), model]
    r = subprocess.run(args, cwd=ROOT, env={**os.environ, **env, 'RACES': f'{16*part}-{16*part+15}'}, capture_output=True, text=True)
    assert not r.returncode, r.stderr
    out.with_suffix('.err').write_text(r.stderr); tmp = out.with_suffix('.tmp'); tmp.write_text(r.stdout); tmp.rename(out)
def load(name, length):
    out = {}
    for f in (RACES / slug(name) / str(length)).glob('*.csv'):
        for r in csv.DictReader(f.open()): out[int(r['block']), int(r['race'])] = [int(r[k]) for k in ('points', 'topped', 'tetrises', 'lines', 'pieces')]
    return out
# Races already in results/, checked to be these players: the 1,000-piece ones repeat exactly for the student.
TAKE = [('long-races.csv', dict(player=p), n) for p, n in (('generator-greedy', '27K greedy'), ('generator-adaptive-0.01', '27K adaptive .01'),
        ('student-greedy', 'student greedy'))]
# The searches at 10,000 pieces, played after 00101f7: before it a Zen network's pruner was told one line was left in long races.
TAKE += [('long-races.csv', dict(player=p, race_pieces='10000'), n) for p, n in (('student-adaptive-0.01', 'student dial .01'),
         ('horizon-500-seed1-adaptive-0.01', 'student h500 s1 dial .01'), ('horizon-500-seed2-adaptive-0.01', 'student h500 s2 dial .01'))]
TAKE += [('student-horizon-500.csv', dict(horizon='500', seed=str(s), updates='20596', planning_horizon='500'), f'student h500 s{s} greedy') for s in (1, 2)]
def take():
    for file, want, name in TAKE:
        parts = {}
        for r in csv.DictReader(open(ROOT / 'results' / file)):
            if all(r[k] == v for k, v in want.items()): parts.setdefault((r.get('race_pieces') or r['game'], int(r['block']), int(r['race']) // 16), []).append(r)
        for (length, block, part), rows in parts.items():
            out = RACES / slug(name) / length / f'{block}-{part}.csv'
            if len(rows) != 16 or out.exists(): continue
            out.parent.mkdir(parents=True, exist_ok=True); tmp = out.with_suffix('.tmp')
            with tmp.open('w', newline='') as f:
                w = csv.DictWriter(f, 'block race points topped tetrises lines pieces'.split(), extrasaction='ignore', lineterminator='\n'); w.writeheader(); w.writerows(rows)
            tmp.rename(out)
def networks(name, length): # networks a move spent on search, from the races played here
    n = moves = 0
    for f in (RACES / slug(name) / str(length)).glob('*.err'):
        m = re.search(r'([\d.]+) networks/move \(search only\), (\d+) moves', f.read_text())
        if m: n += float(m[1]) * int(m[2]); moves += int(m[2])
    return n / moves if moves else None
def timed(name, length): # results/timing/lengths.csv: one process at a time on a quiet machine, players taking turns
    v = [(float(r['us_per_move']), int(r['moves'])) for r in csv.DictReader(open(ROOT / 'results/timing/lengths.csv')) if (r['player'], r['length']) == (name, str(length))]
    return round(sum(u * m for u, m in v) / sum(m for _, m in v), 1) if v else None
def idle(name, length):
    """Estimated µs a move at this length on the idle machine. The times in PLAYERS are for 340-piece races, and at one price
    a search can use over twice the networks in longer ones. So: greedy time + networks x what one cost at 340 pieces.
    Networks of the student's shape use the student's cost at the same dial."""
    us = PLAYERS[name][4]
    if ' dial ' not in name and ' ahead ' not in name and ' adaptive ' not in name: return us
    base = 47.3 if name.startswith('27K') else 43.5
    same = name if name.startswith('27K') else 'student ' + name[name.index('dial' if ' dial ' in name else 'three'):]
    here, there = networks(name, length), networks(same, 340)
    return round(base + (us - base) * here / there) if here and there else None
def mean(v): return st.mean(v), st.stdev(v) / math.sqrt(len(v))
def table(target):
    global RACES
    rows = rank('ok'); keep = RACES
    if os.environ.get('SPOILED'): RACES = Path(os.environ['SPOILED']); rows += rank('INVALID: pruner bug, fixed in 00101f7'); RACES = keep
    rows.sort(key=lambda r: (r['length'], r['status'] != 'ok', -r['points']))
    with open(target, 'w', newline='') as f:
        w = csv.DictWriter(f, rows[0], lineterminator='\n'); w.writeheader(); w.writerows(rows)
    for r in rows: print(f"{r['length']:>6} {r['player']:26} {r['races']:5} {r['pct_of_max']:5}% ± {r['pct_se']:<5} {r['points']:>9} tet {r['tetris_rate_pct']:5} top {r['topped_pct']:5} dpm {r['deaths_per_million_before_last_50']:6} us {r['us_per_move']:5} vs best {r['minus_best_pct']} ± {r['minus_best_pct_se']}{'' if r['status'] == 'ok' else ' INVALID'}")
def rank(status): # one row per player and length in RACES. Rows that aren't ok are compared with nothing
    rows = []; f = lambda x, d: '' if x == '' else round(x, d)
    for length in sorted({int(p.name) for n in PLAYERS if n not in CHECKS for p in (RACES / slug(n)).glob('*')}):
        got = {n: r for n in PLAYERS if n not in CHECKS and len(r := load(n, length)) > 1}
        best = max(got, key=lambda n: st.mean(x[0] for x in got[n].values()), default='')
        for n, r in got.items():
            v = list(r.values()); score, se = mean([x[0] for x in v]); k = len(v)
            lines, pieces, dead = (sum(x[i] for x in v) for i in (3, 4, 1)); rate = 4 * sum(x[2] for x in v) / lines
            spread = math.sqrt(k / (k - 1) * sum((4 * x[2] - rate * x[3]) ** 2 for x in v)) / lines
            early = sum(x[1] and x[4] <= length - 50 for x in v); lived = sum(min(x[4], length - 50) for x in v); top = dead / k
            both = r.keys() & got[best].keys(); gap = mean([r[i][0] - got[best][i][0] for i in both]) if status == 'ok' and n != best and len(both) > 1 else ('', '')
            rows.append(dict(length=length, player=n, status=status, planning_horizon=horizon(n, length), us_per_move=(status == 'ok' and timed(n, length)) or idle(n, length) or '', timing='measured' if status == 'ok' and timed(n, length) else 'estimated' if idle(n, length) else '', networks_per_move=f(networks(n, length) or '', 1), races=k, blocks=' '.join(map(str, sorted({b for b, _ in r}))),
                pct_of_max=f(score / length / 1.2, 2), pct_se=f(se / length / 1.2, 2), points=f(score, 1), se=f(se, 1), points_per_piece=f(score / length, 2), tetris_rate_pct=f(100 * rate, 2), tetris_rate_se=f(100 * spread, 2),
                topped_pct=f(100 * top, 2), topped_se=f(100 * math.sqrt(top * (1 - top) / (k - 1)), 2), deaths_per_million_before_last_50=f(1e6 * early / lived, 1),
                best_at_length=best if status == 'ok' else '', minus_best_pct=f(gap[0] / length / 1.2 if gap[0] != '' else '', 2), minus_best_pct_se=f(gap[1] / length / 1.2 if gap[1] != '' else '', 2), minus_best=f(gap[0], 1), minus_best_se=f(gap[1], 1), paired_races=len(both)))
    return rows

if __name__ == '__main__':
    if sys.argv[1] == 'take': take(); sys.exit()
    if sys.argv[1] == 'table': table(sys.argv[2]); sys.exit()
    length, first, last = map(int, sys.argv[2:5]); names = sys.argv[5:]
    assert last < 100 or first > 131 or os.environ.get('CONFIRM') == '1', 'blocks 100-131 are for confirmation only'
    RACES.mkdir(parents=True, exist_ok=True); built = {n: build(n, length) for n in names}
    jobs = [(n, length, b, p, built[n]) for b in range(first, last + 1) for n in names for p in range(16)]
    with ThreadPoolExecutor(int(os.environ.get('WORKERS', os.cpu_count()))) as pool: list(pool.map(play, jobs))
