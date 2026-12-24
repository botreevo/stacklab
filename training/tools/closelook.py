"""Does a look at close calls pay at 1,000 pieces? PLAN.md; run by tools/closelook.sh.
  positions WORK    every move of WORK/BLOCK-*.times, in 64 parts by race
  times WORK        ms a move of each search and look, by limit, from the files of part 0
  ask WORK          each position's landings to play on from: the player's choice, then every other that some setting takes. Dangerous boards in parts 0-39, calm in 40-79
  read WORK TIMES   Tetrises a race of each setting over the record player, beside what ordinary search buys in the same time. TIMES: what `times` printed on a quiet machine
Files WORK/NAME.PART: look... are closelook.c's, others choices.c's. Errors are the larger of by race and by position."""
import csv, glob, sys
import numpy as np
do, W = sys.argv[1], sys.argv[2] + '/'
def limits(name): return (2.5, 5, 10, 20, 40, 80)[:6 if name == 'look0' else 5]  # only the player's own share is looked at to 80 points
def risky(*boards):  # 13 rows high or 5 covered gaps after either landing: known before any playout; as tools/middlegate.py
    for b in boards:
        r = [int(b[i:i + 3], 16) for i in range(0, 60, 3)]; seen = gaps = high = 0
        for y, x in enumerate(r): gaps += (seen & ~x).bit_count(); seen |= x; high = high or (20 - y if x else 0)
        if high >= 13 or gaps >= 5: return True
    return False
def look(line):
    """race left piece, us of the search, then (gap, value, us since the look began, points, finished, rows) for each landing, the player's choice first"""
    x = line.split(); return x[:3], float(x[3]), [(float(x[i]), float(x[i + 1]), float(x[i + 2]), *x[i + 3:i + 6]) for i in range(5, 5 + 6 * int(x[4]), 6)]
def parts():
    """for each part that every setting has: the settings' lines, position by position"""
    names = sorted({f.split('/')[-1].rsplit('.', 1)[0] for f in glob.glob(W + '*.0')} - {'pos', 'play'})
    for k in range(64):
        try: files = [open(f'{W}{n}.{k}').readlines() for n in names]
        except FileNotFoundError: continue
        assert len({len(f) for f in files}) == 1; yield k, names, zip(*files)
def taken(names, lines):
    """the player's choice, and what each setting takes, as (points, finished, rows)"""
    base, out = None, {}
    for n, l in zip(names, lines):
        if n.startswith('look'):
            head, _, c = look(l); base = c[0][3:]
            for m in limits(n): out[n, m] = max((x for x in c if x[0] < m), key=lambda x: x[1])[3:]
        else: x = l.split(); out[n, 0] = tuple(x[6:9])
    return head, base, out
if do == 'positions':
    out = [open(f'{W}pos.{k}', 'w') for k in range(64)]; n = 0
    for f in sorted(glob.glob(W + '521*.times')):
        for r in csv.DictReader(open(f)):
            g = (int(r['block']) - 5210) * 256 + int(r['race']); n += 1; out[g % 64].write(f"{g} {r['left']} {r['rows'].rjust(60, '0')} {r['piece']}\n")
    print(n, 'moves')
elif do == 'times':
    for f in sorted(glob.glob(W + '*.0')):
        n = f.split('/')[-1][:-2]
        if n in ('pos', 'play'): continue
        L = open(f).readlines()
        if not n.startswith('look'): print(n, 0, f'{np.mean([float(l.split()[5]) for l in L]) / 1e3:.4f}'); continue
        L = [look(l) for l in L]; s = np.mean([l[1] for l in L]) / 1e3; print('record', 0, f'{s:.4f}')
        for m in limits(n): a = [[c[2] for c in l[2] if c[0] < m] for l in L]; print(n, m, f'{s + np.mean([x[-1] if len(x) > 1 else 0 for x in a]) / 1e3:.4f}', f'asked on {100 * np.mean([len(x) > 1 for x in a]):.0f}%')
elif do == 'ask':
    out = [[], []]
    for k, names, rows in parts():
        for lines in rows:
            head, base, t = taken(names, lines); other = sorted(set(t.values()) - {base}, key=lambda x: x[2])
            other = [o for i, o in enumerate(other) if o[2] != base[2] and o[2] not in [p[2] for p in other[:i]]]
            if other: out[not risky(base[2], *(o[2] for o in other))].append(' '.join([*head, *base, *(y for o in other for y in o)]) + '\n')
    print('positions to play on, dangerous and calm:', *map(len, out))
    for i in range(2):
        for j in range(40): open(f'{W}play.{40 * i + j}.ask', 'w').writelines(out[i][j::40])
elif do == 'read':
    worth = {}
    for f in glob.glob(W + 'play.*.ask'):
        for a, v in zip(open(f), open(f[:-3] + 'v'), strict=True):
            a, v = a.split(), v.split(); assert a[:3] == v[:3]; k = int(v[3]); v = np.array(v[4:], float).reshape(k, 2, -1)[:, 1]
            worth[int(a[0]), int(a[1])] = {a[5 + 3 * i]: (v[i] - v[0]).mean() / 1200 for i in range(k)}
    ms = {}
    for l in open(sys.argv[3]): x = l.split(); ms.setdefault((x[0], float(x[1])), []).append(float(x[2]))
    ms = {k: np.mean(v) for k, v in ms.items()}; G = {}; race = []; n = 0
    for k, names, rows in parts():
        for lines in rows:
            head, base, t = taken(names, lines); race.append(int(head[0])); w = worth.get((race[-1], int(head[1])), {})
            for s, c in t.items():
                if c[2] != base[2]: G.setdefault(s, []).append((n, w[c[2]]))
            n += 1
    race = np.array(race); races = np.unique(race); R = len(races); odd = races // 64 % 2 == 1; at = np.searchsorted(races, race)
    def dense(s): g = np.zeros(n); i, x = zip(*G[s]); g[list(i)] = x; return g
    def say(g, half=None):
        r = np.bincount(at, g, minlength=R); keep = np.ones(R, bool) if half is None else half; g = g * keep[at]; m = keep.sum(); r = r[keep]
        return r.mean(), max(r.std(ddof=1) / m ** .5, (g ** 2).sum() ** .5 / m)
    D = {s: dense(s) for s in G}; base = ms['record', 0]
    line = sorted([(base, np.zeros(n))] + [(ms[s], D[s]) for s in D if not s[0].startswith('look')], key=lambda x: x[0])
    def ordinary(t): # what ordinary search makes in t ms, straight between the settings tried, flat after the last
        t = min(t, line[-1][0])
        for (a, x), (b, y) in zip(line, line[1:]):
            if a <= t <= b: return x + (y - x) * (t - a) / (b - a)
        return 0 * line[0][1]
    print(f'{n} positions of {R} races; the record player takes {base:.3f} ms')
    print('setting, limit, ms a move, choices changed, share of variance in the ten largest: Tetrises a race over the record player | over ordinary search in its time | the same, two halves of the races')
    for s in sorted(D, key=lambda s: (s[0].startswith('look'), s)):
        g = D[s]; q = np.sort(g ** 2)[::-1]; o = g - ordinary(ms[s]); f = lambda x: f'{x[0]:+.3f} ± {x[1]:.3f}'
        print(f'{s[0]:12} {s[1]:4g} {ms[s]:.3f} {100 * len(G[s]) / n:.2f}% {100 * q[:10].sum() / q.sum():.0f}%: {f(say(g))}' + (f' | {f(say(o))} | {f(say(o, odd))}, {f(say(o, ~odd))}' if s[0].startswith('look') else ''))
