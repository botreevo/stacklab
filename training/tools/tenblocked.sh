#!/bin/bash
# Is a pair fooled by a landing that closes the last open outer column, where the long bars go? (PLAN.md, "Are the pairs fooled by a closed outer column?")
#   JUDGE_NETS="E=net C=net.." tools/tenblocked.sh OUT EACH TRIES CORES NAME=NET1,NET2,CURVES.json... -- KIND=EVERY:PREFIX...
# Networks have their well on the right and the clock of 340; PREFIX as tools/tenfooled.sh. Finished parts are kept
set -e; mkdir -p $1; export O=$(cd $1 && pwd) EACH=$2 TRIES=$3 K=$4; shift 4; cd "$(dirname "$0")/.."; export TEN_TABLE=${TEN_TABLE:-$PWD/build/table10.bin}; [ -s $TEN_TABLE ]
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DCAP=100 -DCLOCK=340 -DTEN=1"; G="$F -DSPREAD=1 -DKNOWNI=1 -DEVENLY=1 -DCACHES=3 -DPRUNER=1 -DSWIFT=1"
[ -x $O/tentime ] || { gcc $F -DCACHES=2 -DSURVIVAL=0 -DRESTART=2 -DEXPECT=1 src/tenrival.c -lm -o $O/tenrival; gcc $G src/tenspots.c -lm -o $O/tenspots; gcc $G src/tentime.c -lm -o $O/tentime; }
export MARGIN=1 REPLIES=3 BELIEVE=10 FLOOR=1e-6 PRUNER_NET=$PWD/models/pruner/ten-ending-4-by-chance-1.net PRUNE=8,.50 ONE="5 1.5" SHAPE1=.50,3,.50,1 TWO=.025 SHAPE2=.50,3,.50,1,3,.50,1
P=();while [ "$1" != -- ];do P+=($1);shift;done;shift
look(){ o=$O/$1-$4; [ -s $o ] || { $O/tenrival blocked $2 $3 4 $5 86 $6 > $o.t && mv $o.t $o; }; }
play(){ o=$O/play-$1-$3; [ -s $o.csv ] || { m=$(($(wc -l < $O/boards.txt)-$3)); SEED=97000000000 FROM=$O/boards.spots EACH=$TRIES $O/tentime $3 $((m<20?m:20)) $2 > $o.t && mv $o.t $o.csv; }; }; export -f look play
C=();{ for p in ${P[@]}; do IFS=, read a b c <<< ${p#*=}; for x in "$@"; do v=${x#*=}; i=0; for f in $(ls ${v#*:}*.claims); do echo look ${p%%=*} $a $b ${x%%=*}-$i ${v%%:*} ${f%.claims}; i=$((i+1)); done; done; done; } | xargs -P$K -L1 bash -c '$0 "$@" || exit 255'
for p in ${P[@]}; do C+=(${p%%=*}=${p##*,}); done; python3 tools/tenblocked.py list $O ${C[@]} $EACH
set -- $JUDGE_NETS; $O/tenspots ${1#*=} 0 $O/boards.spots < $O/boards.txt; n=$(wc -l < $O/boards.txt); for x in "$@"; do for i in $(seq 0 20 $((n-1))); do echo ${x%%=*} ${x#*=} $i; done; done | xargs -P$K -L1 bash -c 'play "$0" "$@" || exit 255'
echo "ALL $(date -u +%T)"
