#!/bin/bash
# Networks for the game mode's strengths (src/both.c with TILT), in rounds at rising prices, each from the round before.
#   JUDGE_LIB=.../judge.so JUDGE=.../survive-long-1.bin tools/strengthtrain.sh DIR SHAPE STRENGTH SEED FROM V[:UPDATES] ...
# SHAPE is cHID or sWIDTH-ROWF-COLF-HID, as in tools/ladder.sh, FROM a network of that shape with both outputs, V a
# life's worth in Tetrises, UPDATES 3900. The rate falls over the last quarter. Resumes: run it again after a restart.
# Each round leaves DIR/SHAPE/STRENGTH-sSEED/vV/model-SEED.bin.
set -e
here=$(cd "$(dirname "$0")/.." && pwd); mkdir -p "$1"; dir=$(cd "$1" && pwd); shape=$2 tilt=$3 seed=$4 from=$(realpath "$5"); shift 5
export JUDGE_LIB=$(realpath "${JUDGE_LIB:?}") JUDGE=$(realpath "${JUDGE:?}") TILT=$tilt LOSS=${LOSS:-mean} FROM_BOTH=1; unset BANK
flags="-DSTART=-10 -DTETRIS_ONLY=1 -DLONG_CYCLE=1"
case $shape in
 c*) make=(WIDTH=${shape#c}); flags+=" -DCOLUMNS=3 -DBUMPS=0";;
 s*) IFS=- read -r w r c h <<< "${shape#s}"; make=(WIDTH=$w SPATIAL=1 DELTA=2); flags+=" -DROWF=$r -DCOLF=$c -DHID=$h"; [ $((h%16+r%2+c%2)) = 0 ] && flags+=" -DFAST=1 -mprefer-vector-width=512";;
esac
bin=$dir/$shape.both; exec 9> "$bin.lock"; flock 9
[ -x "$bin" ] || { make -s -C "$here" ARCH=native CAP=1 "${make[@]}" CFLAGS="$flags" BUILD="$bin.build" "$bin.build/both"; cp "$bin.build/both" "$bin"; }
flock -u 9; exec 9>&-
for x; do
 v=${x%:*}; n=3900; [ "$x" != "$v" ] && n=${x#*:}; d=$dir/$shape/$tilt-s$seed/v$v; mkdir -p "$d"; cd "$d"
 [ -f model-$seed.bin ] || flock -n lock "$bin" run "$seed" "$n" $((n/4)) 0 $((1200*v)) "$from" >> out 2>&1
 from=$d/model-$seed.bin
done
