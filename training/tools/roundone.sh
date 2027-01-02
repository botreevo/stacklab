#!/bin/bash
# One reading of round one (PLAN.md, "How the new ideas are judged"): Tetrises a life at a 40.4% Tetris rate with the app's search.
# usage: roundone.sh OUT NAME MODEL [SEEDS]
#   MODEL is an average over 1,000 updates as the trainer names it, avg-SEED-UPDATES-1000-PRICE.bin: the number at the end is where the price on dying starts from.
#   SEEDS: 4 (replay seeds 181 to 184, for a quarter and half of the cutoff) or 8 (181 to 188, for all of it).
# The price is found on seed 180. Everything lands in OUT/NAME: price, rates.csv, lives.csv. If no price gives 40.4%, OUT/NAME/unreached has the highest rate there is, and the price is that one's. Finished parts are kept, so 4 seeds can become 8.
# MORE holds extra compiler flags for another kind of network, and WIDTH, ROWF, COLF, HID its shape (16, 24, 16, 64). MORE has to turn on whatever the network was trained with.
# LEVELS: where a life is split (tools/searchlives.py). The usual ones fit networks that read risk as the ordinary ones do. Another kind has to be checked first, as tools/attread.sh does.
set -e; cd "$(dirname "$0")/.."; mkdir -p "$1/$2"; O=$(cd "$1" && pwd); n=$2; m=$(realpath "$3"); k=${4:-4}
p=${m##*-}; p=${PRICE:-${p%.bin}}; w=$O/$n
export WIDTH=${WIDTH:-16} SPATIAL=1 DELTA=2 FLAGS="-DROWF=${ROWF:-24} -DCOLF=${COLF:-16} -DHID=${HID:-64} -DSTART=-10 -DFAST=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1 -DSWIFT=2${MORE:+ $MORE}" WORK=$O/work
! grep -q @ $w/price 2> /dev/null || rm $w/price # no price, left there by this script before 2 January 2027
[ -s $w/price ] || { PEAK=1 SEEDS=180 NEAR=${NEAR:-.3} START=${START:-1.58} python3 tools/endless_price.py $w/rates.csv $m $p 3@-99 40.4 > $w/tries.part; grep ^unreached $w/tries.part > $w/unreached || rm -f $w/unreached; mv $w/tries.part $w/tries; tail -1 $w/tries > $w/price.part; mv $w/price.part $w/price; }
SEEDS=$(seq -s, 181 $((180+k))) python3 tools/searchlives.py $w/lives.csv $m $(cat $w/price) 3@-99
