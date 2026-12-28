#!/bin/bash
# Perfect tens with no search from given boards, as tools/tenbare.sh from the empty one, read by tools/tenbare.py:   tools/tenbarefrom.sh OUT KIND SPOTS EACH CORES NAME=NET...
# SPOTS: src/tenspots.c's boards; EACH games from every one, the same pieces for every NAME. OUT has tenbare.sh's program. Files OUT/KIND-NAME-FIRST.csv, 500 boards each; finished ones are kept.
set -e; export O=$(cd $1 && pwd) K=$2 FROM=$(realpath $3) EACH=$4; C=$5; shift 5; cd "$(dirname "$0")/.."; [ -x $O/tentime ]; N=$(($(stat -c %s $FROM)/112)); export N SEED=${SEED:-940000000000}
export TEN_TABLE=${TEN_TABLE:-$PWD/build/table10.bin} CLAIMCAP=1 MARGIN=1 REPLIES=3 PRUNER_NET=$PWD/models/pruner/ten-ending-4-by-chance-1.net PRUNE=8,.90
one(){ o=$O/$K-$1-$(printf %06d $2); n=$((N-$2<500?N-$2:500)); [ -s $o.csv ] || { TRACE=$o.tr $O/tentime $2 $n $3 > $o.t && mv $o.tr $o.trace && mv $o.t $o.csv; }; }; export -f one
for i in $(seq 0 500 $((N-1))); do for m in "$@"; do echo ${m%%=*} $i ${m#*=}; done; done | xargs -P$C -L1 bash -c 'one "$0" "$@" || exit 255'
