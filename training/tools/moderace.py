"""Races under kind and unkind pieces (src/moderace.c): Tetrises, topping out and pieces, for players by dealing rules.

usage: python3 tools/moderace.py OUT.csv PLAYERS.txt RULE[,RULE...]

PLAYERS.txt has a line for each: name tool model [LAPSE MISTAKE [PRICE]]. A RULE is a strength from -1 (kind) to 1, or xR for
odds with the best piece R times as likely as the worst, or bB for a budget of B (src/budget.h, by BUDGET_RULE). JUDGE_LIB and JUDGE as in tools/strength.py; JUDGED (survival)
names the judge in the output. Races FIRST (1) to LAST (1024) of LENGTH (340) pieces, WORKERS (4) at once. Every race is kept in
RAW (runs-live/moderace), so a rerun plays only what's missing. KEPT=1 plays nothing and reports what there is. RACES=FILE.csv.gz also
gets a line for each race, for tools/evenmatch.py."""
import collections, csv, gzip, hashlib, math, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
env = os.environ; first, last = int(env.get('FIRST', 1)), int(env.get('LAST', 1024)); raw = Path(env.get('RAW', 'runs-live/moderace')); raw.mkdir(parents=True, exist_ok=True)
judged = env.get('JUDGED', 'survival'); players = [l.split() for l in open(sys.argv[2]) if l.strip() and l[0] != '#']; rules = sys.argv[3].split(','); PART = 128
sha = lambda f: hashlib.sha256(Path(f).read_bytes()).hexdigest()
marks = {f: sha(f) for p in players for f in p[1:3]}; judge = sha(env['JUDGE_LIB']) + sha(env['JUDGE']) + env.get('JUDGE_PRICE', '')
def play(job):
    (name, tool, model, *slip), rule, a = job; e = {k: v for k, v in env.items() if k not in ('RATIO', 'BUDGET', 'LAPSE', 'MISTAKE')}
    e.update(zip(('LAPSE', 'MISTAKE', 'PRICE'), slip)); s = '0'
    if rule[0] == 'x': e['RATIO'] = rule[1:]
    elif rule[0] == 'b': e['BUDGET'] = rule[1:]
    else: s = rule
    f = raw / (hashlib.sha256('|'.join([marks[tool], marks[model], judge if rule[0] in 'xb' or float(rule) else '', rule if rule[0] != 'b' else env['BUDGET_RULE'] + env.get('PLAYER_BUDGET', '') + rule, str(a), *([env['LENGTH']] if env.get('LENGTH', '340') != '340' else []), *slip]).encode()).hexdigest()[:24] + '.csv')
    if not f.exists() and 'KEPT' in env: return name, rule, []
    if not f.exists(): t = f.with_suffix('.tmp'); t.write_text(subprocess.run([tool, env['JUDGE_LIB'], env['JUDGE'], model, s, str(a), str(a + PART - 1), env.get('LENGTH', '340')], env=e, text=True, capture_output=True, check=True).stdout); t.replace(f)
    return name, rule, [list(map(int, l.split(','))) for l in f.read_text().split()]
jobs = [(p, r, a) for r in rules for p in players for a in range(first, last + 1, PART)]; got = collections.defaultdict(list)
with ThreadPoolExecutor(int(env.get('WORKERS', 4))) as pool:
    for n, r, x in pool.map(play, jobs): got[n, r] += x
out = Path(sys.argv[1]); rows = {(r['player'], r['judge'], r['rule'], r['first']): r for r in csv.DictReader(out.open())} if out.exists() else {}
for (n, rule), x in got.items():
    if len(x) < 2: continue
    N = len(x); mean = lambda i: sum(v[i] for v in x) / N; se = lambda i: math.sqrt(sum((v[i] - mean(i)) ** 2 for v in x) / (N - 1) / N)
    rows[n, judged, rule, str(first)] = dict(player=n, judge=judged, rule=rule, first=first, races=N, tetrises=f'{mean(1):.3f}', se=f'{se(1):.3f}', pct_of_max=f'{mean(2) / 1.2 / int(env.get('LENGTH', 340)):.2f}', pct_topped_out=f'{100 * mean(4):.2f}', pieces=f'{mean(3):.1f}', pieces_se=f'{se(3):.1f}')
with out.open('w', newline='') as f: w = csv.DictWriter(f, next(iter(rows.values())).keys(), lineterminator='\n'); w.writeheader(); w.writerows(rows.values())
if 'RACES' in env:
    path = Path(env['RACES']); keep = {}
    if path.exists(): keep = {(r[0], r[1], r[2], int(r[3])): r for r in list(csv.reader(gzip.open(path, 'rt')))[1:]}
    keep.update({(n, judged, rule, v[0]): [n, judged, rule, v[0], v[1], v[8], v[3], v[4]] for (n, rule), x in got.items() for v in x})
    with gzip.open(path, 'wt', newline='') as f: w = csv.writer(f, lineterminator='\n'); w.writerow('player,judge,rule,race,tetrises,last_tetris,pieces,topped_out'.split(',')); w.writerows(keep[k] for k in sorted(keep))
