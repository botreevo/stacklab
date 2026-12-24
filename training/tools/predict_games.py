"""One line a game from the weakened player's recorded games, for a table of levels.
  python3 tools/predict_games.py DIR OUT.csv.gz     DIR/N.bin as dropplay.c writes with BOARDS=, DIR/N.csv its stdout, and redo/DIR-N.csv, if there, the games played again
decided: pieces left when the goal was made or lost, 0 if never. Empty where an early file doesn't say."""
import numpy as np, glob, gzip, os, sys
T = np.dtype([('rows','<u2',20),('left','u1'),('made','u1'),('final','u1'),('topped','u1'),('goal','u1'),('aim','u1'),('decided','u1'),('none','u1'),('dropped','<f4'),('game','<u4')])
d = sys.argv[1].rstrip('/'); n = 0
with gzip.open(sys.argv[2], 'wt') as out:
    out.write('game,share,goal,final,topped,pieces,decided\n')
    for f in sorted(glob.glob(d + '/*.bin'), key=lambda f: int(os.path.basename(f)[:-4])):
        i = os.path.basename(f)[:-4]; z = np.fromfile(f, T); z = z[z['left'] == 100]; lines = {}
        for c in (f'{d}/{i}.csv', os.path.join(os.path.dirname(d) or '.', 'redo', f'{os.path.basename(d)}-{i}.csv')):
            if os.path.exists(c):
                for l in np.loadtxt(c, delimiter=',', dtype=int, ndmin=2): lines[l[0]] = l
        for r in z:
            l = lines[int(r['game'])]; assert l[1] == r['goal'] and l[4] == r['final'] and l[5] == r['topped']
            out.write(f"{r['game']},{r['dropped']:.6f},{r['goal']},{r['final']},{r['topped']},{l[7]},{r['decided'] or (0 if not l[3] else '')}\n"); n += 1
print(n, 'games')
