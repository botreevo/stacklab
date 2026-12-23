"""A player's level from few games, and forecasts that allow for not knowing it (PLAN.md, "The chance of each final count, shown live", part 2).
usage: python3 tools/levelfew.py DIR [OUT.csv]

The chance of each level is (its chance beforehand, even over an average of 0 to 7 Tetrises) x (the chance of the counts seen at that level). `one level`
forecasts with the likeliest level alone, `spread` averages the forecast over all levels by their chances. In a quit game the final count
is unknown: it counts as the chances of each count at the board it was quit at, worked out again as the level settles."""
import csv, sys
import numpy as np
from level import D, PLAYERS, SEEN, STRETCH, boards, counts, events, gap, judge, loss, possible, run, table
START = np.log(np.maximum(table('level'), 1e-9)); AVERAGE = np.exp(START) @ np.arange(11); GRID = np.arange(0, 201, 5); LIVE = GRID[AVERAGE[GRID] <= 7]
STEP = np.gradient(AVERAGE[LIVE]); PRIOR = np.log(np.maximum(STEP, 1e-6)) # even over the average count
def posterior(h): l = PRIOR + h @ START[LIVE].T; l = l - l.max(-1, keepdims=True); p = np.exp(l); return p / p.sum(-1, keepdims=True)
if __name__ == '__main__':
    rng = np.random.default_rng(2); rows = []; print('average count the level table gives, by level', np.round(AVERAGE[::25], 2))
    for p, title in PLAYERS.items():
        b = boards(f'test{p}-7001'); b = b[b['game'] < 2000]; past = counts(f'set{p}-7101')[:, 1].astype(int); true = past.mean(); top = possible(b)
        F = np.stack([judge('level', b, i / 200) for i in LIVE]) # level, board, count
        full = posterior(np.bincount(past, minlength=11)[None].astype(float))[0]; ref = loss(np.tensordot(full, F, 1), b); mid = b['left'] < 100
        for games in (0, 1, 3, 10, 30, 100):
            h = np.array([np.bincount(rng.choice(past, games), minlength=11) for _ in range(400)], float) if games else np.zeros((400, 11)); w = posterior(h); guess = w @ AVERAGE[LIVE]
            who = b['game'] % 400 # each past goes with five games
            for way in ('one level', 'spread'):
                if way == 'spread': f = np.einsum('bl,lbk->bk', w[who], F)
                else: f = F[w.argmax(1)[who], np.arange(len(b))]
                e, o, at = events(f, b, top); L = b['left'][at]; r = dict(player=title, average=f'{true:.2f}', games=games, way=way, level_found=f'{guess.mean():.2f}', level_error=f'{np.sqrt(((guess - true) ** 2).mean()):.2f}')
                for name, lo, hi in STRETCH[:4]: m = (L >= lo) & (L <= hi); r['gap ' + name] = f'{gap(e[m], o[m]):.1f}'
                r['log loss added'] = f'{(loss(f, b) - ref)[mid].mean():.4f}'; rows.append(r); print(*r.values(), sep=' | ', flush=True)
    # quit games
    print('quit games')
    for p in ('W', 'E', 'A'):
        if p != 'W': continue
        b = boards('qW-506'); b = b[b['game'] < 3000]; past = counts('setW-7101')[:, 1]; i0 = int(np.abs(AVERAGE - past.mean()).argmin()); f = judge('level', b, i0 / 200)
        for n in (2, 3, 5):
            q = f[:, n:].sum(1); start = q[b['left'] == 100].mean(); bad = (q < start / 3) & (b['made'] < n); g = b['game'].astype(int); at = np.full(3000, 101); idx = np.full(3000, -1); order = 100 - b['left'].astype(int)
            for k in np.nonzero(bad)[0][::-1]: at[g[k]] = order[k]; idx[g[k]] = k
            final = np.zeros(3000, int); final[g] = b['final']; quit = idx >= 0; Q = b[idx[quit]]; soft = np.stack([judge('level', Q, i / 200) for i in LIVE])
            made = np.zeros(3000, int); made[quit] = Q['made']; res = {}
            for games in (30, 3000):
                for name in ('finished', 'quit as unfinished', 'quit as they stood', 'quit left out'):
                    out = []
                    for _ in range(200 if games < 3000 else 1):
                        s = rng.choice(3000, games, replace=games < 3000)
                        if name == 'finished': w = posterior(np.bincount(final[s], minlength=11)[None].astype(float))[0]
                        elif name == 'quit as they stood': w = posterior(np.bincount(np.where(quit, made, final)[s], minlength=11)[None].astype(float))[0]
                        elif name == 'quit left out': w = posterior(np.bincount(final[s][~quit[s]], minlength=11)[None].astype(float))[0]
                        else:
                            h0 = np.bincount(final[s][~quit[s]], minlength=11).astype(float); j = np.cumsum(quit)[s[quit[s]]] - 1; w = posterior(h0[None])[0]
                            for _ in range(40): w = posterior((h0 + np.einsum('l,lbk->k', w, soft[:, j]))[None])[0]
                        out.append(w @ AVERAGE[LIVE])
                    print(f'target {n}: {100 * quit.mean():.0f}% quit | {games} games | {name} | level {np.mean(out):.2f} +- {np.std(out):.2f} (truth {past.mean():.2f})', flush=True)
    if len(sys.argv) > 2: w = csv.DictWriter(open(sys.argv[2], 'w', newline=''), list(rows[0]), lineterminator='\n'); w.writeheader(); w.writerows(rows)
