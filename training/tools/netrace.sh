#!/bin/bash
# Races of the ordinary network shape with the record player's search, and each race's luck by the usual judge (taught seed 1).
#   PRICE=.00028 tools/netrace.sh WORK NAME NET.bin FIRST LAST [CORES]     blocks as race.c, 32 races a file; finished files are kept. Then WORK/NAME.csv has blocks FIRST to LAST.
set -e; mkdir -p $1; export O=$(cd $1 && pwd) NAME=$2 NET=$(realpath $3); cd "$(dirname "$0")/.."; P=$PRICE; . tools/recordplayer.env; export PRICE=${P:-$PRICE} JUDGE=$PWD/models/taught/five-pair-1-24000-avg3000.bin
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=1"
[ -x $O/luck ] || { gcc $F -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DTETRIS_ONLY=1 -DRACE_H=340 -DMEMO=18 -DWAYS=1024 src/race.c -lm -o $O/race; gcc $F src/luck.c -lm -o $O/luck.new; mv $O/luck.new $O/luck; }
one(){ o=$O/$NAME-$1-$2; [ -f $o.csv ] && return; TIMES=$o.times RACES=$2-$(($2+31)) $O/race $1 $1 $NET > $o.races 2> $o.err && $O/luck $o.times $JUDGE > $o.luck 2>/dev/null && [ $(wc -l < $o.races) = 33 ] &&
 paste -d, $o.races <(cut -d, -f6 $o.luck) > $o.tmp && mv $o.tmp $o.csv && rm $o.times $o.races $o.luck || { echo "FAILED $1 $2" >&2; exit 255; }; }; export -f one
for b in $(seq $4 $5); do for a in $(seq 0 32 224); do echo $b $a; done; done | xargs -P${6:-4} -L1 bash -c 'one $0 $1'
{ head -1 $O/$NAME-$4-0.csv; for b in $(seq $4 $5); do for a in $(seq 0 32 224); do tail -n +2 $O/$NAME-$b-$a.csv; done; done; } > $O/$NAME.csv; echo "$NAME: $(($(wc -l < $O/$NAME.csv)-1)) races, $(for b in $(seq $4 $5); do cat $O/$NAME-$b-*.err; done | grep -o "[0-9.]* networks/move (search only), [0-9]* moves" | awk '{a+=$1*$5;b+=$5}END{printf "%.1f networks/move over %d moves",a/b,b}')"
