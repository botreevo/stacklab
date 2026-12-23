"""Luck by the pieces for a browser: see browser/README.md. Follows tools/level.py DIR fit, whose games and networks it uses. DIR is from tools/levelbuild.sh.
usage: python3 tools/luckpack.py DIR strengths [GAMES] | pack PULLS | compare [BOARDS] | examples | honest BOARDS OUT.csv | levels OUT.csv | check PULLS GAMES OUT.csv"""
import csv, json, os, subprocess, sys
import numpy as np
from level import *
import levelvary as V
def shell(lines): subprocess.run(['xargs', '-P4', '-d', '\n', '-n1', 'sh', '-c', 'eval "$0"'], input='\n'.join(lines), text=True, check=True)
LEVEL = D + '/n/level.net'; REFERENCE = 4.5 / 8 # whose chances luck moves, for everyone: setting 4.5, which is a player who averages 4.2
HALVES = np.arange(-4, 5) / 2; RULE = os.environ.get('RULE', 'steady'); DEALT = f'{D}/dealt-{RULE}'
def begin(): # the reference's chances of each count at the start, and each count's place on the bell curve
    p = table('level')[round(REFERENCE * 200)]; p = p / p.sum(); cut = [-8.] + [N.inv_cdf(min(max(v, 1e-15), 1 - 1e-15)) for v in np.cumsum(p)[:-1]] + [8.]
    return p, np.array([(N.pdf(a) - N.pdf(b)) / max(q, 1e-12) for a, b, q in zip(cut, cut[1:], p)])
def pull(p, theta): return luckWeights(p, theta) # the weight of each count for a pull of theta: the average of exp(theta u - theta^2 / 2) over its stretch
# the player, its shape, how often it slips, its other slips, and its average
PLAY = [('strong, slips 2.5%', 'taught', .025, ''), ('strong, 2% land anywhere', 'taught', .02, 'random'), ('1,003 weights', '1003', 0, ''), ('strong', 'taught', 0, ''), ('strong, slips 6%', 'taught', .06, ''), ('4,178 weights', '4178', 0, ''), ('238 weights', '238', 0, '')]
PLAY = PLAY[:int(os.environ.get('PLAYERS', 99))]
def deals(thetas, seed, games, tag): # a line for each pull
    os.makedirs(DEALT, exist_ok=True); p, u = begin(); w = f'{DEALT}/{tag}.txt'; np.savetxt(w, [u] + [[t] * 11 if RULE == 'steady' else pull(p, t) for t in thetas], fmt='%.9g'); env = f'RULE={RULE} DEALER={D}/dealer.so DEALER_MODEL={MODEL} DEALER_NET={LEVEL}'; parts = 8
    lines = [f'{env} {"MISTAKE=random" if far else ""} {D}/l-{shape} deal {model(shape)} {slip} {REFERENCE} {seed + 100 * i + j} {games // parts} {w} > {DEALT}/{tag}-{i}-{j}.csv' for j in range(parts) for i, (_, shape, slip, far) in enumerate(PLAY)]
    shell(lines); return [np.concatenate([np.loadtxt(f'{DEALT}/{tag}-{i}-{j}.csv', delimiter=',') for j in range(parts)]) for i in range(len(PLAY))]
def model(shape): return {'taught': MODEL, '13342': HERE + '/results/size/xs-1103189712-16000.bin', '4178': HERE + '/results/size4000/rc15-100000005-steered-40000.bin'}.get(shape, f'{HERE}/models/small/totals-{shape}-642556484-10000.bin')
def places(d, lines): # mean luck of each line, in spreads of the even-odds line, and its error; the last line is even odds
    even = d[d[:, 0] == lines - 1, 4]; return [((x := d[d[:, 0] == i]), (x[:, 4].mean() - even.mean()) / even.std(), x[:, 4].std() / even.std() / len(x) ** .5) for i in range(lines)]
def strengths(games):
    th = [-3.2, -2.4, -1.2, 1.2, 2.4, 3.2, 0]; rows = []
    for (name, *_), d in zip(PLAY, deals(th, 40000, games, 'tune')):
        got = places(d, len(th)); order = np.argsort(th); z = np.array([got[i][1] for i in order]); t = np.array(th)[order]; need = np.interp(HALVES, z, t, left=np.nan, right=np.nan)
        rows.append([name, f'{got[-1][0][:, 2].mean():.2f}', *(f'{v:.2f}' for v in need)]); print(*rows[-1], sep=' | ', flush=True)
