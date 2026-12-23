"""Games set aside and picked up again: does it move a player's level, and does the rule for restarting still hold?
usage: python3 tools/resume.py DIR level OUT.csv     players quit by the rule of browser/luck.js, then finish some of what they quit
       python3 tools/resume.py DIR rule OUT.csv      of the games the simple rule quits, how many would the best rule have gone on with?
Needs the games and forecasts of tools/newgame.py levels DIR."""
import csv, json, os, subprocess, sys
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from newgame import *
from level import boards, counts, table, D, HERE
SAID = np.maximum.accumulate(table('level') @ np.arange(11))
def player(name): # its average, and two halves of its games
    average = np.concatenate([counts(f'{name}-{s}')[:, 1] for s in (601, 602)]).mean(); t = np.interp(average, SAID, np.arange(201) / 200); return average, games(601, name, 'level', t), games(602, name, 'level', t)
def write(out, rows):
    w = csv.DictWriter(open(out, 'w', newline=''), list(rows[0]), lineterminator='\n'); w.writeheader(); w.writerows(rows)
def rule(out):
    rows = []
    for title, name in RA:
        average, A, B = player(name)
        for n in range(1, 11):
            TA, TB = target(A, n), target(B, n)
            if min(TA[2].sum(), TB[2].sum()) < 60: continue
            start = float(np.median(TB[0][:, 0])); simple = linear(.6, 1, start); best = byKeep(solve(TA)[1], False); either = lambda i, q, h: simple(i, q, h) | best(i, q, h)
            s, b, e = (play(TB, f) for f in (simple, best, either)); g = np.nonzero(s[1] < TB[1])[0]; at = s[1][g]; q = TB[0][g, at]
            on = np.array([best(i, q[k:k + 1], None)[0] for k, i in enumerate(at)]); more = B[0][g, at][:, n + 1:].sum(1) if n < 10 else 0 * q; fresh = np.median(B[0][:, 0, n + 1:].sum(1)) if n < 10 else 1
            rows.append(dict(player=title, average=f'{average:.2f}', goal=n, games_that_reach_it_pct=f'{100 * TB[2].mean():.1f}', set_aside_pct=f'{100 * len(g) / len(s[0]):.0f}', best_rule_would_go_on_pct_of_those=f'{100 * on.mean():.1f}',
                pieces_a_hit_simple=f'{1000 / rate(*s)[0]:.1f}', resuming_those=f'{1000 / rate(*e)[0]:.1f}', best=f'{1000 / rate(*b)[0]:.1f}', worth_resuming_if_the_goal_goes_up_one_pct=f'{100 * (more >= .6 * fresh * (100 - at) / 100).mean():.1f}' if fresh > 1e-3 else ''))
            print(*rows[-1].values(), sep=' | ', flush=True)
    write(out, rows); f = lambda k: np.array([float(r[k]) for r in rows]); x = f('pieces_a_hit_simple'); y = f('resuming_those'); z = f('best')
    print(f"{len(rows)} pairs; simple over best {np.mean(x / z):.3f}, worst {np.max(x / z):.3f}; resuming what the best rule would {np.mean(y / z):.3f}, worst {np.max(y / z):.3f}; share {np.mean(f('best_rule_would_go_on_pct_of_those')):.1f}% mean, {np.max(f('best_rule_would_go_on_pct_of_those')):.1f}% most")
def cells(b): return ''.join(map(str, (b['rows'][:, None] >> np.arange(9, -1, -1) & 1).ravel()))
def level(out, histories=100):
    rng = np.random.default_rng(12); lines = []; data = {}
    for title, name in RA:
        average, _, B = player(name); b = boards(f'{name}-602'); at = np.full((len(B[2]), 101), -1); at[b['game'].astype(int), 100 - b['left'].astype(int)] = np.arange(len(b)); data[name] = average, B, b, at
    def quits(name, goal, start): # every game of a player after a goal: where it's quit (or -1), the chance there, and the final count
        average, B, b, at = data[name]; T = target(B, goal); _, end = play(T, linear(.6, 1, start)); q = end < T[1]; return [(b[at[g, end[g]]] if q[g] else None, T[0][g, end[g]] if q[g] else 0, int(B[3][g])) for g in range(len(end))]
    pairs = [(t, [n]) for t, n in RA] + [('two moods: strong, slipping 12.6% or not', ['rA', 'rD']), ('two moods: 1,003 weights or strong, slips 12.6%', ['rE', 'rA'])]
    for title, names in pairs:
        average = np.mean([data[n][0] for n in names])
        for goal in (int(np.ceil(average)) + 1, int(np.ceil(average)) + 2):
            made = np.mean([(data[n][1][3] >= goal).mean() for n in names])
            if goal > 10 or made < .005: continue
            t = np.interp(average, SAID, np.arange(201) / 200); start = float((table('level')[int(round(t * 200))])[goal:].sum()); pool = [quits(n, goal, start) for n in names]
            for size in (30, 100):
                for _ in range(histories):
                    h = [(lambda p: p[rng.integers(len(p))])(pool[rng.integers(len(pool))]) for _ in range(size)]; left = [i for i, g in enumerate(h) if g[0] is not None]; third = len(left) // 3
                    ways = {'all played out': left, 'quit and left': [], 'best third finished': sorted(left, key=lambda i: -h[i][1])[:third], 'a third at random finished': list(rng.permutation(left)[:third]), 'the third that ends best finished': sorted(left, key=lambda i: -h[i][2])[:third]}
                    for way, done in ways.items(): lines.append(json.dumps([f'{title}|{goal}|{100 * made:.1f}|{100 * len(left) / size}|{way}', average, 20, [g[2] if g[0] is None or i in done else [int(g[0]['left']), int(g[0]['made']), cells(g[0])] for i, g in enumerate(h)]]))
    f = f'{D}/n/resume'; open(f + '.txt', 'w').write('\n'.join(lines) + '\n'); print(len(lines), 'histories', flush=True); R = {}
    for l in subprocess.run(['node', HERE + '/tools/lucklevel.js', f + '.txt'], check=True, capture_output=True, text=True, env={**os.environ, 'VARYING': '1'}).stdout.strip().split('\n'):
        name, truth, half, size, got = l.split(';'); title, goal, made, q, way = name.split('|'); R.setdefault((title, truth, goal, made, size, way), []).append((float(got), float(q)))
    rows = []
    for (title, truth, goal, made, size, way), v in R.items():
        v = np.array(v); base = np.array(R[title, truth, goal, made, size, 'quit and left']); d = v[:, 0] - base[:, 0]
        rows.append(dict(player=title, average=f'{float(truth):.2f}', goal=goal, games_that_reach_it_pct=made, games=size, quit_pct=f'{v[:, 1].mean():.0f}', way=way, level=f'{v[:, 0].mean():.2f}', against_leaving_them=f'{d.mean():+.3f}', its_error=f'{d.std() / len(d) ** .5:.3f}', typical_miss=f'{np.sqrt(np.mean((v[:, 0] - float(truth)) ** 2)):.2f}')); print(*rows[-1].values(), sep=' | ')
    write(out, rows)
if __name__ == '__main__': {'level': level, 'rule': rule}[sys.argv[2]](sys.argv[3])
