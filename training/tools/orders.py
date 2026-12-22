"""Does a judge know which next piece is truly worst and best? And how much is at stake?

usage: python3 tools/orders.py OUT.csv NAME=BOARDS.csv[,BOARDS.csv...] ... -- JUDGE=LIB:MODEL[:PRICE] ...

BOARDS come from src/orders.c. A judge is a library from tools/modebuild.sh and its network, PRICE for judgeboth.so, PRICE:BUDGET for
judgebudget.so (a player's or modifier's file), or fixed:IJTLOSZ, the same order on every board, best first.
"True" is Tetrises over the pieces played on (by = tetrises), or the share of plays that top out (by = survival).
With LIFE=v, also Tetrises less v for each play that tops out (by = worth). Where a piece is chosen by its result, it is chosen on half of the
batches and scored on the other half, both ways round, so luck doesn't inflate the gap. Columns:
  gap            Tetrises, or chance of topping out, from the truly worst piece to the truly best
  worst, best    how often the judge's pick is the one that came out worst or best
  worst_ok, best_ok   the same, or not clearly different from it (paired t over 20 batches, 95%)
  harm, help     Tetrises a piece picked by the judge costs or gives against the average piece
  harm_max, help_max  the same for the truly worst and best piece
  harm_share, help_share  harm / harm_max and help / help_max, with 95% intervals from resampling boards
  stake          rank correlation over boards of the gap the judge foresees with the true one: does it know when the piece matters?
                 Its gap is the spread of its values, or of log risk for a survival judge
  rank           average rank correlation of the judge's order with the true one
  kind_B, unkind_B    Tetrises gained or lost a piece when a budget of B is spent by the judge's worths and the rule `rarer`
                 of src/budget.h: odds in proportion to 1/x. _max is the same by the true worths, and _share the part of it reached
Next to OUT.csv, OUT-boards.csv has a row for each board: every piece's Tetrises, deaths and judges' ranks."""
import csv, ctypes, math, os, random, subprocess, sys
from pathlib import Path
if sys.argv[1] == 'rate':                             # in its own process: a library holds one network
    lib = ctypes.CDLL(os.path.abspath(sys.argv[2])); lib.judgeOpen(sys.argv[3].encode()); lib.judgeRisks.argtypes = [ctypes.POINTER(ctypes.c_uint16), ctypes.POINTER(ctypes.c_double)]
    for line in sys.stdin:
        x = (ctypes.c_double * 7)(); lib.judgeRisks((ctypes.c_uint16 * 20)(*[int(line[3 * i:3 * i + 3], 16) for i in range(20)]), x); print(*x)
    sys.exit()
cut = sys.argv.index('--'); out = Path(sys.argv[1]); mean = lambda v: sum(v) / len(v)
def rate(spec, rows):
    if spec.startswith('fixed:'): return [[float(spec[6:].index(p)) for p in 'IOJLSZT'] for _ in rows]
    lib, model, *price = spec.split(':')
    text = subprocess.run([sys.executable, __file__, 'rate', lib, model], input='\n'.join(rows) + '\n', text=True, capture_output=True, check=True, env={**os.environ, **dict(zip(('JUDGE_PRICE', 'BUDGET'), price))}).stdout
    return [list(map(float, l.split())) for l in text.split('\n') if l]
def ranks(v): o = sorted(range(7), key=lambda i: v[i]); return [o.index(i) for i in range(7)]
def spearman(a, b):
    def place(v): o = sorted(range(len(v)), key=lambda i: v[i]); r = [0] * len(v); [r.__setitem__(i, k) for k, i in enumerate(o)]; return r
    a, b = place(a), place(b); m = (len(a) - 1) / 2; return sum((x - m) * (y - m) for x, y in zip(a, b)) / sum((x - m) ** 2 for x in a)
def foreseen(x): return math.log(max(x) / min(x)) if min(x) > 0 and max(x) <= 1.5 else max(x) - min(x)
def rarer(budget, worth):                             # ruleRarer in src/budget.h
    v = [w if budget > 0 else -w for w in worth]; low, top = min(v), max(v)
    if not top > low: return [1 / 7] * 7
    v = [(x - low) / (top - low) for x in v]; level = mean(v)
    for _ in range(100):
        root = [math.sqrt(level - x) if x < level else 0 for x in v]; used, total, c = [], 0, 0
        for k in sorted((i for i in range(7) if root[i] > 0), key=lambda i: -root[i]):
            new = (abs(budget) + len(used) + 1) / (total + root[k])
            if new * root[k] <= 1: break
            used.append(k); total += root[k]; c = new
        odds = [1 / (c * root[i]) if i in used else 1 for i in range(7)]; z = sum(odds); odds = [o / z for o in odds]; now = sum(o * x for o, x in zip(odds, v))
        if abs(now - level) < 1e-12: break
        level = now
    return odds
def differ(a, b):                                     # paired t over batches
    d = [x - y for x, y in zip(a, b)]; m = mean(d); s = math.sqrt(sum((x - m) ** 2 for x in d) / (len(d) - 1) / len(d)); return abs(m) > 2.093 * s if s else m != 0
