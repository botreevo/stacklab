#!/bin/bash
# Does a network that learned from boards with a hole open them? (PLAN.md, "Can a network learn to open a hole?") Then: python3 tools/tenopens.py OUT OUT.csv NEW,NEW..
#   RIVAL=built src/tenrival.c SEED=61 tools/tenopens.sh OUT CORES NAME=NET[,NET2]... -- TRIES:PREFIX...     NET: well on the left and a clock of 100, as trained, played alone; NET,NET2: a pair, well on the right and clock 340, as the app asks it. PREFIX: tools/tenopenstarts.py's boards. The same pieces for all
set -e; mkdir -p $1; export O=$(cd $1 && pwd) RIVAL SEED=${SEED:-61}; K=$2; shift 2; cd "$(dirname "$0")/.."; export TEN_TABLE=${TEN_TABLE:-$PWD/build/table10.bin}; N=()
while [ "$1" != -- ]; do n=${1%%=*} f=${1#*=}; case $f in *,*) N+=("$n 4 ${f%,*} ${f#*,}");; *) python3 tools/tenturn.py $f $O/$n.bin > $O/$n.turned; N+=("$n 3 $O/$n.bin $O/$n.bin");; esac; shift; done; shift
one(){ o=$O/$5-$1; [ -s $o.csv ] || { $RIVAL opens $3 $4 $2 $6 $SEED $7 > $o.t && mv $o.t $o.csv; }; }; export -f one
for p in "$@"; do f=${p#*:}; for n in "${N[@]}"; do echo $n $(basename $f) ${p%%:*} $f; done; done | xargs -P$K -L1 bash -c 'one "$0" "$@" || exit 255'
