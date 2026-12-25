#!/bin/bash
# Lives for "How small can the 40% endless network be?" (PLAN.md): every size at two budgets, by replay, a seed at a time. Rerun to resume.
#   smallnets.sh WORK SEEDS [NAME...]     WORK/lives-NAME.csv. SEEDS as 71,72. Names: s8 s14 s16 big, all if none, and fair.
# A setting is best 3 judged one ahead above the first log risk, two ahead (three replies) above the second, and the price over the network's own.
# The first of each pair is tuned for about 0.07 ms a move and the second for about 0.1.
set -e; mkdir -p "$1"; W=$(cd "$1" && pwd); seeds=$2; shift 2; cd "$(dirname "$0")/.."
export SPATIAL=1 DELTA=2 PRUNE_MASS=.9 TIMES=10,20,10,10 PRUNER_NET=$PWD/models/pruner/endless-steady40-54-by-losses-1.net
for s in ${seeds//,/ }; do for n in ${@:-s8 s14 s16 big}; do
 case $n in # width, rows, columns, hidden, model, its price, start levels, the pruner off above, settings
 big) set_="24 36 24 96 steady40-61-short 2292053904.2569766 -13,-10,-7,-4 -10 3@-14.985*1.31 3@-15.03*1.54" M=models/tetris-s24-36-24-96-steady40-61-short.bin;;
 fair) set_="24 36 24 96 steady40-61-short 2292053904.2569766 -13,-10,-7,-4 -10 3@-14.985+2x3@-13.82*1.29" M=models/tetris-s24-36-24-96-steady40-61-short.bin;; # added after lives were read: PLAN.md
 s16) set_="16 24 16 64 - 915568813 -12,-9.5,-7,-4 -8.3 3@-13.946*1.536 3@-16+2x3@-12.8*1.76" M=models/tetris-s16-24-16-64-steady40-61-short.bin;;
 s14) set_="14 22 16 64 - 152788520 -10,-8,-6,-3.5 -6 3@-11.785*2.13 3@-14+2x3@-11.297*2.79" M=models/tetris-s14-22-16-48-steady40-92-short-padded-64.bin;; # 48 hidden, padded with idle ones, as the fast code needs 32 at a time
 s8) set_="8 12 8 32 - 178181015 -10.5,-8,-6,-3.5 -6 3@-14+2x3@-11.3*2.346 3@-14+2x3@-11.982*2.346" M=models/tetris-s8-12-8-32-steady40-111-short.bin;; esac
 read -r w r c d _ price levels off a b <<< "$set_"
 SEEDS=$s WIDTH=$w LEVELS=$levels PRUNE_BELOW=$off WORK=$W/work-$n FLAGS="-DROWF=$r -DCOLF=$c -DHID=$d -DSTART=-10 -DFAST=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1 -DSWIFT=2 -DPRUNED=1" \
  python3 tools/searchlives.py "$W/lives-$n.csv" $M $price $a $b
done; done
