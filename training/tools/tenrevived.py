"""How far to trust a network that has given up a board and then thinks again (PLAN.md): python3 tools/tenrevived.py OUT NAME...   from tools/tentime.sh's files.
A game counts once its claim, with over 12 to come, has been under 1 in 10,000. Then, the first time it's back over each mark (still over 12 to come): how many games, what they claim there on average and what they came to, exactly counted at the end. A fair network's two agree. All chances are plain: 12.25 times as much in the game's own terms."""
import glob, re, sys, numpy as np
O = sys.argv[1]; print('network,games,given_up,back_over,games_back,claimed,came_to,claimed_over_came,largest_claim')
for n in sys.argv[2:]:
    marks = (3e-4, 6e-4, 1e-3, 3e-3, 1e-2); got = {m: [] for m in marks}; games = dead = 0; top = 0
    for f in sorted(x for x in glob.glob(f'{O}/{n}-*.trace') if re.fullmatch(re.escape(n) + r'-\d+\.trace', x.split('/')[-1])):
        t = np.fromfile(f, '<f4').reshape(-1, 4); a = 0
        for e in np.flatnonzero(t[:, 0] == 0):
            m = t[a:e]; end = t[e, 1]; a = e + 1; games += 1; m = m[m[:, 0] > 12]; q = np.flatnonzero(m[:, 1] < 1e-4)
            if not len(q): continue
            dead += 1; c = m[q[0]:, 1]; top = max(top, c.max())
            for k in marks:
                w = np.flatnonzero(c >= k)
                if len(w): got[k].append((c[w[0]], end))
    for k in marks:
        g = np.array(got[k]).reshape(-1, 2); u, v = g.sum(0); print(n, games, dead, k, len(g), *(['%.3g' % (u / len(g)), '%.3g' % (v / len(g)), '%.2f' % (u / v) if v else 'nothing'] if len(g) else ['', '', '']), '%.3g' % top, sep=',')
