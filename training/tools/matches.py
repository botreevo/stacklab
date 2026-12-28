"""Matches between AIs under the app's rule (PLAN.md, "Can a 40% player win the app's matches?"). Run from training/ with numpy.
  python3 tools/matches.py build BIN                                programs into BIN
  python3 tools/matches.py play BIN OUT.npz A B FIRST LAST [PIECES]  matches FIRST to LAST, both on the same pieces, all PIECES (1000) long whatever the
                                                                    score, every board kept. A and B are names in PLAYERS
  python3 tools/matches.py read OUT.npz...                          who wins by the app's rule and by the most Tetrises, how long it takes, and top-outs
The app's rule: score = 10 x Tetrises + F, F the forecast for the next 100 pieces in tenths by record-value told 100 (0 once topped out; 62 on an empty board). A piece
lands every 3 s. With the best score A and the next B after ms, lead = ms (A - B) / (max(0, A - 62) + 20). A lead of 20 s held for 10 s wins. If both top out, the score decides.
Two players on the same board with the same piece: the second takes its second-best move. Who is second goes by turns."""
import subprocess, sys
import numpy as np
RECORD = 'models/playouts/tetris-only-1-leaffit-then-playouts-1.bin'
PLAYERS = {'app340': ('race', RECORD, 340), 'app100': ('race', RECORD, 100),
           'small40': ('small', 'models/tetris-s16-24-16-64-steady40-61-short.bin', 1611400955),
           'long40': ('large', 'models/tetris-s24-36-24-96-steady40-61-long.bin', 7004157580),
           'ten70': ('dial', 'models/tetris-s24-36-24-96-high-dial-3.bin', 772496),
           # the same, its dial at 340 and at 100 pieces left (1,200 points x the Tetrises to come by results/grown-dial/rate-table-leg-2.csv), and the small one for the app
           'ten340': ('dial', 'models/tetris-s24-36-24-96-high-dial-3.bin', 27870), 'ten100': ('dial', 'models/tetris-s24-36-24-96-high-dial-3.bin', 8290),
           'tenapp': ('smalldial', 'models/tetris-rc-longer-dial-1.bin', 772496), 'app70': ('race', RECORD, 70),
           # the every-rate network at the app's size, told its lowest price, 30 Tetrises, and charged that or what 100 pieces left are worth (6.9)
           'every30': ('everysmall', 'models/tetris-s16-24-16-64-every-rate.bin', 36000), 'every7': ('everysmall', 'models/tetris-s16-24-16-64-every-rate.bin', 8290)}
DIAL = '-DREBORN=1 -DDISCOUNT=.997 -DDIAL=64 -DDIAL_LOW=3600. -DDIAL_HIGH=72000000. '
EVERY = '-DREBORN=1 -DDISCOUNT=.99 -DDIAL=64 -DDIAL_LOW=36000. -DDIAL_HIGH=1.2e11 -DTOLD_LEAST=36000. '
def build(out):
    cc = 'gcc -std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=1 '
    two = '-DTWO=1 -DCAP=1 -DSTART=-10 -DLONG_CYCLE=1 -DTETRIS_ONLY=1 '; large = '-DWIDTH=24 -DROWF=36 -DCOLF=24 -DHID=96 '
    for name, f in (('race', '-DWIDTH=16 -DCAP=340 -DEXPECT=1 -DWAYS=1024 '), ('small', two + '-DWIDTH=16 '), ('large', two + large),
                    ('smalldial', two + '-DWIDTH=16 ' + DIAL), ('everysmall', two + '-DWIDTH=16 ' + EVERY), ('dial', two + large + DIAL)):
        subprocess.run(cc + f + f'src/matchmove.c -o {out}/{name} -lm -ldl', shell=True, check=True)
class Asked:
    def __init__(self, folder, program, net, x): self.p = subprocess.Popen([f'{folder}/{program}', net, str(x)], stdin=-1, stdout=-1, text=True, bufsize=1 << 20)
    def __call__(self, boards, pieces):
        if not boards: return []
        out = []
        for i in range(0, len(boards), 100):                       # small enough that neither pipe fills
            b, q = boards[i:i + 100], pieces[i:i + 100]
            self.p.stdin.write(f'{len(b)}\n' + ''.join(f'{r},{k}\n' for r, k in zip(b, q))); self.p.stdin.flush(); out += [self.p.stdout.readline().strip() for _ in b]
        return out