summary, boards, life = [], [], float(os.environ.get('LIFE', 0))
for spec in sys.argv[2:cut]:
    name, files = spec.split('=', 1); data = []
    for f in files.split(','):
        for r in csv.reader(open(f)):
            v = list(map(int, r[4:])); n = len(v) // 14; t = [[v[2 * (7 * g + q)] for g in range(n)] for q in range(7)]; d = [[-v[2 * (7 * g + q) + 1] for g in range(n)] for q in range(7)]
            data.append((r, t, d, [[a + life * b for a, b in zip(x, y)] for x, y in zip(t, d)]))
    each = int(os.environ.get('TIMES', 800)) / n      # plays in a batch
    judges = {j.split('=', 1)[0]: rate(j.split('=', 1)[1], [r[3] for r, *_ in data]) for j in sys.argv[cut + 1:]}
    def one(i, x, by=1):
        t = data[i][by]; whole = [mean(v) / each for v in t]; w, b = whole.index(min(whole)), whole.index(max(whole)); res = {}
        avg = mean(whole); lo = hi = 0
        for h in (0, 1):
            A = [mean(v[h::2]) / each for v in t]; B = [mean(v[1 - h::2]) / each for v in t]; lo += (mean(B) - B[A.index(min(A))]) / 2; hi += (B[A.index(max(A))] - mean(B)) / 2
        res.update(gap=lo + hi, harm_max=lo, help_max=hi)
        jw, jb = x.index(max(x)), x.index(min(x)); a, c = ranks([-v for v in whole]), ranks(x)
        res.update(worst=jw == w, best=jb == b, worst_ok=not differ(t[jw], t[w]), best_ok=not differ(t[jb], t[b]), harm=avg - whole[jw], help=whole[jb] - avg, rank=1 - 6 * sum((p - q) ** 2 for p, q in zip(a, c)) / 336)
        for size in (3, 10):
            for word, sign in (('kind', 1), ('unkind', -1)):
                value = lambda o, v: sign * (sum(p * y for p, y in zip(o, v)) - mean(v)); best = 0
                for h in (0, 1): best += value(rarer(sign * size, [mean(v[h::2]) for v in t]), [mean(v[1 - h::2]) / each for v in t]) / 2
                res.update({f'{word}_{size}': value(rarer(sign * size, [-y for y in x]), whole), f'{word}_{size}_max': best})
        return res
    for by, (j, xs) in [(by, x) for by in (1, 2, 3) for x in judges.items()]:
        res = [one(i, x, by) for i, x in enumerate(xs)]; m = {k: mean([float(r[k]) for r in res]) for k in res[0]}; row = dict(player=name, by=('', 'tetrises', 'survival', 'worth')[by], judge=j, boards=len(res))
        if by == 3 and not life or by == 2 and sum(map(sum, (v for _, _, d, _ in data for v in d))) > -1000: continue   # too few deaths to say
        row.update({k: round(m[k], 4) for k in ('gap', 'worst', 'worst_ok', 'best', 'best_ok', 'harm', 'harm_max', 'help', 'help_max')}); rng = random.Random(1)
        for k in ('kind_3', 'kind_10', 'unkind_3', 'unkind_10'): row.update({k: round(m[k], 4), k + '_max': round(m[k + '_max'], 4)})
        for k in ('harm', 'help', 'kind_3', 'kind_10', 'unkind_3', 'unkind_10'):
            z = sorted((lambda s: sum(r[k] for r in s) / (sum(r[k + '_max'] for r in s) or 1))(rng.choices(res, k=len(res))) for _ in range(2000))
            row.update({f'{k}_share': round(m[k] / (m[k + '_max'] or 1), 3), f'{k}_share_low': round(z[50], 3), f'{k}_share_high': round(z[1949], 3)})
        row['rank'] = round(m['rank'], 3); row['stake'] = '' if ':fixed' in j or j == 'fixed' else round(spearman([foreseen(x) for x in xs], [r['gap'] for r in res]), 3); summary.append(row)
    first = [one(i, x) for i, x in enumerate(next(iter(judges.values())))]
    for i, (r, t, d, _) in enumerate(data):
        se = []
        for q in range(7): v = [t[q][g] - mean([t[p][g] for p in range(7)]) for g in range(n)]; m = mean(v); se.append(math.sqrt(sum((x - m) ** 2 for x in v) / (n - 1) / n) / each)
        boards.append(dict(player=name, seed=r[0], board=r[1], age=r[2], rows=r[3], gap=round(first[i]['gap'], 4), **{f'tetrises_{p}': round(mean(t[q]) / each, 4) for q, p in enumerate('IOJLSZT')}, tetrises_se=round(mean(se), 4), **{f'deaths_{p}': -sum(d[q]) for q, p in enumerate('IOJLSZT')}, **{f'{j}_worst_first': ''.join(sorted('IOJLSZT', key=lambda p: -x[i]['IOJLSZT'.index(p)])) for j, x in judges.items()}))
for path, rows in ((out, summary), (out.with_name(out.stem + '-boards.csv'), boards)):
    with path.open('w', newline='') as f: w = csv.DictWriter(f, rows[0], lineterminator='\n'); w.writeheader(); w.writerows(rows)
for r in summary: print(' '.join(f'{k}={v}' for k, v in r.items()))
