#!/bin/bash
# Whose favourite landings make more perfect tens, where two pairs of networks differ? (PLAN.md, "Which pair's favourite landings make more tens")
#   A1=.. A2=.. B1=.. B2=.. [PLAYERS="E=net C=net"] tools/tenpairquarrels.sh OUT KIND STARTS|- FIRST HUNTS LOT [CORES]
# Pair A against pair B, networks with their well on the right and the clock of 340 (tools/tenturn.py). Hunts from STARTS (src/tenspots.c's) or the empty board, in lots; every quarrel with a gap of LEAST (.02) or more is kept (src/tenpairquarrels.c),
# and both its landings are played on once by each of PLAYERS with a small search and the same pieces. Finished lots are kept: run it again to go on; a file OUT/stop ends it after the lots begun. Read by tools/tenpairquarrels.py
set -e; mkdir -p $1; export O=$(cd $1 && pwd) KIND=$2 STARTS=$3 LOT=$6 LEAST=${LEAST:-.02} SEED=${SEED:-930000000000} PLAYERS; cd "$(dirname "$0")/.."; [ "$STARTS" = - ] || STARTS=$(realpath $STARTS)
: ${PLAYERS:="E=$A1 C=$B1"}; export A1 A2 B1 B2 TEN_TABLE=${TEN_TABLE:-$PWD/build/table10.bin}; [ -s $TEN_TABLE ]
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DCAP=100 -DCLOCK=340 -DTEN=1"
[ -x $O/pairs ] || { gcc $F -DCACHES=2 -DSURVIVAL=0 -DRESTART=2 -DEXPECT=1 src/tenpairquarrels.c -lm -o $O/pairs.x && mv $O/pairs.x $O/pairs; }
[ -x $O/tentime ] || { gcc $F -DSPREAD=1 -DKNOWNI=1 -DEVENLY=1 -DCACHES=3 -DPRUNER=1 -DSWIFT=1 src/tentime.c -lm -o $O/tentime.x && mv $O/tentime.x $O/tentime; }
export MARGIN=1 REPLIES=3 BELIEVE=10 FLOOR=1e-6 PRUNER_NET=$PWD/models/pruner/ten-ending-4-by-chance-1.net PRUNE=8,.50 ONE="5 1.5" SHAPE1=.50,3,.50,1 TWO=.025 SHAPE2=.50,3,.50,1,3,.50,1
one(){ o=$O/$KIND-$1; [ -e $O/stop ] || [ -f $o.done ] && return; POS=$((($1-BASE)*100)) $O/pairs $A1 $A2 $B1 $B2 $STARTS $1 $LOT 1 $LEAST $o.spots > $o.csv 2> $o.count; n=$(($(wc -l < $o.csv)-1))
 for x in $PLAYERS; do m=${x#*=} x=${x%%=*}; [ $n = 0 ] || TRACE=$o-$x.trace FROM=$o.spots EACH=1 $O/tentime 0 $((2*n)) $m > $o-$x.csv; [ $n = 0 ] || [ $(wc -l < $o-$x.csv) = $((2*n+1)) ] || { echo "FAILED $1" >&2; exit 255; }; done; echo x > $o.done; }; export -f one
export BASE=${BASE:-$4}; seq $4 $6 $(($4+$5-1)) | xargs -P${7:-4} -I{} bash -c 'one {}'
