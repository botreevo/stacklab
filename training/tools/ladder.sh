#!/bin/bash
# One network through a rising series of prices on dying, each stage starting from the last (src/selfprice.c). A high
# price traps a player that doesn't make Tetrises yet, so the first stage starts from random weights at a low one.
#   tools/ladder.sh DIR SHAPE SEED V:UPDATES [V:UPDATES ...]      V in Tetrises. Resumes: run it again after a restart.
# SHAPE is bWIDTH (bands of five rows), cHID (14 hand-made totals, src/columns.h) or sWIDTH-ROWF-COLF-HID (rows and columns). In the environment: LOSS=log or mean,
# RATE (.0015), NES=1 to train on NES Tetris's odds with TOLD=1 to tell the network the last piece (use another DIR for each), and BANK=n with BANK_BOARDS and BANK_SAFE for live.c's bank from the second stage on.
# FROM=MODEL, a network with both outputs, takes the place of random weights.
# Each stage leaves DIR/SHAPE-sSEED/V/final-SEED-PRICE.bin. The rate falls over the last quarter of every stage.
set -e
here=$(cd "$(dirname "$0")/.." && pwd); mkdir -p "$1"; dir=$(cd "$1" && pwd); shape=$2; seed=$3; shift 3
flags="-DSTART=-10 -DTETRIS_ONLY=1 -DLONG_CYCLE=1 -DRATE=${RATE:-.0015}f"
case $shape in
 b*) make=(WIDTH=${shape#b});;
 c*) make=(WIDTH=${shape#c}); flags+=" -DCOLUMNS=3 -DBUMPS=0";;
 s*) IFS=- read -r w r c h <<< "${shape#s}"; make=(WIDTH=$w SPATIAL=1 DELTA=2); flags+=" -DROWF=$r -DCOLF=$c -DHID=$h"; [ $((h%16+r%2+c%2)) = 0 ] && flags+=" -DFAST=1 -mprefer-vector-width=512";;
esac
[ -n "$NES" ] && flags+=" -DNES=$NES -DTOLD=${TOLD:-0}"
bin=$dir/$shape-${RATE:-.0015}${NES:+-nes$NES-told${TOLD:-0}}; exec 9> "$bin.lock"; flock 9
[ -x "$bin" ] || { make -s -C "$here" ARCH=native CAP=1 "${make[@]}" CFLAGS="$flags" BUILD="$bin.build" "$bin.build/selfprice"; cp "$bin.build/selfprice" "$bin"; }
flock -u 9; exec 9>&-
from=${FROM:+both:$(realpath "${FROM:-.}")}; from=${from:-scratch}; bank=${BANK:-}; unset BANK
for x; do
 v=${x%:*}; n=${x#*:}; d=$dir/$shape-s$seed/$v; mkdir -p "$d"; cd "$d"
 if ! ls final-* > /dev/null 2>&1; then
  [ "$from" != scratch ] && [ -n "$bank" ] && export BANK=$bank BANK_FROM=own BANK_SAFE=${BANK_SAFE:--9}
  LOSS=${LOSS:-log} ADAPT=0 flock -n lock "$bin" run "$seed" "$n" $((n/4)) 0 $((1200*v)) "$from" >> out 2>&1
 fi
 from=both:$(ls "$d"/final-*.bin)
done
