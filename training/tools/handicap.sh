#!/bin/bash
# Playing to win against the same network playing for Tetrises, one side with favour (kinder pieces), from empty boards at 130 lines: PLAN.md, "Handicapped games, first round"
#   NET=weights.bin PRUNER=p.net TABLE=t.txt OWN=own.bin [PRICE=.00028] tools/handicap.sh OUT time|play     OWN is made by tools/play_to_win.sh. Resumes.
# behind: PLAN.md, "Is it the side behind that gains by playing to win?" UNEVEN is a file of uneven starts and WON the matches played from them.
# time: the price at which aiming to win takes as long, on development games. play: every match, then the table.
set -e; cd "$(dirname "$0")/.."; mkdir -p $1; export O=$(cd $1 && pwd) NET=$(realpath $NET) PRUNER_NET=$(realpath $PRUNER) ADAPT=$(realpath $TABLE) OWN=$(realpath $OWN) PRICE=${PRICE:-.00028} PRUNE=99,.8 LUCK=1
export RULE=$(realpath ${RULE:-models/win/goal-tetris-leaffit-65.bin}) FORECAST=$(realpath models/win/forecast-130-tetris-record.bin) SEARCH_RIVAL=$NET SEARCH_MINE=adaptive
[ -x $O/goal ] || make -s BUILD=$O ARCH=native CFLAGS="-DFAST=1 $FASTER" goal
empty(){ [ -s $1 ] || python3 -c "
import sys,numpy as np;sys.path.insert(0,'win');import total as T
r=np.zeros(2*$3,T.RECORD);r['lines']=130;r['game'][::2]=np.arange($2,$2+$3);r.tofile('$1')"; }
one(){ f=$O/$1.$4; [ -s $f.csv ] || { if [ $2 = - ]; then unset FAVOUR; else export FAVOUR=$2; fi; MINE_PRICE=$3 $O/goal match $NET $OWN $5 $FORECAST $6 $4 50 > $f.tmp 2> $f.err && mv $f.tmp $f.csv; }; }; export -f one
run(){ seq $((${5:-0})) 50 $((${5:-0}+$4-1)) | while read b; do echo "$1 $2 $3 $b ${6:-$RULE} $S"; done; } # NAME FAVOUR PRICE GAMES [FIRST] [RULE]
if [ $2 = time ]; then
 export S=$O/dev.starts; empty $S 1 400
 for x in 5 9 15; do run time$x 0,0 $(python3 -c "print($PRICE*$x)") 200; done | xargs -P4 -L1 bash -c 'one "$@"' _
 python3 tools/handicap.py price $O $PRICE | tee $O/price
elif [ $2 = behind ]; then # is the gain the side's that's behind? One favour, and players aiming for Tetrises from UNEVEN starts already played
 export S=$O/behind.starts; empty $S 4020000000 4000; P=$(cat $O/price)
 { run far_0_.5 0,.5 $P 4000; run far_.5_0 .5,0 $P 4000; run farpoints_0_.5 0,.5 $PRICE 4000 0 -; S=$(realpath $UNEVEN) run uneven - $PRICE 2000 0 -; } | xargs -P4 -L1 bash -c 'one "$@"' _
 python3 tools/handicap.py behind $O $UNEVEN $WON
else
 export S=$O/fresh.starts; empty $S ${SEED:-4010000000} 1200; P=$(cat $O/price)
 { run win_0_0 0,0 $P 1200; run old_0_0 0,0 $P 1200 0 $(realpath models/win/goal-tetris-65.bin); for f in .25 .75; do run win_0_$f 0,$f $P 900; run win_${f}_0 $f,0 $P 900; run points_0_$f 0,$f $PRICE 900 0 -; done; } | xargs -P4 -L1 bash -c 'one "$@"' _
 python3 tools/handicap.py table $O
fi