PACK = HERE + '/browser'
def pack(pulls): # one file: the strong network, the seven pieces' network, the reference, and each setting's pull, and the place of each count
    p, u = begin(); net = np.fromfile(MODEL, '<f4')[:-65]; level = np.fromfile(LEVEL, '<f4'); os.makedirs(PACK, exist_ok=True)
    n = np.arange(1, 101)[:, None]; clock = np.concatenate([np.exp(-.5 * (np.arange(14) - 13 * np.log1p(n) / np.log1p(340)) ** 2), n / 340, np.ones_like(n)], 1) # clockAt in src/net.h
    said = np.maximum.accumulate(table('level') @ np.arange(11)); marks = np.arange(17) / 2; scale = 8 * np.interp(marks, said, np.arange(201) / 200) # the setting at which the network expects 0, .5, ... 8 from an empty board
    print('settings for averages of 0, .5, ... 8:', np.round(scale, 2))
    G, before = V.draws(); games = np.loadtxt(f'{D}/n/kinds-games.txt'); kinds = np.concatenate([np.fromfile(V.KINDS, '<f4'), np.where(games > 0, np.log(np.maximum(games, 1)), 0), [V.SEEDS[4], len(G) - 29], G[29:].ravel()])
    import strength; S = strength.Levels(), strength.Luck(); kinds = np.concatenate([kinds, *(v.ravel() for f in S for v in (f.start, f.pieces)), S[1].w.ravel(), S[1].z, [8 * strength.STRONG]]) # the kinds of strength: tools/strength.py
    np.concatenate([net, level, scale, [8 * REFERENCE, len(HALVES)], HALVES, pulls, u, clock.ravel(), kinds]).astype('<f4').tofile(PACK + '/luck.bin')
    print('chances of each count for the reference:', np.round(p, 4), 'average', p @ np.arange(11), 'pulls', dict(zip(HALVES, pulls)))
