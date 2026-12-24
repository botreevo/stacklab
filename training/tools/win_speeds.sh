#!/bin/bash
# Is aiming to win worth more or less as both players get stronger? PLAN.md, "Does aiming to win gain more with more time?"
#   NET=weights.bin PRUNER=p.net TABLE=t.txt OWN=own.bin tools/win_speeds.sh OUT [DEALS]     OWN is made by tools/play_to_win.sh. Resumes, 50 deals a file.
set -e; cd "$(dirname "$0")/.."; mkdir -p $1; export O=$(cd $1 && pwd) NET=$(realpath $NET) PRUNER_NET=$(realpath $PRUNER) ADAPT=$(realpath $TABLE) OWN=$(realpath $OWN) PRUNE=99,.8 LUCK=1
export RULE=$(realpath models/win/goal-tetris-leaffit-65.bin) FORECAST=$(realpath models/win/forecast-130-tetris-record.bin) SEARCH_RIVAL=$NET SEARCH_MINE=adaptive S=$O/fresh.starts N=${2:-12000}
[ -x $O/goal ] || make -s BUILD=$O ARCH=native CFLAGS="-DFAST=1 -DSWIFT=2" goal
[ -s $S ] || ${PYTHON:-python3} -c "
import sys,numpy as np;sys.path.insert(0,'win');import total as T
r=np.zeros(2*$N,T.RECORD);r['lines']=130;r['game'][::2]=np.arange(${SEED:-4090000000},${SEED:-4090000000}+$N,dtype=np.uint32);r.tofile('$S')"
for x in "fast .002 .0115" "usual .00028 .0017" "slow .000013 .00024"; do for b in $(seq 0 50 $((N-1))); do echo $x $b; done; done |
 xargs -P4 -L1 bash -c 'f=$O/$0.$3; [ -s $f.csv ] || { PRICE=$1 MINE_PRICE=$2 $O/goal match $NET $OWN $RULE $FORECAST $S $3 50 > $f.tmp 2> $f.err && mv $f.tmp $f.csv; }'
date -u > $O/done
