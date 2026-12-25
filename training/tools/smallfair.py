"""One more search setting for the benchmark of "How small can the 40% endless network be?" (PLAN.md): one ahead above -14.985, two ahead above a line set by time.

usage: python3 tools/smallfair.py WORK set      on an idle machine; prints and stores the setting for tools/smallnets.sh, before any life"""
import csv, json, math, os, subprocess, sys
from pathlib import Path
os.chdir(Path(__file__).parent.parent); W = Path(sys.argv[1]).resolve() / 'fair'; W.mkdir(parents=True, exist_ok=True)
def run(name, setting, seed, pieces, workers):
    sh = Path('tools/smallnets.sh').read_text(); line = next(l for l in sh.splitlines() if l.strip().startswith(name + ')')); f = line.split('"')[1].split(); model = line.split('M=')[1].split(';')[0]
    out = W / f'{name}-{pieces}.csv'; out.unlink(missing_ok=True); w, r, c, d = f[:4]
    e = {**os.environ, 'SPATIAL': '1', 'DELTA': '2', 'PRUNE_MASS': '.9', 'PRUNER_NET': str(Path('models/pruner/endless-steady40-54-by-losses-1.net').resolve()), 'SEEDS': str(seed), 'WIDTH': w, 'LEVELS': f[6], 'PRUNE_BELOW': f[7],
         'WORK': str(W / f'work-{name}'), 'ONLY': 'play', 'PIECES': str(pieces), 'WORKERS': str(workers), 'FLAGS': f'-DROWF={r} -DCOLF={c} -DHID={d} -DSTART=-10 -DFAST=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1 -DSWIFT=2 -DPRUNED=1'}
    e.pop('TIMES', None); subprocess.run([*(['taskset', '-c', '0'] if workers == 1 else []), sys.executable, 'tools/searchlives.py', str(out), model, f[5], setting], check=True, env=e, stdout=subprocess.DEVNULL)
    x = list(csv.DictReader(out.open()))[-1]; return float(x['us_a_move_busy']), float(x['tetris_rate_pct']), float(x['deeper_pct'])
rival = '3@-16+2x3@-12.8*1.76'; factor = 1.29; line = -13.; tried = []
def rated(line, factor):
    for _ in range(6):
        rate = run('big', f'3@-14.985+2x3@{line}*{factor}', 61, 2000000, 4)[1]; print('rate', line, factor, rate, flush=True)
        if abs(rate - 40.2) < .3: return factor, rate
        factor = round(factor * math.exp((rate - 40.2) / 8), 3)
    sys.exit('no price found')
seed = 220
for go in range(8):
    factor, rate = rated(line, factor); mine = f'3@-14.985+2x3@{line}*{factor}'; logs = []
    for r in range(4):
        seed += 1; t = {n: run(n, s, seed, 200000, 1) for n, s in ((('big', mine), ('s16', rival)), (('s16', rival), ('big', mine)))[r % 2]}; logs.append(math.log(t['big'][0] / t['s16'][0]))
    m = sum(logs) / 4; se = (sum((x - m) ** 2 for x in logs) / 12) ** .5; tried.append(dict(line=line, factor=factor, rate=rate, over_rival=round(math.exp(m), 3), se=round(se, 3), us=t['big'][0], rival_us=t['s16'][0], deeper_pct=t['big'][2])); print(tried[-1], flush=True)
    if abs(m) < .03: break
    line = round(line + max(-.7, min(.7, m * 4)), 2)
else: sys.exit('no line found')
(W / 'setting.json').write_text(json.dumps(dict(setting=mine, tried=tried))); print('setting', mine)
