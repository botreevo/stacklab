#!/bin/bash
# Refits a self-judged network's third output on its own searched play at −5 under its own dealer, and tests it on other games dealt with the new one (PLAN.md, "An endless player trained for −5 luck").
# usage, from training/: tools/minusjudge.sh OUT B2 PRICE SEED     OUT as tools/minuslives.sh build made it; PRICE is the one the network plays at, in points. PYTHON needs numpy. About 40 core-minutes; writes models/tetris-s16-24-16-64-minus5-B2-judge.bin
set -e; o=$(cd $1; pwd); b=$2 T=$PWD PY=${PYTHON:-python3}; s=$4; N=$T/models/tetris-s16-24-16-64-minus5-$b.bin; O=$o/fit; mkdir -p $O
export MODEL=$N PRICE=$3 HEAD=$T/models/app/forecast-endless-further.bin JUDGE=$N JUDGE_PRICE=$3 JUDGE_LIB=$o/judge.so LEVEL=-5 NES=$T/app/nes-value.weights WORTH=look TABLE=$T/results/luck/budget/endless/table.txt SEARCH=3
export JUDGE_HEAD=$T/models/tetris-s16-24-16-64-minus5-$b-third.bin
for q in 0 1 2 3; do [ -s $O/$b-fit$q.bin ] || { FORECAST=$O/$b-fit$q.t $o/le $((s+q)) 3000 0 && mv $O/$b-fit$q.t $O/$b-fit$q.bin; } & done; wait
$PY tools/appforecast.py $T/models/tetris-s16-24-16-64-minus5-$b-judge.bin $O/$b-fit0.bin,$O/$b-fit1.bin,$O/$b-fit2.bin $O/$b-fit3.bin $O/$b-first.csv
$PY tools/appforecast.py $T/models/tetris-s16-24-16-64-minus5-$b-judge.bin $O/$b-fit0.bin,$O/$b-fit1.bin,$O/$b-fit2.bin,$O/$b-fit3.bin $O/$b-fit3.bin $O/$b-junk.csv > /dev/null
export JUDGE_HEAD=$T/models/tetris-s16-24-16-64-minus5-$b-judge.bin
for q in 4 5 6 7; do [ -s $O/$b-test$q.bin ] || { FORECAST=$O/$b-test$q.t $o/le $((s+q)) 750 0 && mv $O/$b-test$q.t $O/$b-test$q.bin; } & done; wait
$PY - $b $T/models/tetris-s16-24-16-64-minus5-$b-judge.bin $JUDGE_HEAD $T/models/tetris-s16-24-16-64-minus5-$b-third.bin <<P
import sys,csv; sys.path.insert(0,'tools'); import numpy as np, appforecast as a
t=a.load(','.join('$O/$b-test%d.bin'%q for q in (4,5,6,7)))
for n in ('$T/models/tetris-s16-24-16-64-minus5-$b-judge.bin','$T/models/tetris-s16-24-16-64-minus5-$b-third.bin'):
    F=np.maximum(np.c_[t[:,9:],np.ones(len(t))]@np.fromfile(n,'<f4'),0); y=t[:,7]
    print(n.split('/')[-1],len(t),'forecast %.4f came %.4f se %.4f corr %.3f rms %.3f'%(F.mean(),y.mean(),a.error(F-y,t[:,0]),np.corrcoef(F,y)[0,1],np.sqrt(((F-y)**2).mean())), 'by thirds of the forecast', [(round(float(F[k].mean()),2),round(float(y[k].mean()),2)) for k in np.array_split(np.argsort(F),3)])
P
date -u
