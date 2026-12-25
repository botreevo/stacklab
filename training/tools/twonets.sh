#!/bin/bash
# Lives for the endless page's slider on two networks, all at the same search and about the same time a move (PLAN.md, "Two networks behind one slider").
#   twonets.sh WORK SEEDS ROW...     each row's lives by replay, a seed at a time, into WORK/ROW.csv. Rerun to resume. SEEDS as 171,172,173,174
# A row is a network and the Tetris rate it's priced for: L steady40-61-long, H high-dial-1, P the page's present high network.
# Best 3 on every board, 90% of the pruner's odds. The two high dials are built as the page plays them: 333 pieces ahead, a death worth an empty board.
set -e; mkdir -p "$1"; W=$(cd "$1" && pwd); seeds=$2; shift 2; cd "$(dirname "$0")/.."; T=$PWD
C="-DSTART=-10 -DFAST=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1 -DSWIFT=2 -DPRUNED=1"; D="-DDIAL=64 -DDIAL_LOW=1200*3. -DDIAL_HIGH=1200*6e4 -DDISCOUNT=.997 -DREBORN=1"
export SPATIAL=1 DELTA=2 PRUNE_MASS=.9 TIMES=10,20,10,10
for row; do
 case $row in # price, two ahead above, the pruner off above, where replays start and stages end
 L15) set -- 23300000000 -11.8 -11.8 -14,-11,-8,-4;;      L20) set -- 21800000000 -12.2 -12 -14,-11,-8,-4;;
 L55) set -- 127700116.053 -9.5 -8.25 -12,-9,-7,-4;;      L56) set -- 46436405.8375 -8.4 -7.4 -11,-8.5,-6.5,-4;;
 L57) set -- 15478801.9458 -8.4 -7 -11,-8.5,-6.5,-4;;     L58) set -- 4643640.58375 -7.4 -6 -10,-8,-6,-3.5;;
 H56) set -- 72000000 -8.5 -7.6 -9,-7.5,-6,-3.5;;         H57) set -- 60000000 -8.8 -8 -9,-7.5,-6,-3.5;;
 H58) set -- 45000000 -7.9 -7 -8.5,-7,-5.5,-3;;           H60) set -- 25900000 -7.7 -6.8 -7.5,-6,-5,-3;;
 H64) set -- 4270000 -6.7 -6 -7,-5.5,-4.5,-2.5;;
 P60) set -- 9000000 -8.55 -6.1 -7,-6,-5,-3;;             P64) set -- 1560000 -7.2 -5.2 -6,-5,-4,-2.5;; *) echo "no row $row"; exit 1;; esac
 export LEVELS=$4 PRUNE_BELOW=$3 WIDTH=24 PRUNER_NET=$T/models/pruner/larger-high-dial-3-by-losses-1.net; F="-DROWF=36 -DCOLF=24 -DHID=96 $C"; M=models/tetris-s24-36-24-96-high-dial-1.bin
 case $row in L*) M=models/tetris-s24-36-24-96-steady40-61-long.bin PRUNER_NET=$T/models/pruner/endless-steady40-54-by-losses-1.net;; H*) F="$F $D";; P*) WIDTH=16 F="-DROWF=24 -DCOLF=16 -DHID=64 $C $D" M=models/tetris-rc-high-dial-1.bin;; esac
 for s in ${seeds//,/ }; do grep -qs "^[^,]*,$s," "$W/$row.csv" || SEEDS=$s FLAGS="$F" WORK="$W/work-$row" python3 tools/searchlives.py "$W/$row.csv" $M $1 "3@-99+2x3@$2"; done
done
