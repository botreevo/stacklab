"""The weakened player's tables from its games: python3 tools/weakened.py GAMES OUT. GAMES holds what dropplay printed, named
curve-UNITS-rRESCALE-gGOAL-sSHARE, draw-landing|draw-game-gGOAL-sSHARE, playerN-gGOAL-sSHARE and down-gGOAL-sSHARE."""
import csv, glob, os, re, statistics as st, sys
def games(f): return [list(map(int, l.split(','))) for l in open(f)]
def row(d): n = len(d); a = [x[4] for x in d]; w = sum(x[3] for x in d)/n; return [n, round(100*w, 2), round(100*(w*(1-w)/n)**.5, 2), round(st.mean(a), 3), round(st.pstdev(a)/n**.5, 3), round(st.pstdev(a), 2), round(100*sum(x[5] for x in d)/n, 1)]
G, O = sys.argv[1:]; named = lambda p: sorted((float(m.groups()[-1]), *m.groups()[:-1], f) for f in glob.glob(G+'/*.csv') if (m := re.fullmatch(p, os.path.basename(f))))
HEAD = ['share', 'games', 'made goal %', 'se', 'Tetrises', 'se', 'spread', 'topped out %']
def write(name, head, rows): w = csv.writer(open(f'{O}/{name}', 'w'), lineterminator='\n'); w.writerow(head); w.writerows(rows)
write('units.csv', ['units', 'rescaled', 'goal']+HEAD, sorted([u, r, g, s]+row(games(f)) for s, u, r, g, f in named(r'curve-(\w+)-r(\d)-g(\d)-s([\d.]+)\.csv')))
write('drawing.csv', ['drawn again', 'goal']+HEAD, sorted([w, g, s]+row(games(f)) for s, w, g, f in named(r'(draw-landing|draw-game|curve-features-r0)-g(5)-s([\d.]+)\.csv')))
write('fixed-players.csv', ['player', 'goal']+HEAD, sorted([int(p), g, s]+row(games(f)) for s, p, g, f in named(r'player(\d+)-g(\d)-s([\d.]+)\.csv')))
write('strength.csv', ['goal']+HEAD, sorted([g, s]+row(games(f)) for s, g, f in named(r'down-g(\d)-s([\d.]+)\.csv')))
# mistakes: DIR/NAME.moves (dropplay SHOW_ALL, or moderace MOVES) beside DIR/NAME.cost (dropjudge cost), and DIR/NAME.csv for the Tetrises
if os.environ.get('MISTAKES'):
    D = os.environ['MISTAKES']; rows = []
    for name, x, col in (('all units', 'd0', 4), ('16% dropped', 'd.16', 4), ('1,003 weights', 'c1003', 1), ('22% dropped', 'd.22', 4), ('238 weights', 'c238', 1), ('40% dropped', 'd.4', 4)):
        a = [int(l.split(',')[col]) for l in open(f'{D}/{x}.csv')]; game = []; end = []
        for m, c in zip(open(f'{D}/{x}.moves'), open(f'{D}/{x}.cost'), strict=True):
            m, c = m.split(), c.split(); assert c[4] == '1'
            if m[0] == '100': game.append([])
            game[-1].append((float(c[1]), max(0, int(c[3]))))
            if m[0] == '1' and c[5] == '0':
                g = [int(m[3][3*y:3*y+3], 16) for y in range(20)]; end.append((20-next((y for y in range(20) if g[y]), 20), sum(any(g[k] >> i & 1 for k in range(y)) and not g[y] >> i & 1 for i in range(10) for y in range(20))))
        v = [q[0] for g in game for q in g]; n = len(v); lost = [sum(q[0] for q in g) for g in game]; se = lambda z: st.pstdev(z)/len(z)**.5
        rows.append([name, len(a), round(st.mean(a), 2), round(se(a), 2), round(st.mean(lost), 2), round(se(lost), 2), *(round(100*sum(q > t for q in v)/n, 2) for t in (.05, .2, .5)), round(100*sum(q[1] for g in game for q in g)/n, 1), len(end), round(st.mean(e[0] for e in end), 1), round(st.mean(e[1] for e in end), 1)])
    write('mistakes.csv', ['player', 'games', 'Tetrises', 'se', 'Tetrises lost a game', 'se', 'moves losing over .05 %', 'over .2 %', 'over .5 %', 'holes made per 100 moves', 'games to the end', 'height then', 'holes then'], rows)
