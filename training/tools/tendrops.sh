#!/bin/bash
# When a careless move makes one pair's shown chance collapse and not another's, which is right? (PLAN.md, "Are the extra drops in careless play right?")
#   A1=.. A2=.. B1=.. B2=.. C1=.. C2=.. ACURVES=.. BCURVES=.. CCURVES=.. E=net C=net [TRIES=40 SAMPLE=400] tools/tendrops.sh OUT FIRST GAMES CORES
# Networks as for tools/tenfooled.sh, and the hunts of `tenrival jumps`, careless ones only, led by A's pair and by B's. All three pairs are asked about every move of both; C's decides nothing. Finished parts are kept
set -e; mkdir -p $1; export O=$(cd $1 && pwd) FIRST=$2 GAMES=$3 K=$4 TRIES=${TRIES:-40}; cd "$(dirname "$0")/.."; export A1 A2 B1 B2 E C TEN_TABLE=${TEN_TABLE:-$PWD/build/table10.bin}; [ -s $TEN_TABLE ]
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DCAP=100 -DCLOCK=340 -DTEN=1"; G="$F -DSPREAD=1 -DKNOWNI=1 -DEVENLY=1 -DCACHES=3 -DPRUNER=1 -DSWIFT=1"
[ -x $O/tentime ] || { gcc $F -DCACHES=2 -DSURVIVAL=0 -DRESTART=2 -DEXPECT=1 src/tenrival.c -lm -o $O/tenrival; gcc $G src/tenspots.c -lm -o $O/tenspots; gcc $G src/tentime.c -lm -o $O/tentime; }
export MARGIN=1 REPLIES=3 BELIEVE=10 FLOOR=1e-6 PRUNER_NET=$PWD/models/pruner/ten-ending-4-by-chance-1.net PRUNE=8,.50 ONE="5 1.5" SHAPE1=.50,3,.50,1 TWO=.025 SHAPE2=.50,3,.50,1,3,.50,1
jump(){ o=$O/jumps-$1-$2; [ -s $o ] || { x=${1}1 y=${1}2; x=${x^^} y=${y^^}; KIND=2 ROWS=1 $O/tenrival jumps ${!x} ${!y} $2 $3 > $o.t && mv $o.t $o; }; }
play(){ o=$O/play-$1-$2; [ -s $o.csv ] || { m=$(($(wc -l < $O/boards.txt)-$2)); SEED=95000000000 FROM=$O/boards.spots EACH=$TRIES $O/tentime $2 $((m<25?m:25)) ${!1} > $o.t && mv $o.t $o.csv; }; }; export -f jump play
n=$((GAMES/12)); for i in $(seq 0 11); do for s in a b; do echo jump $s $((FIRST+i*n)) $n; done; done | xargs -P$K -L1 bash -c '$0 "$@" || exit 255'
python3 tools/tendrops.py list $O
$O/tenrival says $A1 $A2 4 $O/moves $O/moves.a & $O/tenrival says $B1 $B2 4 $O/moves $O/moves.b; wait; $O/tenrival says $C1 $C2 4 $O/moves $O/moves.c
python3 tools/tendrops.py pick $O $ACURVES $BCURVES $CCURVES
$O/tenspots $E 0 $O/boards.spots < $O/boards.txt; n=$(wc -l < $O/boards.txt); for x in E C; do for i in $(seq 0 25 $((n-1))); do echo $x $i; done; done | xargs -P$K -L1 bash -c 'play "$0" "$@" || exit 255'
echo "ALL $(date -u +%T)"
