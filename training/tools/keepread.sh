#!/bin/bash
# Error left and worth on the held-out positions, for networks of the normal shape. tools/keepread.sh DIR BIG KIND-NUMBER=NET.bin ...     a minute for four
# DIR holds record-1.csv, and v-normal and the table are tools/yardstick.sh's; VALUER is that program. Values already there are kept. Then the comparison with the record.
set -e; D=$(realpath $1); export D BIG=$(realpath $2) VALUER=$(realpath ${VALUER:?}); shift 2; cd "$(dirname "$0")/.."
export PRUNE=99,.8 PRICE=.01 PRUNER_NET=$PWD/models/pruner/five-642556484-8200-medium.net ADAPT=$PWD/models/adaptive/run1-two-ahead.txt
one(){ o=$D/${1%%=*}; [ -f $o.csv ] || { $VALUER ${1#*=} < $BIG > $o.tmp && mv $o.tmp $o.csv; }; }; export -f one
printf '%s\n' "$@" | xargs -P4 -I{} bash -c 'one {}'
A=""; for f in $D/*.csv; do k=$(basename $f .csv); [ $k = record-1 ] || A="$A $k=$f"; done; ERRORS=1 python3 tools/learnable.py $D/record-1.csv $A
