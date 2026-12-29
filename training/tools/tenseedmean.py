"""Several networks' mean less one rival on the same deals, luck out just as tools/tensturdy.py: python3 tools/tenseedmean.py OUT FIRST GAMES RIVAL A B...   from tools/tentime.sh's files, named RIVAL-FIRST.csv and so on.
The seeds share the rival's games, so the mean's error is hardly smaller than one's."""
import sys, io, contextlib
args = sys.argv[:]; sys.argv = args[:6]
with contextlib.redirect_stdout(io.StringIO()): import tensturdy as T
c, l = T.load(args[4]); P = [(n, *T.load(n)) for n in args[5:]]; P.append(('mean', sum(p[1] for p in P) / len(P), sum(p[2] for p in P) / len(P)))
print('what,percent_points,se,ci95,errors')
for n, a, b in P: v = T.less(a - c, b - l); m, s = v.mean(), v.std(ddof=1) / len(v) ** .5; print(f'{n} less {args[4]},{m:.4f},{s:.4f},{1.96 * s:.4f},{m / s:.2f}')