def play(folder, out, a, b, first, last, length=1000):
    movers = [Asked(folder, *PLAYERS[a]), Asked(folder, *PLAYERS[b])]; judge = Asked(folder, *PLAYERS['app100']); n = last - first + 1
    deal = np.stack([np.random.default_rng([20261225, m]).integers(0, 7, length) for m in range(first, last + 1)])
    rows = [['0' * 60] * n, ['0' * 60] * n]; alive = np.ones((2, n), bool); made = np.zeros((2, n), int); same = 0
    R = np.zeros((2, length, n, 20), 'u2'); T = np.zeros((2, length, n), 'i2'); F = np.zeros((2, length, n), 'f4'); L = np.zeros((2, length, n), bool)
    for t in range(length):
        twins = [m for m in range(n) if alive[:, m].all() and rows[0][m] == rows[1][m]]; same += len(twins); twins = set(twins)
        for s in (0, 1):
            on = [m for m in range(n) if alive[s, m]]; got = movers[s]([rows[s][m] for m in on], [deal[m, t] for m in on]); new = list(rows[s])
            for m, line in zip(on, got):
                x = line.split(','); k = 3 if m in twins and (first + m) % 2 != s and x[3] != '-' else 0
                new[m] = x[k]; made[s, m] += int(x[k + 1]); alive[s, m] = x[k + 2] == '0'
            if s == 0: held = new
            else: rows = [held, new]
        for s in (0, 1):
            on = [m for m in range(n) if alive[s, m]]
            for m, v in zip(on, judge([rows[s][m] for m in on], [7] * len(on))): F[s, t, m] = float(v)
            T[s, t] = made[s]; L[s, t] = alive[s]; R[s, t] = [[int(r[3 * y:3 * y + 3], 16) for y in range(20)] for r in rows[s]]
    np.savez_compressed(out, names=[a, b], first=first, deal=deal.astype('u1'), rows=R, tetrises=T, forecast=F, alive=L); print(out, 'boards alike', same)
def match(score, alive, need=20000, hold=10000, step=3000, empty=62, soft=20):
    """(winner, ms, how) of one match from the scores after each piece, [2][pieces]. Winner -1: level or not over."""
    lead = since = None; n = score.shape[1]
    for t in range(n):
        a, b = score[0][t], score[1][t]; at, end = step * (t + 1), step * (t + 2)
        if not alive[0][t] and not alive[1][t]:
            if a != b: return int(b > a), at, 'both out'
            last = [int(alive[s][:t + 1].sum()) for s in (0, 1)]; return (-1 if last[0] == last[1] else int(last[1] > last[0])), at, 'both out'
        if a == b: lead = None; continue
        who = int(b > a); top = max(a, b); reach = need * (max(0, top - empty) + soft) / abs(int(a) - int(b))   # when the lead reaches 20 s at these scores
        if reach > at or lead != who: lead = None
        if reach < end:
            if lead is None: lead, since = who, max(at, reach)
            if since + hold <= end: return who, since + hold, 'lead'
        else: lead = None
    return -1, step * n, 'not over'
def read(paths):
    pairs = {}
    for p in paths: z = np.load(p); pairs.setdefault(tuple(map(str, z['names'])), []).append([z[k] for k in ('tetrises', 'forecast', 'alive')])
    for (a, b), parts in pairs.items():                             # the files of one pair together
        T, F, L = (np.concatenate(x, 2) for x in zip(*parts)); n = T.shape[2]
        S = 10 * T.astype(int) + np.rint(10 * F).astype(int) * L; got = [match(S[:, :, m], L[:, :, m]) for m in range(n)]
        won = np.array([.5 if w < 0 else 1 - w for w, _, _ in got]); ms = np.array([x for _, x, _ in got]); how = [h for _, _, h in got]; moves = np.ceil(ms / 3000).astype(int)
        q = lambda p: int(np.percentile(moves, p)); se = lambda x: x.std(ddof=1) / len(x) ** .5; at = np.minimum(moves, T.shape[1]) - 1; m = np.arange(n)
        out = [1 - L[s, np.maximum((ms // 3000).astype(int) - 1, 0).clip(0, T.shape[1] - 1), m] for s in (0, 1)]
        print(f'\n{a} against {b}, {n} matches: {a} wins {100 * won.mean():.1f} +- {100 * se(won):.1f}%; ends: ' + ', '.join(f'{h} {how.count(h)}' for h in sorted(set(how))))
        print(f'  pieces each: mean {moves.mean():.0f} +- {se(moves):.0f}, median {q(50)}, 10 to 90% {q(10)} to {q(90)}, longest {moves.max()}; seconds, median {np.median(ms) / 1000:.0f}')
        print(f'  topped out before the end: {a} {int(out[0].sum())}, {b} {int(out[1].sum())}')
        for k in (60, 100, 340, 1000):
            if k > T.shape[1]: continue
            d = T[0, k - 1].astype(int) - T[1, k - 1]; w = (np.sign(d) + 1) / 2
            print(f'  after {k}: {a} {T[0, k - 1].mean():.2f}, {b} {T[1, k - 1].mean():.2f} Tetrises, lead {d.mean():+.2f} +- {se(d):.2f}; more Tetrises {100 * w.mean():.1f} +- {100 * se(w):.1f}% (ties half: {100 * (d == 0).mean():.0f}%); topped out {100 * (~L[0, k - 1]).mean():.1f}% and {100 * (~L[1, k - 1]).mean():.1f}%')
        first = np.where(L.all(1).all(0), T.shape[1], np.argmin(L.all(0), 0) + 1) - 1; d = T[0, first, m].astype(int) - T[1, first, m]; w = (np.sign(d) + 1) / 2
        print(f'  most Tetrises when the first tops out, or at {T.shape[1]}: {a} {100 * w.mean():.1f} +- {100 * se(w):.1f}%')
if __name__ == '__main__':
    what, *x = sys.argv[1:]
    if what == 'build': build(*x)
    elif what == 'play': play(*x[:4], *map(int, x[4:]))
    elif what == 'read': read(x)
