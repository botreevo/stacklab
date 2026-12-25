#!/bin/bash
# Races by the record player searching differently on boards with holes: PLAN.md, "More thinking on boards with holes".
#   HOLES_FROM=2 HOLES_PRICE=.00028 HOLES_KEEP=.95 PRICE=.0004 tools/holes_race.sh WORK NAME FIRST LAST     PRICE is for the other boards. PRUNER_NET, PRUNE and CORES can be given too. 32 races a file; finished files are kept.
# NET=file races another network of the same shape.
# Writes WORK/NAME-BLOCK-RACE.csv: src/race.c's lines and the luck of the pieces by the usual judge (taught seed 1).
set -e; export O=$(cd $1 && pwd) NAME=$2; cd "$(dirname "$0")/.."; P=$PRICE; PN=$PRUNER_NET PK=$PRUNE; . tools/recordplayer.env; export PRUNER_NET=${PN:-$PRUNER_NET} PRUNE=${PK:-$PRUNE} PRICE=${P:-$PRICE} JUDGE=$PWD/models/taught/five-pair-1-24000-avg3000.bin
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1"
[ -x $O/luck ] || { gcc $F -DSWIFT=2 -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DTETRIS_ONLY=1 -DRACE_H=340 -DMEMO=18 -DWAYS=2048 -DMORE_ON_HOLES=1 src/race.c -lm -o $O/race-holes; gcc $F -DSWIFT=1 src/luck.c -lm -o $O/luck; }
one(){ o=$O/$NAME-$1-$2; [ -f $o.csv ] && return; TIMES=$o.times RACES=$2-$(($2+31)) $O/race-holes $1 $1 $RECORD_NET > $o.races 2> $o.err && $O/luck $o.times $JUDGE > $o.luck 2>/dev/null && [ $(wc -l < $o.races) = 33 ] &&
 paste -d, $o.races <(cut -d, -f6 $o.luck) > $o.tmp && mv $o.tmp $o.csv && rm $o.times $o.races $o.luck || { echo "FAILED $1 $2" >&2; exit 255; }; }; export -f one
export RECORD_NET=${NET:-$RECORD_NET}; for b in $(seq $3 $4); do for a in $(seq 0 32 224); do echo $b $a; done; done | xargs -P${CORES:-4} -L1 bash -c 'one $0 $1'
echo "$NAME done: $(ls $O/$NAME-*.csv | wc -l) files"
