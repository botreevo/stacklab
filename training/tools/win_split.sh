#!/bin/bash
# Where playing to win gets its edge, from empty boards at 130 lines: PLAN.md, "Where does playing to win get its edge?"
#   NET=weights.bin PRUNER=p.net TABLE=t.txt OWN=own.bin tools/win_split.sh OUT [DEALS]     OWN is made by tools/play_to_win.sh. Resumes, 50 deals a file.
set -e; cd "$(dirname "$0")/.."; mkdir -p $1; export O=$(cd $1 && pwd) NET=$(realpath $NET) PRUNER_NET=$(realpath $PRUNER) ADAPT=$(realpath $TABLE) OWN=$(realpath $OWN) PRICE=${PRICE:-.00028} MINE_PRICE=${MINE_PRICE:-.0017} PRUNE=99,.8 LUCK=1 STEP=50
export RULE=$(realpath models/win/goal-tetris-leaffit-65.bin) FORECAST=$(realpath models/win/forecast-130-tetris-record.bin) SEARCH_RIVAL=$NET SEARCH_MINE=adaptive S=$O/fresh.starts N=${2:-8000}
[ -x $O/goal ] || make -s BUILD=$O ARCH=native CFLAGS=-DFAST=1 goal
[ -s $S ] || ${PYTHON:-python3} -c "
import sys,numpy as np;sys.path.insert(0,'win');import total as T
r=np.zeros(2*$N,T.RECORD);r['lines']=130;r['game'][::2]=np.arange(${SEED:-4050000000},${SEED:-4050000000}+$N,dtype=np.uint32);r.tofile('$S')"
seq 0 50 $((N-1)) | xargs -P4 -I{} bash -c 'f=$O/split.{}; [ -s $f.csv ] || { $O/goal split $NET $OWN $RULE $FORECAST $S {} 50 > $f.tmp 2> $f.err && mv $f.tmp $f.csv; }'
echo DONE
