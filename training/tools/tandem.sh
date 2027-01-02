#!/bin/bash
# Networks that learn by playing together, always in pairs (PLAN.md, "Playing in pairs: the exact design"). A core a network.
#   tools/tandem.sh test                      the program's own checks
#   tools/tandem.sh train OUT TO SEED...      all of them together to TO updates, partners drawn afresh every 500 (EPOCH). Rerun the same to resume. Averages at every 1,000 in OUT/pairs
#   tools/tandem.sh wells OUT UPDATE SEED...  each one alone: its Tetris rate without search, and which columns its Tetrises go in
# Settings are the ordinary networks' (tools/endless40.sh). Read a life with tools/roundone.sh, as for every idea.
set -e; cd "$(dirname "$0")/.."; what=$1; f="-DROWF=24 -DCOLF=16 -DHID=64 -DSTART=-10 -DFAST=1 -DSWIFT=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1 -DLONG_CYCLE=1"; mk="make -s ARCH=native CAP=1 WIDTH=16 SPATIAL=1 DELTA=2"
if [ "$what" = test ]; then B=$(mktemp -d); c=$($mk -n CFLAGS="$f -DTANDEM=1 -DCACHES=2" BUILD=$B $B/selfprice | grep selfprice.c); c=${c/src\/selfprice.c/tests/tandem.c}; eval "${c/-o $B\/selfprice/-o $B/check}"; $B/check; rm -r $B; exit; fi
mkdir -p $2; O=$(cd $2 && pwd) n=$3; shift 3
case $what in
train) [ -x $O/b/selfprice ] || $mk CFLAGS="$f -DTANDEM=1 -DCACHES=2" BUILD=$O/b $O/b/selfprice
 mkdir -p $O/pairs; cd $O/pairs; exec 9>lock; flock -n 9 || { echo already running; exit 1; }
 export COHORT=$(IFS=,; echo "$*") AVERAGES=1000,3000 LOSS=mean ADAPT=1 AIM=.4 BANK=16 BANK_FROM=own BANK_SAFE=-9 BANK_BOARDS=none
 for s; do $O/b/selfprice run $s $n 0 ${KEEP:-1000} 1200000 scratch >> out-$s 2>&1 & done; wait; echo "$n reached $(date -u +%T)";;
wells) [ -x $O/b/both ] || $mk CFLAGS="$f" BUILD=$O/b $O/b/both
 for s; do m=$(ls $O/pairs/avg-$s-$n-1000-*.bin) v=${m##*-}; w=$O/wells/$s-$n; mkdir -p $w; TETRISES=$w/t $O/b/both play $m ${v%.bin} 1605 300000 1000000 > $w/out; tail -n1 $w/out | awk -F, -v s=$s '{printf "%s: Tetris rate %.1f%%, deaths %d\n", s, 400*$10/($7+2*$8+3*$9+4*$10), $5}'; python3 tools/tetris_columns.py $w $s=$w/t | grep "by column" || true; done;;
esac
