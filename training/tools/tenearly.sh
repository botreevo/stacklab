#!/bin/bash
# Would one piece of search early in a hunt make the app's chance of a perfect ten truer? (PLAN.md, "Search early in a hunt, on a phone")
#   A=net B=net [JUDGE=net TWO=net] tools/tenearly.sh OUT FIT TESTS CORES
# KEEPS="0 2 285 3": how many landings the hints search, 285: 2 but only from 85 to come. ONEP: the first player for play-outs, if not A
# A, B: the app's pair, turned with the well on the right and the clock of 340 (tools/tenturn.py). JUDGE: the fooled test's unrelated network. TWO: the second player for play-outs, A is the first. FIT and TESTS: folders of the boards tools/tenrefit.sh makes (r/). curves.json and .slope are in TESTS' parent. Finished parts are kept
set -e; mkdir -p $1/{fit,test,land,hunts,wild,jumps,play}; export O=$(cd $1 && pwd) FIT=$(realpath $2) Z=$(realpath $3) K=$4 A B JUDGE TWO; cd "$(dirname "$0")/.."; export TEN_TABLE=${TEN_TABLE:-$PWD/build/table10.bin}
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DCAP=100 -DCLOCK=340 -DTEN=1"; G="$F -DSPREAD=1 -DKNOWNI=1 -DEVENLY=1 -DCACHES=3 -DPRUNER=1 -DSWIFT=1"
[ -x $O/tentime ] || { gcc -w $F -DCACHES=2 -DSURVIVAL=0 -DRESTART=2 -DEXPECT=1 src/tenrival.c -lm -o $O/tenrival; gcc -w $F -DCACHES=2 -DSURVIVAL=0 -DRESTART=2 -DEXPECT=1 src/tenearly.c -lm -o $O/tenearly; gcc -w $G src/tenspots.c -lm -o $O/tenspots; gcc -w $G src/tentime.c -lm -o $O/tentime; }
export MARGIN=1 REPLIES=3 BELIEVE=10 FLOOR=1e-6 PRUNER_NET=$PWD/models/pruner/ten-ending-4-by-chance-1.net PRUNE=8,.50 ONE="5 1.5" SHAPE1=.50,3,.50,1 TWOAT=.025 SHAPE2=.50,3,.50,1,3,.50,1
put(){ o=$1; shift; [ -s $o ] || { "$@" > $o.t && mv $o.t $o; }; }; ahead(){ [ -s $1.ahead ] || { $O/tenearly ahead $A $B $3 21 $1.t $2 && mv $1.t $1.ahead; }; }
play(){ o=$O/play/$1-$2-$3; [ -s $o.csv ] || { l=$O/$1.txt; n=$(wc -l < $l); m=$((n-$3)); [ $2 = E ] && x=${ONEP:-$A} || x=$TWO; TWO=$TWOAT SEED=$4 FROM=$O/$1.spots EACH=$5 $O/tentime $3 $((m<20?m:20)) $x > $o.t && mv $o.t $o.csv; }; }; hunts(){ k=$1 t=99; case $1 in *85) k=${1%85} t=85;; esac; TOP=$t put $O/hunts/$1-$2 $O/tenearly hunts $A $B $k $((110000000+$2)) $3; }; last(){ [ -s $1.last ] || { $O/tenrival says $A $B 4 $2 $1.lt && mv $1.lt $1.last; }; }; export -f put ahead play hunts last
go(){ xargs -P$K -L1 bash -c '$0 "$@" || exit 255'; }
every(){ case $1 in test64*|fit56*) echo $2;; *) echo $3;; esac; }
case ${STEP:-1} in
1) { for f in $FIT/fit56*.claims $FIT/lfit-0.claims; do b=$(basename $f .claims); echo ahead $O/fit/$b $FIT/$b $(every $b 8 2); done; for f in $Z/test64*.claims $Z/ltest-0.claims; do b=$(basename $f .claims); echo ahead $O/test/$b $Z/$b $(every $b 8 2); echo last $O/test/$b $Z/$b; done
  for f in $Z/test64-*.claims; do b=$(basename $f .claims); echo put $O/land/strong-$b $O/tenearly landings $A $B 10 86 $Z/$b; done
  for i in $(seq 0 500 7500); do for k in ${KEEPS:-0 3 2 5}; do echo hunts $k $i 500; done; done; [ "$KEEPS" ] || for i in $(seq 0 125 1875); do echo hunts 99 $i 125; done; } | go;;
2) { for x in strong=200:test64- lucky=18:ltest-0; do v=${x#*=}; for f in $Z/${v#*:}*.claims; do b=$(basename $f .claims); echo put $O/wild/${x%%=*}-$b $O/tenearly wild $A $B ${v%%:*} $JUDGE .002 $Z/$b; done; done
  for i in $(seq 0 750 8250); do echo put $O/jumps/$i env ROWS=1 $O/tenrival jumps $A $B $((1010000+i)) 750; done; } | go
  env -u KEEPS python3 tools/tenearly.py moves $O; for i in 0 1 2 3; do echo ahead $O/jumps/part$i $O/jumps/part$i 1; done | go;;
3) for w in land wild drops; do [ $w = land ] && s=97000000000 e=25; [ $w = wild ] && s=95000000000 e=40; [ $w = drops ] && s=96000000000 e=40; [ -s $O/$w.spots ] || $O/tenspots $A 0 $O/$w.spots < $O/$w.txt; for x in E C; do for i in $(seq 0 20 $(($(wc -l < $O/$w.txt)-1))); do echo play $w $x $i $s $e; done; done; done | go;;
esac; echo "STEP ${STEP:-1} $(date -u +%T)"
