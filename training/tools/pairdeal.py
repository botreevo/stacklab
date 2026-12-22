"""Do two players on different budgets get the same pieces, and what is that worth? Games of src/moderace.c, by way of dealing.

usage: python3 tools/pairdeal.py OUT.csv PLAYERS.txt A@BUDGET:B@BUDGET ...

PLAYERS.txt as in tools/moderace.py. JUDGE_LIB, JUDGE, BUDGET_RULE as there. GAMES (2048) of 340 pieces, WORKERS (4) at once.
  independent  A's game n against B's game n + 1, dealt by `race`: nothing shared
  race         the same exponentials for both, each at their own odds
  matched      the same piece as often as can be, so B's game is dealt from A's: only with WAYS=race,matched
same is how often the piece is the same while both still play, and after it the same by stretch of the game. ceiling is the most it could be
at the odds they had, on the boards they met. se is the standard error of 1,000 games. drawn is games still level after the tie-break,
the earlier last Tetris; level_tetrises those with equal Tetrises."""
import csv, math, os, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
env = os.environ; N = int(env.get('GAMES', 2048)); W = int(env.get('WORKERS', 4)); PART = 128
players = {l.split()[0]: l.split()[1:] for l in open(sys.argv[2]) if l.strip()}; cuts = [0, 20, 50, 100, 200, 340]; tmp = tempfile.mkdtemp(); out = []
def play(who, first, dealing, follow=None):
    name, b = who.split('@'); tool, model, *slip = players[name]; f = f'{tmp}/{who}-{first}-{dealing}'
    e = dict(env, BUDGET=b, DEALING=dealing, TRACE=f, FOLLOW=follow or ''); e.update(zip(('LAPSE', 'MISTAKE', 'PRICE'), slip))
    r = subprocess.run([tool, env['JUDGE_LIB'], env['JUDGE'], model, '0', str(first), str(first + PART - 1), '340'], env=e, text=True, capture_output=True, check=True).stdout
    return {int(v[0]): (1000 * int(v[1]) - int(v[8]), int(v[1])) for v in (l.split(',') for l in r.split())}, f
def trace(f):
    g = {}
    for l in open(f): v = l.split(','); g[int(v[0]), int(v[1])] = (v[2], [float(x) for x in v[3:]])
    return g
def part(job):
    a, b, first, way = job; x, fa = play(a, first, 'race' if way == 'race' else 'line'); y, fb = play(b, first, way, fa); s, t = trace(fa), trace(fb); same = [[0, 0, 0.] for _ in cuts[1:]]
    for k in s:
        if k in t:
            c = same[next(i for i, z in enumerate(cuts[1:]) if k[1] < z)]; c[0] += 1; c[1] += s[k][0] == t[k][0]; c[2] += sum(map(min, s[k][1], t[k][1]))
    os.remove(fa); os.remove(fb); return x, y, same
def row(match, way, x, y, same, shift=0):
    k = sorted(x); pairs = [(x[r], y[k[(i + shift) % len(k)]]) for i, r in enumerate(k)]; w = [(p > q) + .5 * (p == q) for (p, _), (q, _) in pairs]; d = [p - q for (_, p), (_, q) in pairs]; n = len(w)
    sd = lambda v: math.sqrt(sum((i - sum(v) / n) ** 2 for i in v) / (n - 1)); se = lambda v: sd(v) / math.sqrt(1000)
    tot = [sum(c[i] for c in same) for i in range(3)] if same else None
    r = dict(match=match, dealing=way, games=n, first_wins=f'{sum(w) / n:.3f}', se_wins=f'{se(w):.4f}', tetris_difference=f'{sum(d) / n:.2f}', se_difference=f'{se(d):.3f}', drawn_pct=f'{100 * sum(v == .5 for v in w) / n:.2f}', level_tetrises_pct=f'{100 * sum(v == 0 for v in d) / n:.1f}',
             same_pct=f'{100 * tot[1] / tot[0]:.1f}' if tot else '', ceiling_pct=f'{100 * tot[2] / tot[0]:.1f}' if tot else '')
    for i, c in enumerate(cuts[1:]): r[f'same_{cuts[i] + 1}_{c}'] = f'{100 * same[i][1] / same[i][0]:.1f}' if same and same[i][0] else ''
    out.append(r); print(*r.values(), flush=True)
for match in sys.argv[3:]:
    a, b = match.split(':')
    for way in env.get('WAYS', 'race').split(','):
        x, y, same = {}, {}, [[0, 0, 0.] for _ in cuts[1:]]
        with ThreadPoolExecutor(W) as pool:
            for p, q, s in pool.map(part, [(a, b, f, way) for f in range(1, N + 1, PART)]):
                x.update(p); y.update(q); same = [[i + j for i, j in zip(u, v)] for u, v in zip(same, s)]
        if way == 'race': row(match, 'independent', x, y, None, 1)
        row(match, way, x, y, same)
with open(sys.argv[1], 'w', newline='') as f: w = csv.DictWriter(f, out[0].keys(), lineterminator='\n'); w.writeheader(); w.writerows(out)