AT = 51833 + 21421 + 17 + 2 + 9 # where the pulls are in luck.bin
def boardsOf(n): # boards of every player, half of them tall
    rng = np.random.default_rng(11); b = np.concatenate([np.fromfile(f'{D}/n/level-{s}.bin', SEEN) for s in (108, 208, 308)]); b = b[b['left'] > 1]; tall = (b['rows'][:, :10] > 0).any(1); return np.concatenate([b[rng.choice(np.nonzero(tall)[0], n // 2, replace=False)], b[rng.choice(len(b), n - n // 2, replace=False)]])
HAND = [('An empty board, before the first piece.', 100, 0, 1, ''), ('The same, unlucky.', 100, 0, -1, ''), ('Luck 0 is exactly even.', 100, 0, 0, ''),
    ('Ready for a Tetris on the right, lucky.', 60, 2, 2, '#########. ' * 5), ('The same, unlucky.', 60, 2, -2, '#########. ' * 5),
    ('J fits the step beside the well, on the right.', 70, 1, 1, '########.. ' + '#########. ' * 3), ('Its mirror image: L fits, on the left.', 70, 1, 1, '..######## ' + '.######### ' * 3),
    ('Tall and awkward: covered holes, a filled well, a ragged top.', 45, 1, 1, '#......... ##...#.... ##.#.##..# ####.##.## ######.### ##.####### #######.## ####.##### ########.# ##.####### #######.## #.########'),
    ('The same, unlucky.', 45, 1, -1, '#......... ##...#.... ##.#.##..# ####.##.## ######.### ##.####### #######.## ####.##### ########.# ##.####### #######.## #.########'),
    ('The last piece luck touches.', 4, 5, 2, '#######... ' + '#########. ' * 6), ('The third piece from the end: even whatever the luck, and yours to settle.', 3, 5, 2, '#######... ' + '#########. ' * 6)]
def examples():
    b = np.zeros(len(HAND), SEEN)
    for e, (_, left, made, _, picture) in zip(b, HAND):
        lines = picture.split(); e['left'], e['made'] = left, made
        for i, l in enumerate(lines): assert len(l) == 10; e['rows'][20 - len(lines) + i] = int(l.replace('#', '1').replace('.', '0'), 2)
    compare(b, [h[3] for h in HAND], [h[0] for h in HAND])
def compare(b, z, notes=None): # the JavaScript against the C. With notes, browser/examples.json gets them with the JavaScript's full-precision odds
    n = len(b); b['slip'] = REFERENCE; b['game'] = 0; f = f'{D}/n/compare'; b.tofile(f + '.bin'); run('after', MODEL, LEVEL, f + '.bin', f + '.f32'); q = np.fromfile(f + '.f32', '<f4').reshape(-1, 7, 11).astype(float); raw = np.fromfile(PACK + '/luck.bin', '<f4')[AT:AT + 20].astype(float); pick = np.searchsorted(HALVES, z)
    o = q @ raw[9:]; o = np.exp(raw[pick][:, None] * (o - o.mean(1, keepdims=True))); o /= o.sum(1, keepdims=True); o[(HALVES[pick] == 0) | (b['left'] <= 3)] = 1 / 7; now = judge('level', b, REFERENCE)
    cells = b['rows'][:, :, None] >> np.arange(9, -1, -1) & 1 # bit 9 of a row is its leftmost cell: see getCell in src/board.h
    json.dump([dict(board=''.join(map(str, c.ravel())), left=int(l), tetrises=int(m), z=float(z), after=x.tolist(), now=y.tolist(), odds=w.tolist()) for c, l, m, z, x, y, w in zip(cells, b['left'], b['made'], HALVES[pick], q, now, o)], open(f + '.json', 'w'))
    print(subprocess.run(['node', HERE + '/tests/luck.js', f + '.json'], check=True, capture_output=True, text=True).stdout)
    if notes:
        got = json.loads(subprocess.run(['node', '-e', 'const fs=require("fs"),b=fs.readFileSync(process.argv[1]+"/luck.bin"),l=require(process.argv[1]+"/luck.js")(b.buffer.slice(b.byteOffset,b.byteOffset+b.length));console.log(JSON.stringify(JSON.parse(fs.readFileSync(process.argv[2])).map(e=>{const s={board:[...e.board].map(Number),left:e.left,tetrises:e.tetrises};return {odds:l.odds(s,e.z),chances:l.chances(s,4.2)}})))', PACK, f + '.json'], check=True, capture_output=True, text=True).stdout)
        lines = [json.dumps(dict(note=t, left=int(e['left']), tetrises=int(e['made']), z=float(v), odds=g['odds'], chances_for_an_average_of_4_2=g['chances'], board=c.ravel().tolist())) for t, e, v, g, c in zip(notes, b, z, got, cells)]
        open(PACK + '/examples.json', 'w').write('[\n' + ',\n'.join(lines) + '\n]\n')
        for t, v, g, e in zip(notes, z, got, b): print(f"{t} {e['left']} left, {e['made']} made, z {v:+}: " + ' '.join(f'{k} {100 * o:.1f}%' for k, o in zip('IOJLSZT', g['odds'])) + f"; expects {np.dot(g['chances'], np.arange(11)):.2f}")
def check(pulls, games, out):
    rows = []; pulls = [*pulls, 0]
    for (name, *_), d in zip(PLAY, deals(pulls, 90000, games, 'check')):
        for z, (x, m, e) in zip([*HALVES, 'even'], places(d, len(pulls))):
            rows.append(dict(player=name, asked=z, games=len(x), luck=f'{m:.3f}', error=f'{e:.3f}', tetrises=f'{x[:, 2].mean():.3f}', topped=f'{x[:, 3].mean():.3f}', **{'lowest odds, median game': f'{np.median(x[:, 6]):.3f}', 'highest odds, median game': f'{np.median(x[:, 7]):.3f}', 'highest odds, any game': f'{x[:, 7].max():.3f}'})); print(*rows[-1].values(), sep=' | ', flush=True)
    w = csv.DictWriter(open(out, 'w', newline=''), list(rows[0]), lineterminator='\n'); w.writeheader(); w.writerows(rows)
def honest(n, out): # what the browser version says against what happened, on n boards of each player's fresh games
    rng = np.random.default_rng(3); jobs = []; rows = []; bins = []
    for p in PLAYERS:
        b = boards(f'test{p}-7001'); b = b[np.sort(rng.choice(len(b), n, replace=False))]; average = counts(f'set{p}-7101')[:, 1].mean(); f = f'{D}/n/honest-{p}'; b.tofile(f + '.bin'); jobs.append((p, b, average, f))
    shell([f'node {HERE}/tools/luckhonest.js {f}.bin {average} {f}.f32' for _, _, average, f in jobs])
    for p, b, average, f in jobs:
        q = np.fromfile(f + '.f32', '<f4').reshape(-1, 11).astype(float); e, o, at = events(q, b, possible(b)); L = b['left'][at]; r = dict(player=PLAYERS[p], average=f'{average:.2f}')
        for name, lo, hi in STRETCH: k = (L >= lo) & (L <= hi); r['gap ' + name] = f'{gap(e[k], o[k]):.1f}'
        r['mean said'] = f'{(q @ np.arange(11)).mean():.2f}'; r['mean made'] = f"{b['final'].mean():.2f}"; rows.append(r); print(*r.values(), sep=' | ')
        for i in range(10):
            k = np.minimum((e * 10).astype(int), 9) == i
            if k.sum() >= 50: bins.append(dict(player=PLAYERS[p], said=f'{i}0-{i + 1}0%', events=k.sum(), said_mean=f'{100 * e[k].mean():.1f}', happened=f'{100 * o[k].mean():.1f}'))
    for name, R in ((out, rows), (out[:-4] + '-bins.csv', bins)): w = csv.DictWriter(open(name, 'w', newline=''), list(R[0]), lineterminator='\n'); w.writeheader(); w.writerows(R)
def levels(out, histories=150): # the browser version's level against the truth: from finished games, with bad games quit, and for a player getting better
    rng = np.random.default_rng(4); lines = [[] for _ in range(4)]; add = lambda *a: lines[rng.integers(4)].append(json.dumps(a))
    for p in PLAYERS:
        b = boards(f'test{p}-7001'); average = counts(f'set{p}-7101')[:, 1].mean(); g = b['game'].astype(int); n = g.max() + 1; final = np.zeros(n, int); final[g] = b['final']; goal = min(9, int(np.ceil(average)) + 1)
        i = int(np.abs(table('level') @ np.arange(11) - average).argmin()); q = judge('level', b, i / 200)[:, goal:].sum(1); bad = (q < q[b['left'] == 100].mean() / 3) & (b['made'] < goal) & (b['left'] < 100); at = np.full(n, -1)
        for k in np.nonzero(bad)[0]: at[g[k]] = k if at[g[k]] < 0 or b['left'][k] > b['left'][at[g[k]]] else at[g[k]]
        quits = {}
        for games in (1, 3, 10, 30, 100, 300):
            for _ in range(histories):
                s = rng.choice(n, games); add(PLAYERS[p] + '|finished', average, 20, final[s].tolist())
                if games in (10, 100): add(PLAYERS[p] + '|quits', average, 20, [int(final[j]) if at[j] < 0 else quits.setdefault(j, [int(b['left'][at[j]]), int(b['made'][at[j]]), ''.join(map(str, (b['rows'][at[j]][:, None] >> np.arange(9, -1, -1) & 1).ravel()))]) for j in s])
    c = np.concatenate([counts(f'any-taught-{s}') for s in MIX]); c = c[np.argsort(c[:, 0])]; m = levelMap('taught', MIX)
    slips = lambda t: np.interp(-t, -np.minimum.accumulate(m(slipT(np.linspace(0, .5, 501)))), np.linspace(0, .5, 501))
    for games, lo, hi in ((100, 2, 5), (300, 2, 5), (300, 4, 4)):
        for half in (10, 20, 40, 1e9):
            for _ in range(histories): t = np.linspace(lo, hi, games); k = np.clip(np.searchsorted(c[:, 0], slips(t)) + rng.integers(-300, 301, games), 0, len(c) - 1); add(f'from {lo} to {hi} over {games} games|finished', hi, half, c[k, 1].astype(int).tolist())
    f = f'{D}/n/levels'
    for i, l in enumerate(lines): open(f'{f}-{i}.txt', 'w').write('\n'.join(l) + '\n')
    shell([f'node {HERE}/tools/lucklevel.js {f}-{i}.txt > {f}-{i}.csv' for i in range(4)]); R = {}
    for i in range(4):
        for l in open(f'{f}-{i}.csv'): name, truth, half, games, got = l.strip().split(';'); R.setdefault((name, float(truth), half, int(games)), []).append(float(got))
    rows = [dict(player=k[0].split('|')[0], games_are=k[0].split('|')[1], average=f'{k[1]:.2f}', half=k[2], games=k[3], level=f'{np.mean(v):.2f}', error=f'{np.sqrt(np.mean((np.array(v) - k[1]) ** 2)):.2f}') for k, v in sorted(R.items())]
    w = csv.DictWriter(open(out, 'w', newline=''), list(rows[0]), lineterminator='\n'); w.writeheader(); w.writerows(rows)
    for r in rows: print(*r.values(), sep=' | ')
MIX = range(101, 109)
if __name__ == '__main__':
    if sys.argv[2] == 'levels': levels(sys.argv[3])
    if sys.argv[2] == 'honest': honest(int(sys.argv[3]), sys.argv[4])
    if sys.argv[2] == 'pack': pack([float(v) for v in sys.argv[3].split(',')])
    if sys.argv[2] == 'compare': n = int(sys.argv[3]) if len(sys.argv) > 3 else 1000; compare(boardsOf(n), HALVES[np.arange(n) % 9])
    if sys.argv[2] == 'examples': examples()
    if sys.argv[2] == 'check': check([float(v) for v in sys.argv[3].split(',')], int(sys.argv[4]), sys.argv[5])
    if sys.argv[2] == 'strengths': strengths(int(sys.argv[3]) if len(sys.argv) > 3 else 1600)
    if sys.argv[2] == 'label': label(int(sys.argv[3]) if len(sys.argv) > 3 else 480000)
    if sys.argv[2] == 'fit': fit(float(sys.argv[3]) if len(sys.argv) > 3 else 40)
