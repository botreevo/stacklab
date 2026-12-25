#!/bin/bash
# The cheap look at about 8 ms a move, ordinary search in the same time and the record player, race for race on blocks 964-979 (PLAN.md, "The best player at about 8 ms a move").
# PLAIN="replies kept price holes_price" tools/look8race.sh OUT [CORES]     Finished files are kept: run it again to go on. Read with tools/look8race.py OUT.
# OUT/PLAYER-BLOCK-RACE.csv: src/lookrace.c's lines for 8 races, with the luck of the pieces, in points by the usual judge (taught seed 1), added at the end.
set -e; mkdir -p $1; export O=$(cd $1 && pwd); cd "$(dirname "$0")/.."; . tools/recordplayer.env; . tools/together.env; unset LOOK; export M=$PWD/models; read -r PR PK PP PH <<<"$PLAIN"; [ "$PH" ]; export PR PK PP PH
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1"
G="$F -DSWIFT=2 -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DTETRIS_ONLY=1 -DRACE_H=340 -DWAYS=1024 -DMORE_ON_HOLES=1 -DMEMO=18"
[ -x $O/luck ] || { gcc $G -DREPLIES=3 -DROOTED=1 src/lookrace.c -lm -o $O/look; gcc $G -DREPLIES=$PR src/lookrace.c -lm -o $O/plain; gcc $G -DREPLIES=3 src/lookrace.c -lm -o $O/usual; gcc $F -DSWIFT=1 src/luck.c -lm -o $O/luck; }
use(){ case $1 in
 look) export CHEAP="120 35 -0.059312 -0.45186 1.3281 -1.2298" FIRST="2 .7 .8 .95 .95 1 2 3 1e9 1e9 1e9" SECOND="3 .7 .7 .95 .95 1 1 3 1e9 1e9 1e9";;
 plain) export PRUNE=99,$PK HOLES_KEEP=$PK PRICE=$PP HOLES_PRICE=$PH;; esac; }; export -f use
one(){ for p in look plain usual; do ( o=$O/$p-$1-$2; [ -f $o.csv ] && exit 0; use $p
 TIMES=$o.times RACES=$2-$(($2+7)) $O/$p $1 $1 $RECORD_NET > $o.races && $O/luck $o.times $M/taught/five-pair-1-24000-avg3000.bin > $o.luck &&
 [ $(wc -l < $o.races) = 9 ] && paste -d, $o.races <(cut -d, -f6 $o.luck) > $o.tmp && mv $o.tmp $o.csv ) || { echo "FAILED $p $1 $2" >&2; exit 255; }; done; }; export -f one
if [ "$TIMING" ]; then for i in $(seq $TIMING); do for p in look plain usual; do ( use $p; RACES=0-15 $O/$p 60 60 $RECORD_NET | awk -F, -v n=$p 'NR>1{s+=$12;p+=$7}END{print n","1000*s/p}' ); done; done; exit; fi # one job at a time, in turns
for b in $(seq 964 979); do for a in $(seq 0 8 248); do echo $b $a; done; done | xargs -P${2:-4} -L1 bash -c 'one $0 $1'
touch $O/alldone
