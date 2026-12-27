"""How much networks of one recipe differ by training seed alone, on the same deals (PLAN.md): python3 tools/tenspread.py OUT FIRST GAMES NAME NAME ...   from tools/tentime.sh's files.
Luck taken out as in tentime.py. The spread is the standard deviation of the seeds' true rates: the variance of their means, less what the deals alone give means that far apart, from how the networks differ game by game.
Its 95% range is for seeds drawn from a normal spread, chi-square with one less than their number, the deals' luck kept."""
import contextlib, io, os, sys
out, first, games, *names = sys.argv[1:]; sys.argv = ['x', out, first, games]
with contextlib.redirect_stdout(io.StringIO()): exec(open(os.path.dirname(os.path.abspath(__file__)) + '/tentime.py').read())
X = np.array([less(*load(n)[:, :2].T) for n in names]); m = X.mean(1); k, n = X.shape
print('what,percent_points,se'); [print(f'{a},{x.mean():.4f},{x.std(ddof=1) / n ** .5:.4f}') for a, x in zip(names, X)]
D = [((X[i] - X[j]).mean(), (X[i] - X[j]).std(ddof=1) / n ** .5, names[i], names[j]) for i in range(k) for j in range(k) if i != j]
d = max(D); print(f'largest gap ({d[2]} less {d[3]}),{d[0]:.4f},{d[1]:.4f}')
rest = X - X.mean(0) - m[:, None] + m.mean(); noise = (rest ** 2).sum() / ((k - 1) * (n - 1)) / n; seen = m.var(ddof=1)
print(f'spread seen between means,{seen ** .5:.4f},'); print(f'spread the deals alone would give,{noise ** .5:.4f},'); print(f'spread between seeds,{max(0, seen - noise) ** .5:.4f},')
g = np.random.default_rng(1).chisquare(k - 1, 200000) / (k - 1); lo, hi = np.quantile(g, [.025, .975])
print(f'its 95% range,{max(0, seen / hi - noise) ** .5:.4f} to {max(0, seen / lo - noise) ** .5:.4f},')
print(f'chi-square of no difference between seeds,{seen / noise * (k - 1):.1f} on {k - 1},chance {(g * (k - 1) >= seen / noise * (k - 1)).mean():.4f}')
