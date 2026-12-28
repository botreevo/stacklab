#!/bin/bash
# How true is a pair's shown chance on boards with holes? (PLAN.md, "How true is the shown chance on boards with holes?")
#   N1=net N2=net CURVES=json E=net C=net [TRIES=50] tools/tenholes.sh OUT CORES CARELESS KIND=EVERY:PREFIX...
# N1 and N2: the pair, wells on the right and the clock of 340. PREFIX: tools/tenrefit.sh's boards with their .pair; OUT gets links to them. EVERY: one in so many is looked at for landings that make a hole. CARELESS: folder of tools/tendrops.sh, for the careless hunts led by its first pair. Finished parts are kept
set -e; mkdir -p $1; export O=$(cd $1 && pwd) K=$2 D=$3 TRIES=${TRIES:-50}; shift 3; cd "$(dirname "$0")/.."; export N1 N2 E C TEN_TABLE=${TEN_TABLE:-$PWD/build/table10.bin}; [ -s $TEN_TABLE ]
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DCAP=100 -DCLOCK=340 -DTEN=1"; G="$F -DSPREAD=1 -DKNOWNI=1 -DEVENLY=1 -DCACHES=3 -DPRUNER=1 -DSWIFT=1"
[ -x $O/tentime ] || { gcc -O3 -march=native src/tenholes.c -o $O/tenholes; gcc $F -DCACHES=2 -DSURVIVAL=0 -DRESTART=2 -DEXPECT=1 src/tenrival.c -lm -o $O/tenrival; gcc $G src/tenspots.c -lm -o $O/tenspots; gcc $G src/tentime.c -lm -o $O/tentime; }
export MARGIN=1 REPLIES=3 BELIEVE=10 FLOOR=1e-6 PRUNER_NET=$PWD/models/pruner/ten-ending-4-by-chance-1.net PRUNE=8,.50 ONE="5 1.5" SHAPE1=.50,3,.50,1 TWO=.025 SHAPE2=.50,3,.50,1,3,.50,1
class(){ [ -s $1.holes ] || { $O/tenholes 3000000 $1 > $1.t && mv $1.t $1.says; }; }; make(){ o=$O/made-$1; [ -s $o ] || { $O/tenrival holed $N1 $N2 4 $2 13 $3 > $o.t && mv $o.t $o; }; }
play(){ o=$O/play-$1-$2; [ -s $o.csv ] || { m=$(($(wc -l < $O/boards.txt)-$2)); SEED=96000000000 FROM=$O/boards.spots EACH=$TRIES $O/tentime $2 $((m<25?m:25)) ${!1} > $o.t && mv $o.t $o.csv; }; }; export -f class make play
for x in "$@"; do k=${x%%=*} v=${x#*=}; for c in $(ls ${v#*:}*.claims); do b=$(basename $c .claims); for s in claims boards more pair; do ln -sf $(realpath ${c%.claims}).$s $O/$k-$b.$s; done; echo class $O/$k-$b; echo make $k-$b ${v%%:*} $O/$k-$b; done; done | xargs -P$K -L1 bash -c '$0 "$@" || exit 255'
for s in claims boards; do ln -sf $D/moves.$s $O/hunts.$s; done; class $O/hunts
[ -s $O/boards.spots ] || { python3 tools/tenholes.py pick $O $D $CURVES; $O/tenspots $E 0 $O/boards.t < $O/boards.txt; mv $O/boards.t $O/boards.spots; }
n=$(wc -l < $O/boards.txt); for i in $(seq 0 25 $((n-1))); do for x in E C; do echo $x $i; done; done | xargs -P$K -L1 bash -c 'play "$0" "$@" || exit 255'
echo "ALL $(date -u +%T)"
