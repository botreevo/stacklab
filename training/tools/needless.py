"""Mistakes that no plan explains, for any players: python3 tools/needless.py OUT.csv NAME=MOVES=COST...   MOVES from src/looks.c play, COST from dropjudge cost
A needless hole: the move covers more holes than some other landing would have, and loses .05 Tetrises or more by full strength's chances (without that
condition full strength itself would do it in 14% of moves, mostly where holes no longer matter). A blunder loses half a Tetris or more by full strength's chances."""
import sys, numpy as np
with open(sys.argv[1], 'w') as f:
    f.write('player,Tetrises,topped out %,covers a hole needlessly % of moves,the same in the first 20 pieces %,extra holes a time,moves between needless holes,loses .05 Tetrises % of moves,loses .5 % of moves\n')
    for a in sys.argv[2:]:
        n, m, c = a.split('='); M = [l.split() for l in open(m)]; C = np.array([l.split() for l in open(c)], float); assert len(M) == len(C) and C.shape[1] == 7
        end = {}
        for x in M: end[x[0]] = int(x[5]), int(x[6])
        e = np.array(list(end.values())); extra = C[:, 3] - C[:, 6]; ok = C[:, 5] == 0; w = ok & (extra > 0) & (C[:, 1] >= .05); early = C[:, 0] > 80
        f.write(f'{n},{e[:,0].mean():.2f},{100*e[:,1].mean():.0f},{100*w.sum()/ok.sum():.1f},{100*(w&early).sum()/(ok&early).sum():.1f},{extra[w].mean():.1f},{ok.sum()/max(1,w.sum()):.0f},{100*(C[:,1]>=.05).mean():.1f},{100*(C[:,1]>=.5).mean():.1f}\n')
print(open(sys.argv[1]).read())
