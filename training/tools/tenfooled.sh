#!/bin/bash
# Is one pair of networks fooled more than another, by what the app would show? Hopeless boards called likely, and sudden drops (PLAN.md, "Is the retaught pair fooled more often than today's?").
#   A1=.. A2=.. B1=.. B2=.. ACURVES=now.json BCURVES=new.json JUDGE=net [E=net C=net] tools/tenfooled.sh OUT FIRST GAMES CORES KIND=EVERY:PREFIX...
# Networks have their well on the right and the clock of 340. PREFIX: tools/tenrefit.sh's boards; every landing on one in EVERY is looked at. Boards called likely are played on TRIES (100) times each by E and by C, with a small search. FIRST and GAMES: `tenrival jumps`' hunts. Finished parts are kept
set -e; mkdir -p $1; export O=$(cd $1 && pwd) FIRST=$2 GAMES=$3 K=$4 TRIES=${TRIES:-100}; shift 4; cd "$(dirname "$0")/.."; export A1 A2 B1 B2 JUDGE E=${E:-$A1} C=${C:-$B1} TEN_TABLE=${TEN_TABLE:-$PWD/build/table10.bin}; [ -s $TEN_TABLE ]
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DCAP=100 -DCLOCK=340 -DTEN=1"; G="$F -DSPREAD=1 -DKNOWNI=1 -DEVENLY=1 -DCACHES=3 -DPRUNER=1 -DSWIFT=1"
[ -x $O/tentime ] || { gcc $F -DCACHES=2 -DSURVIVAL=0 -DRESTART=2 -DEXPECT=1 src/tenrival.c -lm -o $O/tenrival; gcc $G src/tenspots.c -lm -o $O/tenspots; gcc $G src/tentime.c -lm -o $O/tentime; }
export MARGIN=1 REPLIES=3 BELIEVE=10 FLOOR=1e-6 PRUNER_NET=$PWD/models/pruner/ten-ending-4-by-chance-1.net PRUNE=8,.50 ONE="5 1.5" SHAPE1=.50,3,.50,1 TWO=.025 SHAPE2=.50,3,.50,1,3,.50,1
nets(){ [ $1 = a ] && echo $A1 $A2 || echo $B1 $B2; }
look(){ o=$O/wild-$1-$2; [ -s $o ] || { SHOWN=4,4,4,4 WILD=.003,3 $O/tenrival wild $(nets $1) $3 $JUDGE $4 > $o.t && mv $o.t $o; }; }
jump(){ o=$O/jumps-$1-$2; [ -s $o ] || { $O/tenrival jumps $(nets $1) $2 $3 > $o.t && mv $o.t $o; }; }
play(){ o=$O/play-$1-$2; [ -s $o.csv ] || { m=$(($(wc -l < $O/boards.txt)-$2)); SEED=95000000000 FROM=$O/boards.spots EACH=$TRIES $O/tentime $2 $((m<25?m:25)) ${!1} > $o.t && mv $o.t $o.csv; }; }; export -f nets look jump play
{ for x in "$@"; do k=${x%%=*} v=${x#*=}; e=${v%%:*}; i=0; for c in $(ls ${v#*:}*.claims); do for s in a b; do echo look $s $k-$i $e ${c%.claims}; done; i=$((i+1)); done; done
  n=$((GAMES/12)); for i in $(seq 0 11); do for s in a b; do echo jump $s $((FIRST+i*n)) $n; done; done; } | xargs -P$K -L1 bash -c '$0 "$@" || exit 255'
python3 tools/tenfooled.py list $O $O/wild-[ab]-*
for s in a b; do $O/tenrival says $(nets $s) 4 $O/union $O/union.$s; done; python3 tools/tenfooled.py flag $O $ACURVES $BCURVES
$O/tenspots $E 0 $O/boards.spots < $O/boards.txt; n=$(wc -l < $O/boards.txt); for x in E C; do for i in $(seq 0 25 $((n-1))); do echo $x $i; done; done | xargs -P$K -L1 bash -c 'play "$0" "$@" || exit 255'
echo "ALL $(date -u +%T)"
