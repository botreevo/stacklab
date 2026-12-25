# 400 boards from as many of the points network's own games, for make goal to compare two builds on: python3 tests/make-goal-boards.py own.bin tests/goal-boards.bin
import sys,numpy as np
T=np.dtype([('game','<u4'),('rows','<u2',20),('lines','u1'),('rest','u1',3),('points','<i4'),('piece','<u4')])
r=np.fromfile(sys.argv[1],T);g=np.unique(r['game'],return_index=True)[1];ends=np.append(g[1:],len(r));k=np.linspace(0,len(g)-1,400).astype(int)
rng=np.random.default_rng(1);r[[rng.integers(g[i],ends[i]) for i in k]].tofile(sys.argv[2])
